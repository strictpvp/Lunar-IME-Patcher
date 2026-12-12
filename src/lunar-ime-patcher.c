#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <X11/Xresource.h>
#include <dlfcn.h>
#include <locale.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static _Thread_local bool opening_lwjgl_im;
static _Thread_local XIM system_im;
static _Thread_local Display *system_display;
static _Thread_local Atom protocol;
static _Thread_local Atom more_data;

static bool from_lwjgl(void *address) {
    Dl_info info;
    if (!dladdr(address, &info) || !info.dli_fname) return false;
    const char *name = strrchr(info.dli_fname, '/');
    name = name ? name + 1 : info.dli_fname;
    return strcmp(name, "liblwjgl64.so") == 0 || strcmp(name, "liblwjgl.so") == 0;
}

char *XSetLocaleModifiers(const char *modifiers) {
    char *(*set_modifiers)(const char *) = dlsym(RTLD_NEXT, "XSetLocaleModifiers");
    if (!set_modifiers) return NULL;
    if (modifiers && strcmp(modifiers, "@im=none") == 0
            && from_lwjgl(__builtin_return_address(0))) opening_lwjgl_im = true;
    return set_modifiers(modifiers);
}

XIM XOpenIM(Display *display, XrmDatabase database, char *resource, char *class_name) {
    XIM (*open_im)(Display *, XrmDatabase, char *, char *) = dlsym(RTLD_NEXT, "XOpenIM");
    if (!open_im) return NULL;
    if (!opening_lwjgl_im) {
        return open_im(display, database, resource, class_name);
    }

    opening_lwjgl_im = false;
    // LWJGL 2 selects @im=none just before it calls XOpenIM.
    const char *locale = setlocale(LC_CTYPE, NULL);
    char *original_locale = locale ? strdup(locale) : NULL;
    if (!original_locale || !setlocale(LC_CTYPE, "") || !XSupportsLocale()
            || !XSetLocaleModifiers("")) {
        if (original_locale) setlocale(LC_CTYPE, original_locale);
        free(original_locale);
        XSetLocaleModifiers("@im=none");
        return open_im(display, database, resource, class_name);
    }
    XIM im = open_im(display, database, resource, class_name);
    if (!im) {
        setlocale(LC_CTYPE, original_locale);
        XSetLocaleModifiers("@im=none");
        im = open_im(display, database, resource, class_name);
    } else {
        // The XIM connection owns the locale it opened with.
        setlocale(LC_CTYPE, original_locale);
        XSetLocaleModifiers("@im=none");
        system_im = im;
        system_display = display;
        protocol = XInternAtom(display, "_XIM_PROTOCOL", False);
        more_data = XInternAtom(display, "_XIM_MOREDATA", False);
    }
    free(original_locale);
    return im;
}

Status XCloseIM(XIM im) {
    Status (*close_im)(XIM) = dlsym(RTLD_NEXT, "XCloseIM");
    if (im == system_im) {
        system_im = NULL;
        system_display = NULL;
    }
    return close_im ? close_im(im) : 0;
}

int XPending(Display *display) {
    int (*pending)(Display *) = dlsym(RTLD_NEXT, "XPending");
    if (!pending) return 0;
    int count = pending(display);
    if (display != system_display) return count;

    // LWJGL filters only game-window events. XIM replies use a separate window.
    while (count > 0) {
        XEvent event;
        XPeekEvent(display, &event);
        if (event.type != ClientMessage
                || (event.xclient.message_type != protocol && event.xclient.message_type != more_data)) break;
        XNextEvent(display, &event);
        XFilterEvent(&event, None);
        count = pending(display);
    }
    return count;
}

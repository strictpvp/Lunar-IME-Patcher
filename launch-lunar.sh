#!/usr/bin/env bash
set -euo pipefail
project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
launcher="${LUNAR_LAUNCHER:-${IMECHAT_LUNAR_LAUNCHER:-/usr/bin/lunarclient}}"
patch="$project_dir/build/liblunar-ime-patcher.so"

if [[ ! -x "$launcher" ]]; then
    printf 'Lunar Client launcher not found: %s\n' "$launcher" >&2
    exit 1
fi
if [[ ! -r "$patch" ]]; then
    "$project_dir/build.sh"
fi

export LD_PRELOAD="$patch${LD_PRELOAD:+:$LD_PRELOAD}"
export XMODIFIERS="${XMODIFIERS:-@im=fcitx}"
exec "$launcher" "$@"

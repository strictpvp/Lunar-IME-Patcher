#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

mkdir -p build
output=$(mktemp build/.liblunar-ime-patcher.so.XXXXXX)
trap 'rm -f -- "$output"' EXIT
"${CC:-cc}" -std=c11 -O2 -Wall -Wextra -Werror -fPIC -shared \
    src/lunar-ime-patcher.c -o "$output" -lX11 -ldl
chmod 755 "$output"
mv -f -- "$output" build/liblunar-ime-patcher.so

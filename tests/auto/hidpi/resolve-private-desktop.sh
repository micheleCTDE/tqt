#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
set -eu

root=${1:-}
if [ -n "${TDE_HIDPI_PRIVATE_DESKTOP:-}" ]; then
    candidate=$TDE_HIDPI_PRIVATE_DESKTOP
else
    if [ -z "$root" ]; then
        root=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-}}
    fi
    if [ -z "$root" ]; then
        echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT, or TDE_HIDPI_PRIVATE_DESKTOP" >&2
        exit 2
    fi
    candidate=$root/tests/auto/hidpi/run-private-desktop
fi
case "$candidate" in
    /*) ;;
    *) echo "private desktop runner path must be absolute" >&2; exit 2 ;;
esac
if [ ! -f "$candidate" ] || [ ! -x "$candidate" ]; then
    echo "private desktop runner is missing or not executable: $candidate" >&2
    exit 2
fi
printf '%s\n' "$candidate"

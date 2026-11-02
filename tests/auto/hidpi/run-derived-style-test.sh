#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:?Pass the isolated test output directory}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt source tree}
test_binary="$build_dir/tqderivedstyle_widgets_test"
baseline_prefix="$build_dir/derived-style-100"
mkdir -p "$build_dir"

${CXX:-c++} -Wall -Wextra -I"$build_root/include" -I"$build_root/src/kernel" \
    "$test_dir/tqderivedstyle_widgets_test.cpp" \
    -L"$build_root/lib" -Wl,-rpath,"$build_root/lib" -ltqt-mt \
    -o "$test_binary"

resolved_library=$(LD_LIBRARY_PATH="$build_root/lib" ldd "$test_binary" |
    sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved_library" in
    "$build_root"/lib/libtqt-mt.so*) ;;
    *) echo "Test did not resolve freshly built TQt: $resolved_library" >&2; exit 1 ;;
esac

run_case()
{
    mode=$1 scenario=$2 scale=$3 disabled=$4
    isolation=$(mktemp -d "$build_dir/derived-x11.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/runtime" "$isolation/tdehome"
    trap 'rm -rf "$isolation"' EXIT HUP INT TERM
    set -- env -i PATH="$PATH" HOME="$isolation/home" TMPDIR="$isolation" \
        TDEHOME="$isolation/tdehome" XDG_RUNTIME_DIR="$isolation/runtime" \
        LC_NUMERIC=pt_BR.UTF-8 LD_LIBRARY_PATH="$build_root/lib"
    if [ -n "$scale" ]; then set -- "$@" "TQT_UI_SCALE=$scale"; fi
    if [ -n "$disabled" ]; then set -- "$@" TQT_UI_SCALE_DISABLE=1; fi
    "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 1024x768x24' \
        "$test_binary" "$mode" "$scenario" "$baseline_prefix.$scenario.samples"
    rm -rf "$isolation"
    trap - EXIT HUP INT TERM
}

for scenario in normal hover pressed checked disabled rtl light dark default autodefault; do
    run_case baseline "$scenario" 1.0 ''
done
for scenario in normal hover pressed checked disabled rtl light dark default autodefault; do
    for scale in 1.0 1.25 1.5 1.75 2.0; do
        run_case verify "$scenario" "$scale" ''
    done
    run_case verify "$scenario" '' 1
done
echo "Loaded TQt library: $resolved_library"

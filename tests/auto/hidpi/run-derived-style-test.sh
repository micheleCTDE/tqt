#!/bin/bash
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:?Pass the isolated test output directory}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt source tree}
test_binary="$build_dir/tqderivedstyle_widgets_test"
baseline_prefix="$build_dir/derived-style-100"
mkdir -p "$build_dir"

env -i PATH=/usr/bin:/bin ${CXX:-c++} -Wall -Wextra -I"$build_root/include" -I"$build_root/src/kernel" -I"$build_root/src/styles" \
    "$test_dir/tqderivedstyle_widgets_test.cpp" "$build_root/src/styles/tqcompactstyle.cpp" \
    -L"$build_root/lib" -Wl,-rpath,"$build_root/lib" -ltqt-mt \
    -o "$test_binary"

resolved_library=$(LD_LIBRARY_PATH="$build_root/lib" ldd "$test_binary" |
    sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved_library" in
    "$build_root"/lib/libtqt-mt.so*) ;;
    *) echo "Test did not resolve freshly built TQt: $resolved_library" >&2; exit 1 ;;
esac

tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-${build_root}}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

run_case()
{
    mode=$1; scenario=$2; scale=$3; disabled=$4
    pd=("$private_desktop"
        --run-dir "$build_dir" --screen 1024x768x24
        --env "LD_LIBRARY_PATH=$build_root/lib" --env LC_NUMERIC=pt_BR.UTF-8)
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$test_binary" "$mode" "$scenario" "$baseline_prefix.$scenario.samples"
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

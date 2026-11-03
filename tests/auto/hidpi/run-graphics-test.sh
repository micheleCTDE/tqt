#!/bin/bash
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:?Pass the isolated TQt build directory}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt source tree}
mkdir -p "$build_dir"
test_binary="$build_dir/tqcommonstyle_checkbox_test"

env -i PATH=/usr/bin:/bin ${CXX:-c++} -Wall -Wextra -I"$build_root/include" \
    "$test_dir/tqcommonstyle_checkbox_test.cpp" \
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
    scale=$1
    disabled=$2
    pd=("$private_desktop"
        --run-dir "$build_dir" --screen 800x600x24
        --env "LD_LIBRARY_PATH=$build_root/lib" --env LC_NUMERIC=pt_BR.UTF-8)
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$test_binary"
}

run_case '' ''
run_case 1.0 ''
run_case 1.25 ''
run_case 1.5 ''
run_case 1.75 ''
run_case 2.0 ''
run_case 2.0 1
run_case 2.0 optout
echo "Loaded TQt library: $resolved_library"

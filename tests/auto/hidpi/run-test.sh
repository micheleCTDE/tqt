#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:-"$test_dir/build"}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt source tree}
mkdir -p "$build_dir/home"

${CXX:-c++} -Wall -Wextra \
    -I"$build_root/include" "$test_dir/tquiscale_test.cpp" \
    -L"$build_root/lib" -Wl,-rpath,"$build_root/lib" -ltqt-mt \
    -o "$build_dir/tquiscale_test"

resolved_library=$(LD_LIBRARY_PATH="$build_root/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    ldd "$build_dir/tquiscale_test" | sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved_library" in
    "$build_root"/lib/libtqt-mt.so*) ;;
    *) echo "Test did not resolve the freshly built TQt library: $resolved_library" >&2; exit 1 ;;
esac

run_scenario()
{
    scenario=$1
    shift
    env -i PATH="$PATH" HOME="$build_dir/home" LC_NUMERIC=pt_BR.UTF-8 \
        LD_LIBRARY_PATH="$build_root/lib" "$@" "$build_dir/tquiscale_test" "$scenario"
}

run_scenario default
run_scenario 1.0 TQT_UI_SCALE=1.0
run_scenario 1.25 TQT_UI_SCALE=1.25
run_scenario 1.5 TQT_UI_SCALE=1.5
run_scenario 1.75 TQT_UI_SCALE=1.75
run_scenario 2.0 TQT_UI_SCALE=2.0
run_scenario snapshot TQT_UI_SCALE=1.25
run_scenario locale TQT_UI_SCALE=1.25
run_scenario 1.75 TQT_UI_SCALE=1.75 TQT_UI_SCALE_DISABLE=0
run_scenario disabled TQT_UI_SCALE=1.75 TQT_UI_SCALE_DISABLE=1

for invalid in 0 nan inf 1.25junk 3.0 0.5 999999999999999999999999999999999999999999 1,25; do
    run_scenario invalid "TQT_UI_SCALE=$invalid"
done

echo "Loaded TQt library: $resolved_library"

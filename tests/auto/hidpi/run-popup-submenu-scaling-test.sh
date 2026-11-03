#!/bin/sh
set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:?Pass a private test output directory}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt tree}
mkdir -p "$build_dir"
binary="$build_dir/tqpopupmenu_submenu_scaling_test"

${CXX:-c++} -Wall -Wextra -I"$build_root/include" \
    "$test_dir/tqpopupmenu_submenu_scaling_test.cpp" \
    -L"$build_root/lib" -Wl,-rpath,"$build_root/lib" -ltqt-mt -o "$binary"

resolved=$(LD_LIBRARY_PATH="$build_root/lib" ldd "$binary" |
    sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved" in
    "$build_root"/lib/libtqt-mt.so*) ;;
    *) echo "Test did not resolve freshly built TQt: $resolved" >&2; exit 1 ;;
esac

run_case()
{
    scale=$1
    rtl=$2
    disabled=$3
    isolation=$(mktemp -d "$build_dir/submenu-private.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/runtime" "$isolation/tmp" "$isolation/tdehome"
    set -- env -i PATH=/usr/bin:/bin HOME="$isolation/home" TMPDIR="$isolation/tmp" \
        TDEHOME="$isolation/tdehome" TDETMP="$isolation/tmp" \
        TDEVARTMP="$isolation/tmp" XDG_RUNTIME_DIR="$isolation/runtime" \
        ICEAUTHORITY="$isolation/iceauthority" LD_LIBRARY_PATH="$build_root/lib"
    if [ -n "$scale" ]; then set -- "$@" "TQT_UI_SCALE=$scale"; fi
    if [ -n "$disabled" ]; then set -- "$@" TQT_UI_SCALE_DISABLE=1; fi
    "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 800x600x24' \
        "$binary" "$rtl" | tee "$isolation/result.log"
    rm -rf "$isolation"
}

for rtl in 0 1; do
    run_case '' "$rtl" ''
    run_case 1.0 "$rtl" ''
    run_case 1.25 "$rtl" ''
    run_case 1.5 "$rtl" ''
    run_case 1.75 "$rtl" ''
    run_case 2.0 "$rtl" ''
    run_case 2.0 "$rtl" 1
done
echo "Loaded TQt library: $resolved"

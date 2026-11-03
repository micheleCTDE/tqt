#!/bin/bash
set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${1:?Pass a private test output directory}
build_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built TQt tree}
mkdir -p "$build_dir"
binary="$build_dir/tqpopupmenu_submenu_scaling_test"

env -i PATH=/usr/bin:/bin ${CXX:-c++} -Wall -Wextra -I"$build_root/include" \
    "$test_dir/tqpopupmenu_submenu_scaling_test.cpp" \
    -L"$build_root/lib" -Wl,-rpath,"$build_root/lib" -ltqt-mt -o "$binary"

resolved=$(LD_LIBRARY_PATH="$build_root/lib" ldd "$binary" |
    sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved" in
    "$build_root"/lib/libtqt-mt.so*) ;;
    *) echo "Test did not resolve freshly built TQt: $resolved" >&2; exit 1 ;;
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
    rtl=$2
    disabled=$3
    pd=("$private_desktop"
        --run-dir "$build_dir" --screen 800x600x24 --env "LD_LIBRARY_PATH=$build_root/lib")
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$binary" "$rtl"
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

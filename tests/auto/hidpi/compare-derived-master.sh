#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
master_root=${1:?Pass the clean origin/master build tree}
hidpi_root=${2:?Pass the HiDPI build tree}
output_dir=${3:?Pass a new output directory}
mkdir -p "$output_dir"

tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-${hidpi_root}}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

build_test()
{
	name=$1 root=$2 baseline_only=$3
	flags=
	if [ "$baseline_only" = yes ]; then flags=-DTQT_HIDPI_BASELINE_ONLY; fi
	env -i PATH=/usr/bin:/bin ${CXX:-c++} -Wall -Wextra $flags -I"$root/include" -I"$root/src/kernel" -I"$root/src/styles" \
		"$test_dir/tqderivedstyle_widgets_test.cpp" "$root/src/styles/tqcompactstyle.cpp" \
		-L"$root/lib" -Wl,-rpath,"$root/lib" -ltqt-mt \
		-o "$output_dir/$name"
	resolved=$(LD_LIBRARY_PATH="$root/lib" ldd "$output_dir/$name" |
		sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
	case "$resolved" in
		"$root"/lib/libtqt-mt.so*) ;;
		*) echo "$name resolves unexpected TQt library: $resolved" >&2; exit 1 ;;
	esac
}

build_test master "$master_root" yes
build_test hidpi "$hidpi_root" no

run_isolated()
{
	binary=$1 mode=$2 scenario=$3 result=$4
	case "$binary" in
		"$output_dir/master") library_root=$master_root ;;
		"$output_dir/hidpi") library_root=$hidpi_root ;;
		*) echo "Unknown test binary: $binary" >&2; exit 1 ;;
	esac
	"$private_desktop" \
		--run-dir "$output_dir" --screen 1024x768x24 \
		--env LC_NUMERIC=pt_BR.UTF-8 \
		--env "LD_LIBRARY_PATH=$library_root/lib" \
		-- "$binary" "$mode" "$scenario" "$result"

}

for scenario in normal hover pressed checked disabled rtl light dark default autodefault; do
	baseline="$output_dir/master.$scenario.samples"
	run_isolated "$output_dir/master" baseline "$scenario" "$baseline"
	run_isolated "$output_dir/hidpi" verify "$scenario" "$baseline"
done
echo "master and HiDPI match exactly at 100% for all tested states/palettes/directions across compiled concrete styles"

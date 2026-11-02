#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
master_root=${1:?Pass the clean origin/master build tree}
hidpi_root=${2:?Pass the HiDPI build tree}
output_dir=${3:?Pass a new output directory}
mkdir -p "$output_dir"

build_test()
{
	name=$1 root=$2 baseline_only=$3
	flags=
	if [ "$baseline_only" = yes ]; then flags=-DTQT_HIDPI_BASELINE_ONLY; fi
	${CXX:-c++} -Wall -Wextra $flags -I"$root/include" -I"$root/src/kernel" \
		"$test_dir/tqderivedstyle_widgets_test.cpp" \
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
	binary=$1 result=$2
	iso=$(mktemp -d "$output_dir/isolation.XXXXXX")
	chmod 700 "$iso"
	mkdir -m 700 "$iso/home" "$iso/runtime" "$iso/tdehome"
	env -i PATH="$PATH" HOME="$iso/home" TMPDIR="$iso" TDEHOME="$iso/tdehome" \
		XDG_RUNTIME_DIR="$iso/runtime" LC_NUMERIC=pt_BR.UTF-8 \
		LD_LIBRARY_PATH="$(dirname -- "$(readlink -f -- "$binary")")" \
		dbus-run-session -- xvfb-run -a -s '-screen 0 1024x768x24' \
		"$binary" baseline "$result"
	rm -rf "$iso"
}

run_isolated "$output_dir/master" "$output_dir/master.samples"
run_isolated "$output_dir/hidpi" "$output_dir/hidpi.samples"
cmp "$output_dir/master.samples" "$output_dir/hidpi.samples"
echo "master and HiDPI match exactly at 100% for checkbox/radio/push in all compiled concrete styles"

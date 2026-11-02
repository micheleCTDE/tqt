#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
result_dir=${1:?Pass a result directory}
master_root=${TQT_MASTER_BUILD_ROOT:?Set TQT_MASTER_BUILD_ROOT to the equivalent master build}
hidpi_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built HiDPI source tree}
mkdir -p "$result_dir"

compile_test()
{
    root=$1 binary=$2 baseline=$3
    flags=
    if [ "$baseline" = yes ]; then flags=-DTQT_HIDPI_BASELINE_ONLY; fi
    ${CXX:-c++} -Wall -Wextra $flags -I"$root/include" -I"$root/src/kernel" \
        "$test_dir/tqscrollbar_scaling_test.cpp" -L"$root/lib" \
        -Wl,-rpath,"$root/lib" -ltqt-mt -o "$binary"
    resolved=$(LD_LIBRARY_PATH="$root/lib" ldd "$binary" |
        sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
    case "$resolved" in "$root"/lib/libtqt-mt.so*) ;; *) echo "Wrong TQt library: $resolved" >&2; exit 1;; esac
    echo "$resolved"
}

master_bin="$result_dir/tqscrollbar_master_test"
hidpi_bin="$result_dir/tqscrollbar_hidpi_test"
compile_test "$master_root" "$master_bin" yes
compile_test "$hidpi_root" "$hidpi_bin" no

run_isolated()
{
    binary=$1 out=$2 scale=$3 disable=$4
    isolation=$(mktemp -d "$result_dir/scrollbar-x11.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/runtime" "$isolation/tdehome"
    trap 'rm -rf "$isolation"' EXIT HUP INT TERM
    set -- env -i PATH="$PATH" HOME="$isolation/home" TMPDIR="$isolation" \
        TDEHOME="$isolation/tdehome" XDG_RUNTIME_DIR="$isolation/runtime" \
        LC_NUMERIC=pt_BR.UTF-8
    if [ "$binary" = "$master_bin" ]; then
        set -- "$@" LD_LIBRARY_PATH="$master_root/lib"
    else
        set -- "$@" LD_LIBRARY_PATH="$hidpi_root/lib"
    fi
    if [ -n "$scale" ]; then set -- "$@" "TQT_UI_SCALE=$scale"; fi
    if [ -n "$disable" ]; then set -- "$@" TQT_UI_SCALE_DISABLE=1; fi
    "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 1024x768x24' "$binary" > "$out"
    rm -rf "$isolation"
    trap - EXIT HUP INT TERM
}

run_isolated "$master_bin" "$result_dir/master-100.txt" '' ''
run_isolated "$hidpi_bin" "$result_dir/hidpi-100.txt" 1.0 ''
cmp "$result_dir/master-100.txt" "$result_dir/hidpi-100.txt"
for scale in 1.25 1.5 1.75 2.0; do
    run_isolated "$hidpi_bin" "$result_dir/hidpi-$scale.txt" "$scale" ''
done
run_isolated "$hidpi_bin" "$result_dir/hidpi-optout.txt" 1.75 1
cmp "$result_dir/master-100.txt" "$result_dir/hidpi-optout.txt"
for scale in 1.25 1.5 1.75 2.0; do
    awk '$1 != "Windows"' "$result_dir/hidpi-$scale.txt" > "$result_dir/unchanged-$scale.txt"
    awk '$1 != "Windows"' "$result_dir/master-100.txt" > "$result_dir/unchanged-master.txt"
    cmp "$result_dir/unchanged-master.txt" "$result_dir/unchanged-$scale.txt"
    scaled_hash=$(awk '$1=="Windows" && $2=="H" && $3==160 && $4==2 && $5==1 && $6==0 {print $NF; exit}' "$result_dir/hidpi-$scale.txt")
    base_hash=$(awk '$1=="Windows" && $2=="H" && $3==160 && $4==2 && $5==1 && $6==0 {print $NF; exit}' "$result_dir/hidpi-100.txt")
    [ -n "$scaled_hash" ] && [ "$scaled_hash" != "$base_hash" ] || { echo "Windows scrollbar pixels did not change at $scale" >&2; exit 1; }
done
awk '$1=="Windows" && $2=="H" && $3==160 && $4==2 && $5==1 && $6==0 {print $NF; exit}' "$result_dir/hidpi-optout.txt" > "$result_dir/optout-pixel-hash.txt"
[ "$(cat "$result_dir/optout-pixel-hash.txt")" = "$(awk '$1=="Windows" && $2=="H" && $3==160 && $4==2 && $5==1 && $6==0 {print $NF; exit}' "$result_dir/hidpi-100.txt")" ]
echo "100% and opt-out master render/geometry match, including short bars: passed"
echo "Loaded master library: $(LD_LIBRARY_PATH="$master_root/lib" ldd "$master_bin" | sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')"
echo "Loaded HiDPI library: $(LD_LIBRARY_PATH="$hidpi_root/lib" ldd "$hidpi_bin" | sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')"

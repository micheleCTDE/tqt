#!/bin/bash
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the TQt GUI Toolkit.

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
result_dir=${1:?Pass a result directory}
master_root=${TQT_MASTER_BUILD_ROOT:?Set TQT_MASTER_BUILD_ROOT to the equivalent master build}
hidpi_root=${TQT_BUILD_ROOT:?Set TQT_BUILD_ROOT to the freshly built HiDPI source tree}
mkdir -p "$result_dir"

tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-${build_root}}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

compile_test()
{
    root=$1 binary=$2 baseline=$3
    flags=
    if [ "$baseline" = yes ]; then flags=-DTQT_HIDPI_BASELINE_ONLY; fi
    env -i PATH=/usr/bin:/bin ${CXX:-c++} -Wall -Wextra $flags -I"$root/include" -I"$root/src/kernel" -I"$root/src/styles" \
        "$test_dir/tqscrollbar_scaling_test.cpp" "$root/src/styles/tqcompactstyle.cpp" -L"$root/lib" \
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
    pd=("$private_desktop"
        --run-dir "$result_dir" --screen 1024x768x24 --env LC_NUMERIC=pt_BR.UTF-8)
    if [ "$binary" = "$master_bin" ]; then
        pd+=(--env "LD_LIBRARY_PATH=$master_root/lib")
    else
        pd+=(--env "LD_LIBRARY_PATH=$hidpi_root/lib")
    fi
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disable" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$binary" > "$out"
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

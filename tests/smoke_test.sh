#!/bin/sh
set -eu

TMP_DIR="${TMPDIR:-build}"
mkdir -p "$TMP_DIR"
TMP_PAGE="$TMP_DIR/cab_sample_page.txt"
printf "item: shoe\nprice: 1000 USD\ndest: New York\n" > "$TMP_PAGE"

OUT=$(printf "open-file %s\ngrep price\ncalc 09120000000\nnote price: 1000 USD\nnote dest: New York\nnotes\ncalc-clear\npipe echo pipe-ok\nquit\n" "$TMP_PAGE" | ./build/c-agent-browser)
rm -f "$TMP_PAGE"

printf "%s\n" "$OUT" | grep -q "page: loaded"
printf "%s\n" "$OUT" | grep -q "L2: price: 1000 USD"
printf "%s\n" "$OUT" | grep -q "calc: 09120000000"
printf "%s\n" "$OUT" | grep -q "\[0\] price: 1000 USD"
printf "%s\n" "$OUT" | grep -q "\[1\] dest: New York"
printf "%s\n" "$OUT" | grep -q "calc: cleared"
printf "%s\n" "$OUT" | grep -q "pipe-ok"
echo "smoke_test: OK"

run_history_tests() {
    local bin="$1"
    local out_file err_file

    out_file="$(mktemp "${TMPDIR:-/tmp}/cab_hist_out.XXXXXX")"
    err_file="$(mktemp "${TMPDIR:-/tmp}/cab_hist_err.XXXXXX")"

    {
        echo "calc 10"
        echo "calc-add 5"
        echo "calc-div 0"
        echo "history 2"
        echo "history"
        echo "history abc"
        echo "history-clear"
        echo "history"
        echo "quit"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "#2 \[rc=0\] calc-add 5" "$out_file"
    grep -q "#3 \[rc=-1\] calc-div 0" "$out_file"
    grep -q "#1 \[rc=0\] calc 10" "$out_file"
    grep -q "history: invalid limit" "$err_file"
    grep -q "history: cleared" "$out_file"
    grep -q "stats: stored=0 total=3 failed=1" "$out_file"

    rm -f "$out_file" "$err_file"
}

run_history_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_history_tests "./build/c-agent-browser-san"
fi
echo "history_smoke_test: OK"

run_calc_overflow_tests() {
    local bin="$1"
    local out_file err_file

    out_file="$(mktemp "${TMPDIR:-/tmp}/cab_ovf_smk_out.XXXXXX")"
    err_file="$(mktemp "${TMPDIR:-/tmp}/cab_ovf_smk_err.XXXXXX")"

    {
        echo "calc 1e308"
        echo "calc-add 1e308"
        echo "calc-mul 10"
        echo "calc-sub -1e308"
        echo "calc-div 1e-308"
        echo "history 5"
        echo "quit"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "calc: 1e308" "$out_file"
    grep -q "#1 \[rc=0\] calc 1e308" "$out_file"
    grep -q "#2 \[rc=-1\] calc-add 1e308" "$out_file"
    grep -q "#3 \[rc=-1\] calc-mul 10" "$out_file"
    grep -q "#4 \[rc=-1\] calc-sub -1e308" "$out_file"
    grep -q "#5 \[rc=-1\] calc-div 1e-308" "$out_file"
    grep -q "stats: stored=5 total=5 failed=4" "$out_file"
    grep -q "calc-add: failed" "$err_file"
    grep -q "calc-mul: failed" "$err_file"
    grep -q "calc-sub: failed" "$err_file"
    grep -q "calc-div: failed" "$err_file"

    rm -f "$out_file" "$err_file"
}

run_calc_overflow_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_calc_overflow_tests "./build/c-agent-browser-san"
fi
echo "calc_overflow_smoke_test: OK"

run_grep_trunc_tests() {
    bin="$1"
    tmp_dir="${TMPDIR:-build}"
    mkdir -p "$tmp_dir"
    page_file="$(mktemp "$tmp_dir/cab_grep_long_XXXXXX.txt")"
    out_file="$(mktemp "$tmp_dir/cab_grep_long_out.XXXXXX")"
    err_file="$(mktemp "$tmp_dir/cab_grep_long_err.XXXXXX")"

    awk 'BEGIN {
        printf "hdr_"
        for (i = 0; i < 4050; i++) printf "x"
        printf "_NEEDLE_TAIL\nshort_line\n"
    }' > "$page_file"

    {
        printf "open-file %s\n" "$page_file"
        printf "grep _NEEDLE_TAIL\n"
        printf "quit\n"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "page: loaded" "$out_file"
    grep -q "^L1: .*_NEEDLE_TAIL" "$out_file"

    rm -f "$page_file" "$out_file" "$err_file"
}

run_grep_trunc_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_grep_trunc_tests "./build/c-agent-browser-san"
fi
echo "grep_trunc_smoke_test: OK"

run_parser_boundary_tests() {
    bin="$1"
    out_file="$(mktemp "${TMPDIR:-/tmp}/cab_bndry_out.XXXXXX")"
    err_file="$(mktemp "${TMPDIR:-/tmp}/cab_bndry_err.XXXXXX")"

    {
        echo "history -5"
        echo "note sample"
        echo "note-del -1"
        echo "calc 12"
        echo "calc inf"
        echo "calc -inf"
        echo "calc nan"
        echo "calc-add inf"
        echo "notes"
        echo "quit"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "history: invalid limit" "$err_file"
    grep -q "note-del: invalid index" "$err_file"
    grep -q "calc-add: failed" "$err_file"
    grep -q "\[0\] sample" "$out_file"

    rm -f "$out_file" "$err_file"
}

run_parser_boundary_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_parser_boundary_tests "./build/c-agent-browser-san"
fi
echo "parser_boundary_smoke_test: OK"

run_file_boundary_tests() {
    local bin="$1"
    local out_file err_file f_4095 f_4096

    out_file="$(mktemp "${TMPDIR:-/tmp}/cab_fbound_out.XXXXXX")"
    err_file="$(mktemp "${TMPDIR:-/tmp}/cab_fbound_err.XXXXXX")"
    f_4095="$(mktemp "${TMPDIR:-/tmp}/cab_4095.XXXXXX")"
    f_4096="$(mktemp "${TMPDIR:-/tmp}/cab_4096.XXXXXX")"

    head -c 4095 /dev/zero | tr '\0' 'a' > "$f_4095"
    head -c 4096 /dev/zero | tr '\0' 'b' > "$f_4096"

    {
        printf "open-file %s\n" "$f_4095"
        printf "open-file %s\n" "$f_4096"
        echo "quit"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "page: loaded $f_4095 (4095 bytes)" "$out_file"
    grep -q "open-file: failed" "$err_file"

    rm -f "$out_file" "$err_file" "$f_4095" "$f_4096"
}

run_file_boundary_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_file_boundary_tests "./build/c-agent-browser-san"
fi
echo "file_boundary_smoke_test: OK"




run_extra_calc_history_tests() {
    local bin="$1"
    local out_file err_file long_cmd i

    out_file="$(mktemp "${TMPDIR:-build}/cab_extra_out.XXXXXX")"
    err_file="$(mktemp "${TMPDIR:-build}/cab_extra_err.XXXXXX")"
    long_cmd="$(head -c 600 /dev/zero | tr '\0' 'x')"

    {
        echo "calc 2.5"
        echo "calc-add -1.25"
        echo "calc-sub 1.5"
        echo "calc-mul 4"
        echo "calc-div 2"
        echo "calc-div 0"
        i=1
        while [ "$i" -le 300 ]; do
            printf "calc %d\n" "$i"
            i=$((i + 1))
        done
        printf "note %s\n" "$long_cmd"
        echo "history"
        echo "quit"
    } | "$bin" >"$out_file" 2>"$err_file"

    grep -q "calc: 2.5" "$out_file"
    grep -q "calc: -0.5" "$out_file"
    grep -q "calc-div: failed" "$err_file"
    grep -q "input: line too long" "$err_file"
    grep -q "<line too long>" "$out_file"
    grep -q "stats: stored=64 total=307 failed=2" "$out_file"

    rm -f "$out_file" "$err_file"
}

run_extra_calc_history_tests "./build/c-agent-browser"
if [ -x "./build/c-agent-browser-san" ]; then
    run_extra_calc_history_tests "./build/c-agent-browser-san"
fi
echo "extra_calc_history_smoke_test: OK"

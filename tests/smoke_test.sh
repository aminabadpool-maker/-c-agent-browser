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

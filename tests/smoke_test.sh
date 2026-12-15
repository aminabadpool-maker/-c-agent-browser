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

#!/usr/bin/env bash
set -euo pipefail

mkdir -p include src tests

cat <<'EOF' > Makefile
CC ?= cc
CFLAGS := -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude
SAN_FLAGS := -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer

BIN := build/c-agent-browser
SRCS := src/main.c src/calc.c src/scratchpad.c src/browser_core.c src/term_pipe.c
HDRS := include/calc.h include/scratchpad.h include/browser.h include/term_pipe.h

.PHONY: all san test clean

all: $(BIN)

$(BIN): $(SRCS)$(HDRS) | build
	$(CC)$(CFLAGS) $(SRCS) -o$(BIN)

san: $(SRCS) $(HDRS) \vert{} build$(CC) $(CFLAGS)$(SAN_FLAGS) $(SRCS) -o$(BIN)-san

test: all
	sh tests/smoke_test.sh

build:
	mkdir -p build

clean:
	rm -rf build

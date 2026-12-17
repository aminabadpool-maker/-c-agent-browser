CC ?= cc
CFLAGS := -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS := -lm
SAN_FLAGS := -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer

BIN := build/c-agent-browser
SRCS := src/main.c src/calc.c src/scratchpad.c src/browser_core.c src/term_pipe.c src/history.c
HDRS := include/calc.h include/scratchpad.h include/browser.h include/term_pipe.h include/history.h

.PHONY: all san test clean
.PHONY: pi

all: $(BIN)

$(BIN): $(SRCS) $(HDRS) | build
	$(CC) $(CFLAGS) $(SRCS) -o $(BIN) $(LDFLAGS)

san: $(SRCS) $(HDRS) | build
	$(CC) $(CFLAGS) $(SAN_FLAGS) $(SRCS) -o $(BIN)-san $(LDFLAGS)

test: all
	sh tests/smoke_test.sh

build:
	mkdir -p build

clean:
	rm -rf build

pi: CFLAGS = -std=c11 -O3 -march=native -Wall -Wextra -Wpedantic -Iinclude
pi: clean all test

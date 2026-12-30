# c-agent-browser

A minimalist, terminal-first C11 browser workspace built for AI agents and keyboard-driven workflows.

## Design Principles

- **Terminal & Pipeline First**: Commands stream over `stdin` and compose with shell pipelines (`grep`, `wc`, `awk`) without UI switching.
- **Static & Bounded Buffers**: Fixed-size C11 buffers with zero hidden heap bloat, verified under ASan and UBSan.
- **Ephemeral vs. Persistent Intent**:
  - **Calculator (`calc`)**: Holds an immediate value or phone number in view until cleared or overwritten.
  - **Scratchpad (`note`)**: Keeps intermediate values (such as `price: 1000 USD` or `dest: New York`) across steps until explicitly deleted or saved.

## Commands

- `open-file <path>` / `grep <pattern>` / `pipe <shell-cmd>`
- `calc <value>` / `calc-add <n>` / `calc-sub <n>` / `calc-mul <n>` / `calc-div <n>` / `calc-clear`
- `history` / `history <n>` / `history-clear`
- `note <text>` / `notes` / `note-del <idx>` / `note-save <path>`
- `quit` / `exit`

## Fixed Limits

- Max page / pipe buffer: `4096` bytes (`4095` usable bytes + `NUL` terminator, `CAB_PIPE_OUT_MAX`)
- Max scratchpad notes: `64` (`CAB_SP_MAX_NOTES`)

## Strengths & Engineering Highlights

- **Modular C11 Architecture**: Clear separation across `browser_core`, `calc`, `history`, `scratchpad`, `term_pipe`, and `main`, delivering high command throughput on `aarch64` (~780k–805k cmds/s in release builds on 500k-command workloads).
- **Predictable Fixed-Buffer Memory**: Avoids ad-hoc heap churn on hot paths, enforces explicit length bounds (`strnlen`, `SIZE_MAX`, fixed buffer limits), and guarantees `NUL`-terminated strings.
- **Numeric & Parser Hardening**: Guards floating-point operations and parsed doubles with `isfinite` and `errno` checks, rejects negative limits/indices where unsigned bounds apply, and drains oversized input lines safely.
- **Resilient Pipe Execution**: Bounds captured output, drains remaining child output to avoid pipe stalls, inspects `ferror` on stream reads, and records child exit status.
- **Sanitizer-Backed Verification**: Validates both release and `ASan`/`UBSan` builds against smoke tests covering history stats, arithmetic overflow, and long-line matching alongside repeatable benchmarks.

## Build, Tests & Benchmark

### Build (Release & Sanitizers)

```bash
make clean
make all
make san
```

### Run Smoke Tests

```bash
make test
```

Or run the smoke test script directly:

```bash
sh tests/smoke_test.sh
```

### Run Throughput Benchmark

```bash
bash ~/final_verify_cab.sh 500000 --null-stdout
```

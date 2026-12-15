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
- `calc <value>` / `calc?` / `calc-clear`
- `note <text>` / `notes` / `note-del <idx>` / `note-save <path>`
- `quit` / `exit`

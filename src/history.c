#include "history.h"
#include <stdio.h>
#include <string.h>

void hist_init(CommandHistory *h) {
    if (!h) return;
    memset(h, 0, sizeof(*h));
}

void hist_clear(CommandHistory *h) {
    if (!h) return;
    size_t total = h->total_commands;
    size_t failed = h->failed_commands;
    memset(h, 0, sizeof(*h));
    h->total_commands = total;
    h->failed_commands = failed;
}

int hist_record(CommandHistory *h, const char *cmd, int status) {
    if (!h || !cmd || cmd[0] == '\0') return -1;

    size_t idx = (h->head + h->count) % CAB_HIST_CAP;
    if (h->count == CAB_HIST_CAP) {
        idx = h->head;
        h->head = (h->head + 1) % CAB_HIST_CAP;
    } else {
        h->count++;
    }

    size_t len = strlen(cmd);
    size_t copy_len = (len >= CAB_HIST_CMD_LEN) ? (CAB_HIST_CMD_LEN - 1) : len;
    memcpy(h->entries[idx].cmd, cmd, copy_len);
    h->entries[idx].cmd[copy_len] = '\0';
    h->entries[idx].seq = ++h->total_commands;
    h->entries[idx].status = status;

    if (status != 0) {
        h->failed_commands++;
    }
    return 0;
}

size_t hist_print_last(const CommandHistory *h, size_t limit) {
    if (!h) return 0;

    size_t start = 0;
    if (limit > 0 && limit < h->count) {
        start = h->count - limit;
    }

    size_t printed = 0;
    for (size_t i = start; i < h->count; ++i) {
        size_t idx = (h->head + i) % CAB_HIST_CAP;
        const HistoryEntry *e = &h->entries[idx];
        printf("#%zu [rc=%d] %s\n", e->seq, e->status, e->cmd);
        printed++;
    }

    printf("stats: stored=%zu total=%zu failed=%zu\n",
           h->count, h->total_commands, h->failed_commands);
    return printed;
}

#ifndef CAB_HISTORY_H
#define CAB_HISTORY_H

#include <stddef.h>

#define CAB_HIST_CAP      64
#define CAB_HIST_CMD_LEN  256

typedef struct {
    size_t seq;
    int status;
    char cmd[CAB_HIST_CMD_LEN];
} HistoryEntry;

typedef struct {
    HistoryEntry entries[CAB_HIST_CAP];
    size_t head;
    size_t count;
    size_t total_commands;
    size_t failed_commands;
} CommandHistory;

void hist_init(CommandHistory *h);
void hist_clear(CommandHistory *h);
int hist_record(CommandHistory *h, const char *cmd, int status);
size_t hist_print_last(const CommandHistory *h, size_t limit);

#endif

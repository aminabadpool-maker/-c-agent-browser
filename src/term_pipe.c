#include "term_pipe.h"
#include <stdio.h>
#include <string.h>

int pipe_exec(const char *cmd, PipeResult *res) {
    if (!cmd || cmd[0] == '\0' || !res) return -1;

    memset(res, 0, sizeof(*res));
    FILE *fp = popen(cmd, "r");
    if (!fp) return -1;

    size_t total = 0;
    while (total < CAB_PIPE_OUT_MAX - 1) {
        size_t n = fread(res->output + total, 1, (CAB_PIPE_OUT_MAX - 1) - total, fp);
        total += n;
        if (n == 0) break;
    }
    res->output[total] = '\0';
    res->len = total;
    res->exit_status = pclose(fp);
    return 0;
}

void pipe_clear(PipeResult *res) {
    if (!res) return;
    memset(res, 0, sizeof(*res));
}

#include "term_pipe.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

int pipe_exec(const char *cmd, PipeResult *res) {
    if (!cmd || !res) return -1;

    pipe_clear(res);

    FILE *fp = popen(cmd, "r");
    if (!fp) return -1;

    size_t total = 0;
    while (total < CAB_PIPE_OUT_MAX - 1) {
        size_t n = fread(res->output + total, 1, (CAB_PIPE_OUT_MAX - 1) - total, fp);
        if (n == 0) break;
        total += n;
    }

    int read_err = ferror(fp);

    if (!read_err && !feof(fp)) {
        char drain[64];
        while (fread(drain, 1, sizeof(drain), fp) > 0) {
        }
        if (ferror(fp)) {
            read_err = 1;
        }
    }

    res->output[total] = '\0';
    res->len = total;

    int status = pclose(fp);
    if (status == -1) {
        res->exit_status = -1;
        return -1;
    } else if (WIFEXITED(status)) {
        res->exit_status = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        res->exit_status = -WTERMSIG(status);
    } else {
        res->exit_status = status;
    }

    return read_err ? -1 : 0;
}

void pipe_clear(PipeResult *res) {
    if (!res) return;
    memset(res, 0, sizeof(*res));
}

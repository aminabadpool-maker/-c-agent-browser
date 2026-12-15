#ifndef CAB_TERM_PIPE_H
#define CAB_TERM_PIPE_H

#include <stddef.h>

#define CAB_PIPE_OUT_MAX 4096

typedef struct {
    char output[CAB_PIPE_OUT_MAX];
    size_t len;
    int exit_status;
} PipeResult;

int pipe_exec(const char *cmd, PipeResult *res);
void pipe_clear(PipeResult *res);

#endif

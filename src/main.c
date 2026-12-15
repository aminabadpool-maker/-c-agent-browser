#include "browser.h"
#include "calc.h"
#include "scratchpad.h"
#include "term_pipe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAB_LINE_MAX 512

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static void drain_line_remainder(void) {
    int ch;
    while ((ch = getchar()) != EOF) {
        if (ch == '\n') {
            break;
        }
    }
}

static void print_notes(const Scratchpad *sp) {
    for (size_t i = 0; i < sp->count; ++i) {
        printf("[%zu] %s\n", i, sp->notes[i]);
    }
}

int main(void) {
    CalcState calc;
    Scratchpad sp;
    BrowserSession br;
    PipeResult pres;

    calc_init(&calc);
    sp_init(&sp);
    br_init(&br);
    pipe_clear(&pres);

    char line[CAB_LINE_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            drain_line_remainder();
            fprintf(stderr, "input: line too long\n");
            continue;
        }

        trim_newline(line);
        if (line[0] == '\0') continue;

        if (strcmp(line, "quit") == 0 || strcmp(line, "exit") == 0) {
            break;
        } else if (strncmp(line, "open-file ", 10) == 0) {
            if (br_load_file(&br, line + 10) == 0) {
                printf("page: loaded %s (%zu bytes)\n", br.source, br.content_len);
            } else {
                fprintf(stderr, "open-file: failed\n");
            }
        } else if (strncmp(line, "grep ", 5) == 0) {
            if (br_grep(&br, line + 5, 0) < 0) {
                fprintf(stderr, "grep: no page loaded or invalid pattern\n");
            }
        } else if (strcmp(line, "calc-clear") == 0) {
            calc_clear(&calc);
            printf("calc: cleared\n");
        } else if (strncmp(line, "calc ", 5) == 0) {
            if (calc_set_raw(&calc, line + 5) == 0) {
                printf("calc: %s\n", calc.raw);
            } else {
                fprintf(stderr, "calc: invalid input\n");
            }
        } else if (strncmp(line, "pipe ", 5) == 0) {
            pipe_clear(&pres);
            if (pipe_exec(line + 5, &pres) == 0) {
                printf("%s", pres.output);
                if (pres.len > 0 && pres.output[pres.len - 1] != '\n') {
                    putchar('\n');
                }
            } else {
                fprintf(stderr, "pipe: failed\n");
            }
        } else if (strncmp(line, "note ", 5) == 0) {
            if (sp_add(&sp, line + 5) == 0) {
                size_t idx = sp.count - 1;
                printf("note[%zu]: %s\n", idx, sp.notes[idx]);
            } else {
                fprintf(stderr, "note: failed to add\n");
            }
        } else if (strcmp(line, "notes") == 0) {
            print_notes(&sp);
        } else if (strncmp(line, "note-del ", 9) == 0) {
            char *endptr = NULL;
            long idx = strtol(line + 9, &endptr, 10);
            if (endptr == line + 9 || *endptr != '\0' || idx < 0 ||
                sp_delete_at(&sp, (size_t)idx) != 0) {
                fprintf(stderr, "note-del: invalid index\n");
            } else {
                printf("note-del: ok\n");
            }
        } else if (strncmp(line, "note-save ", 10) == 0) {
            if (sp_save_to_file(&sp, line + 10) == 0) {
                printf("note: saved to %s\n", line + 10);
            } else {
                fprintf(stderr, "note-save: failed\n");
            }
        } else {
            fprintf(stderr, "unknown command: %s\n", line);
        }
    }
    return 0;
}

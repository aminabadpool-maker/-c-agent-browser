#include "browser.h"
#include <stdio.h>
#include <string.h>

static int line_has_pattern(const char *start, size_t line_len, const char *pattern, size_t pat_len) {
    if (!start || !pattern || pat_len == 0 || line_len < pat_len) {
        return 0;
    }

    size_t max_offset = line_len - pat_len;
    for (size_t off = 0; off <= max_offset; ++off) {
        if (memcmp(start + off, pattern, pat_len) == 0) {
            return 1;
        }
    }
    return 0;
}

void br_init(BrowserSession *br) {
    if (!br) return;
    memset(br, 0, sizeof(*br));
}

int br_load_text(BrowserSession *br, const char *source, const char *text) {
    if (!br || !text) return -1;
    size_t tlen = strlen(text);
    if (tlen >= CAB_BR_BUF_LEN) return -1;

    const char *src = (source && source[0] != '\0') ? source : "inline";
    size_t slen = strlen(src);
    if (slen >= CAB_BR_TITLE_LEN) return -1;

    memcpy(br->source, src, slen + 1);
    memcpy(br->content, text, tlen + 1);
    br->content_len = tlen;
    br->is_loaded = 1;
    return 0;
}

int br_load_file(BrowserSession *br, const char *path) {
    if (!br || !path || path[0] == '\0') return -1;
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    char buf[CAB_BR_BUF_LEN];
    size_t nread = fread(buf, 1, CAB_BR_BUF_LEN - 1, fp);
    int read_err = ferror(fp);
    int extra = (!read_err && nread == CAB_BR_BUF_LEN - 1) ? fgetc(fp) : EOF;
    if (!read_err) read_err = ferror(fp);
    int truncated = (extra != EOF);
    fclose(fp);
    if (read_err || truncated) return -1;
    buf[nread] = '\0';
    return br_load_text(br, path, buf);
}

int br_grep(const BrowserSession *br, const char *pattern, size_t max_matches) {
    if (!br || !br->is_loaded || !pattern || pattern[0] == '\0') return -1;

    size_t pat_len = strlen(pattern);
    size_t matches = 0;
    size_t line_no = 1;
    const char *p = br->content;

    while (*p != '\0') {
        const char *nl = strchr(p, '\n');
        size_t line_len = nl ? (size_t)(nl - p) : strlen(p);

        if (line_has_pattern(p, line_len, pattern, pat_len)) {
            char line[CAB_BR_BUF_LEN];
            int truncated = 0;
            size_t copy_len = line_len;

            if (copy_len >= sizeof(line) - 1) {
                copy_len = sizeof(line) - 1;
                truncated = 1;
            }

            memcpy(line, p, copy_len);
            line[copy_len] = '\0';

            if (truncated) {
                printf("L%zu: %s [truncated]\n", line_no, line);
            } else {
                printf("L%zu: %s\n", line_no, line);
            }

            matches++;
            if (max_matches > 0 && matches >= max_matches) break;
        }

        line_no++;
        if (!nl) break;
        p = nl + 1;
    }
    return (int)matches;
}

void br_clear(BrowserSession *br) {
    if (!br) return;
    br_init(br);
}

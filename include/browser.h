#ifndef CAB_BROWSER_H
#define CAB_BROWSER_H

#include <stddef.h>

#define CAB_BR_TITLE_LEN 128
#define CAB_BR_BUF_LEN   4096

typedef struct {
    char source[CAB_BR_TITLE_LEN];
    char content[CAB_BR_BUF_LEN];
    size_t content_len;
    int is_loaded;
} BrowserSession;

void br_init(BrowserSession *br);
int br_load_text(BrowserSession *br, const char *source, const char *text);
int br_load_file(BrowserSession *br, const char *path);
int br_grep(const BrowserSession *br, const char *pattern, size_t max_matches);
void br_clear(BrowserSession *br);

#endif

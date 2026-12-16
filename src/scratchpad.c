#include "scratchpad.h"
#include <stdio.h>
#include <string.h>

void sp_init(Scratchpad *sp) {
    if (!sp) return;
    memset(sp, 0, sizeof(*sp));
}

int sp_add(Scratchpad *sp, const char *note) {
    if (!sp || !note || note[0] == '\0') return -1;
    if (sp->count >= CAB_SP_MAX_NOTES) return -1;
    size_t len = strnlen(note, CAB_SP_NOTE_LEN);
    if (len >= CAB_SP_NOTE_LEN) return -1;
    memcpy(sp->notes[sp->count], note, len + 1);
    sp->count++;
    return 0;
}

int sp_delete_at(Scratchpad *sp, size_t index) {
    if (!sp || index >= sp->count) return -1;
    for (size_t i = index; i + 1 < sp->count; ++i) {
        memcpy(sp->notes[i], sp->notes[i + 1], CAB_SP_NOTE_LEN);
    }
    sp->notes[sp->count - 1][0] = '\0';
    sp->count--;
    return 0;
}

void sp_clear(Scratchpad *sp) {
    if (!sp) return;
    sp_init(sp);
}

int sp_save_to_file(const Scratchpad *sp, const char *path) {
    if (!sp || !path || path[0] == '\0') return -1;
    FILE *fp = fopen(path, "w");
    if (!fp) return -1;
    for (size_t i = 0; i < sp->count; ++i) {
        if (fprintf(fp, "%s\n", sp->notes[i]) < 0) {
            fclose(fp);
            return -1;
        }
    }
    return (fclose(fp) == 0) ? 0 : -1;
}

#ifndef CAB_SCRATCHPAD_H
#define CAB_SCRATCHPAD_H

#include <stddef.h>

#define CAB_SP_MAX_NOTES 64
#define CAB_SP_NOTE_LEN 256

typedef struct {
    char notes[CAB_SP_MAX_NOTES][CAB_SP_NOTE_LEN];
    size_t count;
} Scratchpad;

void sp_init(Scratchpad *sp);
int sp_add(Scratchpad *sp, const char *note);
int sp_delete_at(Scratchpad *sp, size_t index);
void sp_clear(Scratchpad *sp);
int sp_save_to_file(const Scratchpad *sp, const char *path);

#endif

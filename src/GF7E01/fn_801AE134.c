#include "types.h"

typedef struct {
    s32 state;
    s32 mode;
    s32 f08;
    s32 f0c;
    s32 f10;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad;
} Entry;

typedef struct {
    s32 used;
    s32 count;
    Entry entries[16];
} Pool;

extern Pool lbl_80365B90;

static inline Entry *allocEntry(void) {
    Entry *p = &lbl_80365B90.entries[0];
    s32 i;

    for (i = lbl_80365B90.count; i > 0; i--) {
        if (p->state == 0) {
            return p;
        }
        p++;
    }
    return 0;
}

void fn_801AE134(void) {
    Entry *e = allocEntry();

    if (e == 0) {
        return;
    }
    e->f08 = 0;
    e->f0c = 0x1f;
    e->f10 = 0x64;
    e->mode = 1;
    e->f14 = 0;
    e->f15 = 0x7f;
    e->f16 = 0xff;
    lbl_80365B90.used++;
    e->state = 1;
}

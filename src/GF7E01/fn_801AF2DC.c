#include "types.h"

extern f32 lbl_80219DE8;

typedef struct Entry {
    s32 used;
    s32 f04;
    u8 pad_08[0x34];
    f32 f3C;
    f32 f40;
    s32 f44;
    s32 f48;
} Entry;

typedef struct DB {
    s32 used;
    s32 f04;
    s32 count;
    Entry e[8];
} DB;

extern DB lbl_80365C58;

Entry *fn_801AF2DC(void) {
    Entry *p = lbl_80365C58.e;
    s32 i;

    for (i = 0; i < lbl_80365C58.count; i++) {
        if (p->used == 0) {
            goto found;
        }
        p++;
    }
    p = 0;
found:

    if (p != 0) {
        f32 v = lbl_80219DE8;

        p->f3C = v;
        p->f40 = v;
        p->f44 = 0;
        p->f48 = 0;
        p->f04 = 0;
        lbl_80365C58.used++;
        p->used = 1;
    }
    return p;
}

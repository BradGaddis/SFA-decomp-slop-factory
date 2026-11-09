#include "types.h"

typedef struct {
    s32 field0;
    u8 pad0[0xC];
    f32 f10;
    s16 s14;
    u8 pad1[6];
    s16 s1c;
    u8 pad2[6];
    u32 key;
} Entry;

typedef struct {
    Entry *entries;
    s32 count;
} Mgr;

extern Mgr *lbl_80386B48;

s32 fn_801944B8(u8 *arg0) {
    Mgr *m = lbl_80386B48;
    s32 ret = 0;
    s32 i = 0;
    s32 off = 0;

    while (i < m->count) {
        Entry *e = (Entry *)((u8 *) m->entries + off);

        if (e->field0 == 0 && e->key == *(u32 *) (arg0 + 8)) {
            ret = 0;
            m->entries[i].f10 = *(f32 *) (arg0 + 0x10);
            m->entries[i].s14 = *(s16 *) (arg0 + 0x14);
            m->entries[i].s1c = *(s16 *) (arg0 + 0x1C);
            break;
        }
        off += 0x28;
        i++;
    }
    return ret;
}

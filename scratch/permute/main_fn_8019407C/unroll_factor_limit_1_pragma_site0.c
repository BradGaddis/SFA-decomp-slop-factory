#pragma ppc_unroll_factor_limit 1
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
extern void *fn_80177750(s32);
extern void *fn_801777F8(s32);

s32 fn_8019407C(s32 n) {
    Mgr *m;
    s32 i;

    if (lbl_80386B48 != NULL) {
        return 0x80000000;
    }
    m = (Mgr *) fn_80177750(8);
    if (m != NULL) {
        m->entries = NULL;
        m->count = -1;
    }
    lbl_80386B48 = m;
    m->entries = (Entry *) fn_801777F8(n * 0x28);
    if (m->entries != NULL) {
        for (i = 0; i < n; i++) {
            m->entries[i].field0 = -1;
        }
        m->count = n;
    }
    return 0;
}

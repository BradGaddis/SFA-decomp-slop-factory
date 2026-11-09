#include "types.h"

typedef struct {
    u32 f00; u32 f04; s32 f08; s32 f0C; s32 f10; s32 f14;
    s16 f18; s16 f1A; s16 f1C; s16 f1E; s16 f20; u8 pad22[2];
} ARQRecord;

typedef struct {
    u8 pad0[0x260];
    u32 flags[720];
    ARQRecord rec[512];
    s16 list[512];
} ARQState;

extern ARQState lbl_802B2CD0;
extern s16 lbl_80385D80;

s32 fn_80067DF4(s32 idx, u32 value, s32 flags) {
    ARQState *st = &lbl_802B2CD0;
    u32 *fl = st->flags;
    s16 *lst = st->list;
    ARQRecord *recs = st->rec;
    ARQRecord *rec;
    s32 n;
    u32 f;
    s16 v;

    n = lbl_80385D80;
    if (n < 0x200 && idx >= 0 && idx < 0x2D0) {
        f = fl[idx];
        if (f != 0) {
            v = lst[n];
            lbl_80385D80 = n + 1;
            rec = &recs[v];
            rec->f04 = value;
            rec->f08 = 0;
            rec->f14 = 0;
            rec->f18 = (s16)idx;
            rec->f20 = rec->f20 + 1;
            rec->f00 = f;
            rec->f0C = 0;
            rec->f10 = -1;
            flags |= 0x2000;
            rec->f1A = (s16)flags;
            rec->f1C = rec->f1A;
            rec->f1E = rec->f1A;
            return v;
        }
    }
    return -1;
}

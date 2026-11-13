#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[2];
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
    ARQRecord *rec;
    ARQState *st;
    u32 f;
    s32 n;
    s16 v;
    u32 b0;

    st = &lbl_802B2CD0;
    if (lbl_80385D80 < 0x200 && idx >= 0 && idx < 0x2D0) {
        f = ((u32 *)((u8 *)st + 0x260))[idx];
        if (f != 0) {
            n = lbl_80385D80;
            v = *(s16 *)((u8 *)st + 0x55A0 + n * 2);
            lbl_80385D80 = n + 1;
            rec = &st->rec[v];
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

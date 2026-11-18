#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad00[0x20];
    s16 count;
    u8 pad22[0x2e];
    u8 *arr;
} FlagObj;

typedef struct {
    u32 __attribute__((aligned(16))) f00;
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
    FlagObj *flags[720];
    ARQRecord rec[512];
    s16 list[512];
} ARQState;

extern "C" ARQState lbl_802B2CD0;
extern "C" s16 lbl_80385D80;
extern "C" s32 lbl_80385D88;
extern "C" s32 lbl_80385D8C;
extern "C" s16 lbl_80385D98;

extern "C" const f32 lbl_80387DA0;
extern "C" const f32 lbl_80387DA4;
extern "C" const f32 lbl_80387DB4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 f20[0xC];
    f32 f2C;
    u32 f30;
} Out;

extern "C" void fn_80016560(s32, s32, s32);
extern "C" void fn_80016388(s32, s32);
extern "C" f32 fn_80065554(s16, Vec *, void *, u32, u32, f32);
extern "C" void fn_800672D8(s16, u32, u32, s32, f32 *, s32, Vec *);
extern "C" void fn_80066F38(void *, s32);

extern "C" f32 fn_80065284(Vec *pos, Out *out, u32 a2, u32 a3, f32 budget) {
    ARQState *st = &lbl_802B2CD0;
    ARQRecord *rec;
    ARQRecord *e;
    FlagObj **fl;
    FlagObj *fg;
    s16 *p;
    f32 used;
    f32 remaining;
    s32 sub;
    s32 sub2;
    s32 best;
    s32 i;
    s16 v;
    u32 w2;
    f32 w;

    p = st->list;
    fn_80016560(3, 1, -0xf10);
    remaining = budget;
    used = lbl_80387DB4;
    best = -1;
    sub = -1;
    for (i = 0; i < lbl_80385D80; i++, p++) {
        w = fn_80065554(*p, pos, NULL, a2, a3, remaining);
        if (w >= lbl_80387DA4) {
            remaining -= w;
            best = *p;
            sub = lbl_80385D88;
            sub2 = lbl_80385D8C;
            used = budget - remaining;
        }
    }
    if (out != NULL) {
        out->f00 = best;
        out->f04 = (s16) sub;
        e = st->rec;
        if ((best < 0) || (best >= 0x200) || (e[best].f00 == 0)) {
            v = -1;
        } else {
            v = e[best].f20;
        }
        out->f02 = v;
        if ((best < 0) || (best >= 0x200)) {
            out->f06 = lbl_80385D98;
        } else {
            rec = &st->rec[best];
            if ((rec->f18 < 0) || (rec->f18 >= 0x2d0)) {
                out->f06 = lbl_80385D98;
            } else {
                fl = st->flags;
                fg = fl[rec->f18];
                if (fg == NULL) {
                    out->f06 = lbl_80385D98;
                } else if ((sub < 0) || (sub >= fg->count)) {
                    out->f06 = lbl_80385D98;
                } else {
                    out->f06 = (s8) fg->arr[sub * 0x10 + 8];
                }
            }
        }
        rec = &st->rec[best];
        if ((best < 0) || (best >= 0x200) || (rec->f00 == 0)) {
            out->f08 = lbl_80387DA4;
            out->f0C = lbl_80387DA0;
            out->f10 = lbl_80387DA4;
        } else {
            fn_800672D8(rec->f18,rec->f04,rec->f08,sub,(f32 *)(&out->f08),sub2,pos);
        }
        if (used >= lbl_80387DA4) {
            out->f14 = pos->x - remaining * out->f08;
            out->f18 = pos->y - remaining * out->f0C;
            out->f1C = pos->z - remaining * out->f10;
        }
        out->f2C = used;
        fn_80066F38((void *)(out->f20),best);
        e = st->rec;
        if ((best < 0) || (best >= 0x200) || (e[best].f00 == 0)) {
            w2 = 0;
        } else {
            w2 = e[best].f0C;
        }
        out->f30 = w2;
    }
    fn_80016388(3, 1);
    return used;
}

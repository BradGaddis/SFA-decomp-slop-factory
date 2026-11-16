#include "types.h"

typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u32 unk1C;
    s16 unk20;
    s16 unk22;
} Entry;

typedef struct {
    u8 pad00[0x20];
    s16 unk20;
    u8 pad22[0x2E];
    u8 *unk50;
} Shape;

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    f32 unk2C;
    u32 unk30;
} Out;

extern Entry lbl_802B3A70[];
extern Shape *lbl_802B2F30[];
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern f32 lbl_80385D90;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB4;

extern f32 fn_80064278(s16, u32, u32, f32 *, s32, s32);
extern void fn_800672D8(s16, u32, u32, s32, f32 *, s32, f32 *);
extern void fn_80066F38(u32 *, s32);

f32 fn_80063F9C(s32 arg0, f32 *arg1, s32 arg2, Out *out, u32 *arg4, s32 arg5) {
    f32 v;
    s16 w;
    u32 n;
    s32 i;
    s32 j;
    s32 k;

    v = lbl_80387DB4;
    lbl_80385D84 = -1;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if ((arg0 >= 0) && (arg0 < 0x200)) {
        Entry *e = &lbl_802B3A70[arg0];

        if ((arg4 == NULL) || (e->unk0C != (u32) arg4)) {
            if ((((e->unk1A & arg5) & 0x3000) == 0) &&
                (((e->unk1A & arg5) & 0xFFF) != 0)) {
                v = fn_80064278(e->unk18, e->unk04, e->unk08, arg1, arg2, 0);
            }
        }
    }
    if (v >= lbl_80387DA4) {
        lbl_80385D84 = arg0;
    }
    if (out != NULL) {
        out->unk00 = lbl_80385D84;
        out->unk04 = lbl_80385D88;
        i = lbl_80385D84;
        if ((i < 0) || (i >= 0x200) || (lbl_802B3A70[i].unk00 == 0)) {
            w = -1;
        } else {
            w = lbl_802B3A70[i].unk20;
        }
        out->unk02 = w;
        i = lbl_80385D84;
        j = lbl_80385D88;
        if ((i < 0) || (i >= 0x200)) {
            w = lbl_80385D98;
        } else {
            Entry *e = &lbl_802B3A70[i];

            if ((e->unk18 < 0) || (e->unk18 >= 0x2D0)) {
                w = lbl_80385D98;
            } else {
                Shape *s = lbl_802B2F30[e->unk18];

                if (s == NULL) {
                    w = lbl_80385D98;
                } else if ((j < 0) || (j >= s->unk20)) {
                    w = lbl_80385D98;
                } else {
                    w = (s8) s->unk50[j * 0x10 + 8];
                }
            }
        }
        out->unk06 = w;
        i = lbl_80385D84;
        j = lbl_80385D88;
        k = lbl_80385D8C;
        if ((i < 0) || (i >= 0x200) || (lbl_802B3A70[i].unk00 == 0)) {
            out->unk08 = lbl_80387DA4;
            out->unk0C = lbl_80387DA0;
            out->unk10 = lbl_80387DA4;
        } else {
            Entry *e = &lbl_802B3A70[i];

            fn_800672D8(e->unk18, e->unk04, e->unk08, j, &out->unk08, k, &arg1[9]);
        }
        if (v >= lbl_80387DA4) {
            f32 t = lbl_80385D90 - v;

            out->unk14 = arg1[9] - t * out->unk08;
            out->unk18 = arg1[10] - t * out->unk0C;
            out->unk1C = arg1[11] - t * out->unk10;
        }
        out->unk2C = v;
        fn_80066F38(&out->unk20, lbl_80385D84);
        i = lbl_80385D84;
        if ((i < 0) || (i >= 0x200) || (lbl_802B3A70[i].unk00 == 0)) {
            n = 0;
        } else {
            n = lbl_802B3A70[i].unk0C;
        }
        out->unk30 = n;
    }
    return v;
}

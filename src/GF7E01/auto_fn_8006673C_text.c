#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    s16 f18;
    s16 f1A;
    u32 f1C;
    s16 f20;
    s16 f22;
} Ent;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 pad08[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0xC];
    f32 f2C;
    u32 f30;
} Out;

extern Ent lbl_802B3A70[];
extern u32 lbl_802B3A70w[];
extern u8 *lbl_802B2F30[];
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern f32 lbl_80387DA4;
extern f32 fn_80066988(s32, u32, u32, u8 *, s32, f32);
extern void fn_80067098(s32, s32, u8 *);
extern void fn_80066F38(u8 *, s32);

f32 fn_8006673C(s32 id, f32 val, u8 *in, Out *out, u32 handle, s32 mask) {
    Ent *e;
    u8 *p;
    s32 bits;
    s32 r;

    lbl_80385D84 = -1;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if (id < 0 || id >= 0x200)
        goto skip;
    e = &lbl_802B3A70[id];
    if (handle == 0 || e->f0C != handle) {
        bits = e->f1A & mask;
        if ((bits & 0x3000) == 0 && (bits & 0xFFF) != 0)
            val = fn_80066988(e->f18, e->f04, e->f08, in, 0, val);
    }
skip:
    if (lbl_80385D88 >= 0)
        lbl_80385D84 = id;
    if (out == NULL)
        goto end;
    out->f00 = (s16)lbl_80385D84;
    out->f04 = (s16)lbl_80385D88;
    if (!(lbl_80385D84 >= 0 && lbl_80385D84 < 0x200 && lbl_802B3A70w[lbl_80385D84 * 9] != 0))
        r = -1;
    else
        r = *(s16 *)((u8 *)lbl_802B3A70w + lbl_80385D84 * 0x24 + 0x20);
    out->f02 = (s16)r;
    if (id < 0 || id >= 0x200) {
        r = lbl_80385D98;
        goto store2;
    }
    {
        s32 t = lbl_802B3A70[id].f18;
        if (t < 0 || t >= 0x2D0) {
            r = lbl_80385D98;
            goto store2;
        }
        p = lbl_802B2F30[t];
        if (p == NULL) {
            r = lbl_80385D98;
            goto store2;
        }
        if (lbl_80385D88 < 0 || lbl_80385D88 >= *(s16 *)(p + 0x20)) {
            r = lbl_80385D98;
            goto store2;
        }
        r = *(s8 *)(*(u8 **)(p + 0x50) + lbl_80385D88 * 0x10 + 8);
        goto store2;
    }
store2:
    out->f06 = (s16)r;
    fn_80067098(id, lbl_80385D88, (u8 *)out + 8);
    out->f14 = *(f32 *)(in + 0);
    out->f18 = val;
    out->f1C = *(f32 *)(in + 8);
    out->f2C = lbl_80387DA4;
    fn_80066F38((u8 *)out + 0x20, lbl_80385D84);
    if (lbl_80385D84 < 0 || lbl_80385D84 >= 0x200)
        goto zero3;
    if (lbl_802B3A70w[lbl_80385D84 * 9] == 0)
        goto zero3;
    r = *(s32 *)((u8 *)lbl_802B3A70w + lbl_80385D84 * 0x24 + 0xC);
    goto store3;
zero3:
    r = 0;
store3:
    out->f30 = r;
end:
    return val;
}

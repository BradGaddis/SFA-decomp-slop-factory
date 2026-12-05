#include "types.h"

typedef struct Level {
    s16 f00;
    s16 f02;
    s16 f04;
    u8 pad06[2];
    f32 f08;
    s16 f0C;
    u8 pad0E[0xC];
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[6];
} Level;

extern u8 lbl_80223A50[];
extern u8 lbl_802A2B60[];
extern Level lbl_802A3050[];
extern u8 lbl_802B2900[];

extern const f32 lbl_803870B8;
extern const f32 lbl_803870BC;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870E8;
extern const f32 lbl_803870EC;

extern void fn_800267A4(void);
extern void fn_800269D0(void);
extern void *fn_8003D1D4(void *heap, u32 id, s32 a, u32 b);
extern void fn_8002010C(void *p, s32 a, s32 b);
extern void fn_8015E8DC(void *p, void *q, f32 v);
extern void fn_8015E874(void *d, void *s, void *v);
extern void fn_8015E904(void *p, void *q);
extern void fn_800911D4(s32 idx, void *p, s32 a, void *owner, f32 x, f32 y);
extern void fn_80091A44(u8 a, s32 idx, s32 b, s32 c, void *owner, f32 x, f32 y);
extern void fn_8012632C(s32 a, s32 b);
extern void fn_800D12C0(void *p, s32 id, void *q, s32 a, s32 b);

static inline s16 lvl_f1C(s32 id) { return lbl_802A3050[id].f1C; }

f32 fn_80026E94(u32 arg0, u8 *arg1, void *arg2, void *arg3, s32 arg4, u32 *arg5)
{
    s32 off;
    f32 f31;
    u8 kind;
    s32 idx4;
    Level *rec;
    Level *rec4;
    void *obj;
    s32 v;

    if (arg4 < 0 || arg4 >= 0xA8) {
        return lbl_803870B8;
    }
    off = arg4 * 0x28;
    f31 = (f32) * (s16 *)((u8 *)lbl_802A3050 + off + 0x20) / lbl_803870E8;
    if (arg1 != 0 && (arg1[5] & 8) != 0) {
        kind = arg1[0xE6];
    } else if (arg1 != 0 && (arg1[5] & 0x20) != 0) {
        kind = 5;
    } else {
        kind = 4;
    }
    obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (obj != 0) {
    rec = (Level *)((u8 *)lbl_802A3050 + off);
    fn_8002010C(obj, 1, 0);
    *(void **)((u8 *)obj + 0x20) = (void *)fn_800267A4;
    *(u32 *)((u8 *)obj + 0x24) = 0;
    *(u32 *)((u8 *)obj + 0x2C) = 0;
    if (arg4 == 0x17 || arg4 == 0x20) {
        *(void **)((u8 *)obj + 0x20) = (void *)fn_800269D0;
        *(f32 *)((u8 *)obj + 0x150) = lbl_803870EC;
        if ((u16)kind < 4) {
            *(u8 *)(lbl_802A2B60 + (u16)kind * 0x48 + 0xD) = 1;
        }
    }
    idx4 = arg4;
    if (arg4 < 0 || arg4 >= 0xA8) {
        idx4 = 0;
    }
    rec4 = &lbl_802A3050[idx4];
    fn_8015E8DC((u8 *)obj + 0xC0, arg3, (f32)rec4->f1E / lbl_803870E8);
    fn_8015E874((u8 *)obj + 0xC0, (u8 *)obj + 0xC0, arg2);
    *(u32 *)((u8 *)obj + 0x134) = idx4;
    fn_8015E904((u8 *)obj + 0xD0, arg3);
    *(f32 *)((u8 *)obj + 0xDC) = (f32)rec4->f00 / lbl_803870BC;
    *(f32 *)((u8 *)obj + 0xE0) = (f32)rec4->f02 / *(f32 *)((u8 *)obj + 0xDC);
    *(s16 *)((u8 *)obj + 0x138) = kind;
    *(u32 *)((u8 *)obj + 0xE4) = (u32)arg1;
    *(s16 *)((u8 *)obj + 0x10C) = idx4;
    *(u8 *)((u8 *)obj + 0x10E) = kind;
    *(u8 *)((u8 *)obj + 0x104) = 3;
    *(f32 *)((u8 *)obj + 0x100) = (f32)rec4->f0C / lbl_803870E8;
    *(u32 *)((u8 *)obj + 0x108) = ~(s32)rec4->f1A & 0x7F0;
    if ((u16)kind < 4) {
        *(u32 *)((u8 *)obj + 0x108) &= ~(1u << (u16)kind);
    } else if ((u16)kind == 5) {
        *(u32 *)((u8 *)obj + 0x108) &= ~0x100u;
    }
    *(f32 *)((u8 *)obj + 0x148) = (f32) * (s16 *)((u8 *)rec + 4) / ((f32) * (s16 *)((u8 *)rec + 0) / lbl_803870BC);
    *(f32 *)((u8 *)obj + 0x14C) = *(f32 *)((u8 *)lbl_802A3050 + off + 8);
    *(u32 *)((u8 *)obj + 0x140) = (u32)arg5;
    if (arg5 != 0) {
        *(u32 *)((u8 *)obj + 0x144) = *arg5;
    }
    if ((u8)kind < 4) {
        if (*(u8 *)(lbl_802A2B60 + 0x13D) == 0 && (u8)kind != 0) {
            v = *(s16 *)(lbl_80223A50 + lvl_f1C(arg4) * 2);
            if (v > 0 && v < 0x115) {
                fn_800911D4(v, (u8 *)obj + 0x80, 0, obj, lbl_803870C8, lbl_803870B8);
            }
        } else {
            v = *(s16 *)(lbl_80223A50 + lvl_f1C(arg4) * 2);
            if (v > 0 && v < 0x115) {
                fn_80091A44((u8)kind, v, 0, 0, obj, lbl_803870C8, lbl_803870B8);
            }
        }
    } else {
        v = *(s16 *)(lbl_80223A50 + lvl_f1C(arg4) * 2);
        if (v > 0 && v < 0x115) {
            fn_800911D4(v, (u8 *)obj + 0x80, 0, obj, lbl_803870C8, lbl_803870B8);
        }
    }
    if ((u16)kind < 4) {
        fn_8012632C((u16)kind, 0);
    }
    fn_800D12C0(obj, arg4, (u8 *)obj + 0x40, 0, 1);
    *(u16 *)((u8 *)obj + 6) = *(u16 *)((u8 *)obj + 6) | 1;
    *(u32 *)((u8 *)obj + 0x34) = *(u32 *)((u8 *)obj + 0x34) + 1;
    }
    return f31;
}

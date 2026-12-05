#include "types.h"

extern u8 lbl_802A6580[];
extern u8 lbl_80223B40[];
extern u8 lbl_802B2900[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u32 lbl_80386170;
extern u32 lbl_80386174;
extern const f32 lbl_80386FBC;
extern const f32 lbl_80386FDC;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FF8;
extern const f32 lbl_80387040;
extern const f32 lbl_80387044;
extern const f64 lbl_80386FC0;

extern void *fn_8003D1D4(void *a, u32 b, u32 c, u32 d);
extern void fn_8002010C(void *p, u32 a, u32 b);
extern void fn_80023498(void);
extern void fn_80023218(void);
extern void fn_800231D4(void);
extern void fn_80031484(void *p);
extern f64 fn_80066520(f32 *a, f32 *b, u32 c, u32 d);
extern void fn_800D335C(void *out, const void *tag, void *a, u32 line, const void *b,
                        u32 c, u32 d, u32 e, f32 f);
extern void fn_800D2EF8(void *out, void *v);
extern void fn_800D32DC(void *out, u32 mode, f32 a, f32 b);
extern void fn_800D1834(void *out, void *p, s32 n);
extern void fn_80021B58(u32 a0, u32 a1, u32 a2, u32 a3, u8 *a4, u32 a5);

void *fn_80022E80(u32 arg0, f32 *arg1, u8 arg2, u16 arg3, u8 arg4) {
    u8 *obj;
    u8 *rec;
    u8 idx;
    f32 sp3C[3];
    f32 sp48[0xD];
    u32 sp34[2];
    u32 sp2C[2];
    u32 sp24[2];
    u32 sp1C[2];
    u32 sp14[2];
    u32 spC[2];
    u32 sp8;
    u32 v0;
    u32 v1;
    u32 off;
    s32 v2;
    f32 percent;
    f32 f2;
    f32 f3;
    f32 f4;
    f64 d;

    idx = arg2;
    if (idx >= 0x1E) {
        return 0;
    }
    if ((s8) lbl_802A6580[idx] == 0) {
        return 0;
    }
    obj = fn_8003D1D4(lbl_802B2900, arg0, 0, 0x220);
    if (obj != 0) {
    fn_8002010C(obj, 9, 0);
    *(void **) (obj + 0x20) = (void *) fn_80023498;
    *(void **) (obj + 0x24) = (void *) fn_80023218;
    if (idx == 0x1D) {
        *(void **) (obj + 0x2C) = (void *) fn_800231D4;
    }
    off = idx * 0xE;
    rec = lbl_80223B40 + off;
    v0 = *(u16 *) (rec + 0xC);
    v1 = rec[5];
    *(u32 *) (obj + 0xA8) = v0;
    *(u16 *) (obj + 0x16E) = v1;
    *(u16 *) (obj + 0x168) = (u8) arg2;
    *(u8 *) (obj + 0x173) = arg4;
    v2 = *(u8 *) (obj + 0x173);
    if (v2 != 1) {
        *(f32 *) (obj + 0x15C) = lbl_80387040;
        *(s16 *) (obj + 0x16A) = -1;
    } else {
        *(f32 *) (obj + 0x15C) = lbl_80387044;
        *(u16 *) (obj + 0x16A) = arg3;
    }
    *(u8 *) (obj + 0x170) = 6;
    percent = (f32) lbl_80223B40[off + 4] / lbl_80386FBC;
    if (lbl_802A2B60[0x13F] == 1 && lbl_80223B40[off + 6] == 0) {
        percent *= lbl_80386FDC;
    }
    *(f32 *) (obj + 0x9C) = percent;
    *(f32 *) (obj + 0xA0) = percent;
    *(f32 *) (obj + 0xA4) = percent;
    fn_80031484(obj + 0x130);
    f4 = arg1[0];
    f3 = arg1[1];
    f2 = arg1[2];
    *(f32 *) (obj + 0xE0) = f4;
    *(f32 *) (obj + 0xE4) = f3;
    *(f32 *) (obj + 0xE8) = f2;
    *(f32 *) (obj + 0x160) = (f32)(s8) lbl_80223B40[off + 3] / lbl_80386FBC;
    if (lbl_80223B40[off + 6] != 0) {
        sp3C[0] = f4;
        sp3C[1] = lbl_80386FF8 + f3;
        sp3C[2] = f2;
        d = fn_80066520(sp3C, sp48, 0, 0x7FF);
        sp3C[1] = d;
        *(f32 *) (obj + 0xE4) = (f32) d;
        if (*(u32 *) ((u8 *) sp48 + 0x30) != 0) {
            *(u8 *) (obj + 0x175) = 1;
        }
        fn_800D335C(sp34, &lbl_80386170, obj, 0x29D, lbl_802A2B50, 0, 0, 1, lbl_80386FC8);
        sp2C[0] = lbl_80386170;
        sp2C[1] = lbl_80386174;
        fn_800D32DC(sp2C, 1, lbl_80386FD0, lbl_80386FBC);
        sp24[0] = lbl_80386170;
        sp24[1] = lbl_80386174;
        sp8 = *(u32 *) &lbl_80223B40[off + 7];
        fn_800D1834(sp24, &sp8, -1);
        sp1C[0] = lbl_80386170;
        sp1C[1] = lbl_80386174;
        fn_800D2EF8(sp1C, obj + 0xF0);
        fn_800D335C(sp14, &lbl_80386170, obj, 0x43, lbl_802A2B50, 0, 0, 1, lbl_80386FC8);
        spC[0] = lbl_80386170;
        spC[1] = lbl_80386174;
        fn_800D2EF8(spC, obj + 0xF0);
    }
    fn_80021B58((u32) obj, (u32) (obj + 0x40), (u8) arg2, 0, obj + 0x210, (u32) (obj + 0x1D0));
    *(f32 *) (obj + 0x80) = *(f32 *) (obj + 0xE0);
    *(f32 *) (obj + 0x84) = *(f32 *) (obj + 0xE4);
    *(f32 *) (obj + 0x88) = *(f32 *) (obj + 0xE8);
    }
    return obj;
}

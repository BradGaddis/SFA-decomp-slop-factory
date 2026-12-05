#include "types.h"

extern u8 lbl_8020A208[];
extern const f32 lbl_803871E8;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern const f32 lbl_8038721C;
extern f32 lbl_80387240;

extern u8 *fn_8002B934(u8 *);
extern u32 fn_80031934(u32, s32, u32, u32);
extern void fn_800CF3D0(u8 *, s32, u8 *, u8 *, u32, f32);
extern u32 fn_80091A44(u8, u32, u32, u32, u32, f32, f32);
extern void fn_80091020(s32, f32);
extern void fn_800D335C(void *, u8 *, u8 *, u32, u32, u32, u32, u32, f32);
extern void fn_800D2DF8(void *, u8 *);
extern void fn_800D2D78(void *, u8 *);
extern void fn_800D1D54(void *, u32);
extern void fn_800D23DC(void *, f32);
extern void fn_800D32DC(void *, u32, u32, f32, f32);

typedef struct {
    u32 a;
    u32 b;
} Pair;

void fn_8002B6B4(u8 *arg0) {
    u8 *sub;
    u8 *p;
    u32 eq;
    Pair p30;
    Pair p28;
    Pair p20;
    Pair p18;
    Pair p10;
    Pair p8;

    sub = fn_8002B934(arg0);
    if (sub == 0) {
        return;
    }
    *(u32 *)(arg0 + 0x90) = fn_80031934(*(u32 *)(arg0 + 0x90), -*(s32 *)(sub + 0x2F4), 0x2F8, 1);
    if (*(s8 *)(sub + 0x313) != 0) {
        fn_800CF3D0(arg0, (s32)*(s8 *)(sub + 0x30A), arg0 + 0x40, lbl_8020A208, 1, lbl_80387200);
    }
    if (*(s8 *)(sub + 0x312) != 0 && *(u8 *)(sub + 0xE6) < 4) {
        if (*(s32 *)(arg0 + 0x13C) == -1) {
            *(u32 *)(arg0 + 0x13C) =
                fn_80091A44(*(u8 *)(sub + 0xE6), 5, 0, 0, 0, lbl_80387200, lbl_803871EC);
        }
    } else {
        if (*(s32 *)(arg0 + 0x13C) != -1) {
            fn_80091020(*(s32 *)(arg0 + 0x13C), lbl_803871EC);
            *(s32 *)(arg0 + 0x13C) = -1;
        }
    }
    if (*(s8 *)(sub + 0x311) != 0) {
        p = *(u8 **)(arg0 + 0x134);
        eq = 0;
        if (p != 0) {
            if (*(u32 *)p == *(u32 *)(arg0 + 0x138)) {
                eq = 1;
            }
        }
        if ((u8)eq != 0) {
            return;
        }
        fn_800D335C(&p30, arg0 + 0x134, arg0, 0x48, 0, 0, 0, 1, lbl_80387240);
        p28.a = *(u32 *)(arg0 + 0x134);
        p28.b = *(u32 *)(arg0 + 0x138);
        fn_800D2DF8(&p28, sub + 0x40);
        p20.a = *(u32 *)(arg0 + 0x134);
        p20.b = *(u32 *)(arg0 + 0x138);
        fn_800D2D78(&p20, sub + 0x1DC);
        p18.a = *(u32 *)(arg0 + 0x134);
        p18.b = *(u32 *)(arg0 + 0x138);
        fn_800D1D54(&p18, 4);
        return;
    }
    p = *(u8 **)(arg0 + 0x134);
    eq = 0;
    if (p != 0) {
        if (*(u32 *)p == *(u32 *)(arg0 + 0x138)) {
            eq = 1;
        }
    }
    if ((u8)eq == 0) {
        return;
    }
    p10.a = *(u32 *)(arg0 + 0x134);
    p10.b = *(u32 *)(arg0 + 0x138);
    fn_800D23DC(&p10, lbl_803871E8);
    p8.a = *(u32 *)(arg0 + 0x134);
    p8.b = *(u32 *)(arg0 + 0x138);
    fn_800D32DC(&p8, 0, *(u32 *)(arg0 + 0x134), lbl_803871EC, lbl_8038721C);
    *(u32 *)(arg0 + 0x134) = 0;
    p = *(u8 **)(arg0 + 0x134);
    *(u32 *)(arg0 + 0x138) = (p != 0) ? *(u32 *)p : 0xFFFFFFFF;
}

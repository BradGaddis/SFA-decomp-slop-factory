#include "types.h"

extern "C" {
__declspec(section ".data") extern u8 lbl_80223B40[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900[];

extern f32 lbl_803851C4;
extern f32 lbl_803851D0;
extern f32 lbl_803851D4;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FE4;
extern const f32 lbl_80386FF8;
extern const f32 lbl_80386FFC;
extern const f32 lbl_80387000;
extern const f32 lbl_80387004;
extern const f32 lbl_80387008;
extern const f32 lbl_8038700C;
extern const f32 lbl_80387010;

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_800226DC();
extern void fn_8002248C();
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D2F78(void *, void *);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D22B4(void *, f32, f32);
extern void fn_800D24DC(void *, f32);
extern void fn_80021B58(void *, void *, s32, s32, s32, s32);
extern void fn_800D335C(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void fn_800D2D78(void *, void *);
extern void fn_800D255C(void *, f32, f32, f32);
}

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define F64(p, o) (*(f64 *)((u8 *)(p) + (o)))

typedef struct { f64 v[8]; } BlkD8;

extern "C" void fn_8002201C(u8 *arg0, u8 *arg1) {
    u8 *p;
    u8 *tbl;
    u8 *a0 = arg0;
    u32 flag;
    s32 tyv;
    f32 fv;
    u8 sp50[8];
    u8 sp48[8];
    u8 sp40[8];
    u8 sp38[8];
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp18[8];
    u8 sp10[8];
    u8 sp8[8];

    if (a0 == 0) {
        return;
    }
    p = (u8 *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p == 0) {
        return;
    }
    fn_8002010C(p, 1, 0);
    U32(p, 0x20) = (u32)fn_800226DC;
    U32(p, 0x24) = (u32)fn_8002248C;
    U16(p, 0x06) |= 1;
    F32(p, 0xC0) = lbl_80386FD0;
    U32(p, 0x150) = 0;
    {
        u32 t154;
        if (U32(p, 0x150) != 0) {
            t154 = U32(U32(p, 0x150), 0);
        } else {
            t154 = 0xFFFFFFFF;
        }
        U32(p, 0x154) = t154;
    }
    U8(p, 0x15C) = U8(arg0, 0x04);
    tbl = lbl_80223B40 + U16(arg1, 0x168) * 0xE;
    U32(p, 0x160) = (u32)tbl;
    *(BlkD8 *)(p + 0x40) = *(BlkD8 *)(arg1 + 0x40);
    {
        u32 q0 = U32(arg1, 0x80), q1 = U32(arg1, 0x84);
        U32(p, 0x80) = q0;
        U32(p, 0x84) = q1;
    }
    U32(p, 0x88) = U32(arg1, 0x88);
    {
        u32 q0 = U32(arg1, 0x90), q1 = U32(arg1, 0x94);
        U32(p, 0x90) = q0;
        U32(p, 0x94) = q1;
    }
    U32(p, 0x98) = U32(arg1, 0x98);
    {
        u32 q0 = U32(arg1, 0x9C), q1 = U32(arg1, 0xA0);
        U32(p, 0x9C) = q0;
        U32(p, 0xA0) = q1;
    }
    U32(p, 0xA4) = U32(arg1, 0xA4);
    U32(p, 0xA8) = U32(arg1, 0xA8);
    U8(p, 0xAC) = U8(arg1, 0xAC);
    U32(p, 0xB0) = U32(arg1, 0xB0);
    U8(p, 0x164) = (u8)S16(arg1, 0x16E);
    *(BlkD8 *)(p + 0x110) = *(BlkD8 *)(arg1 + 0x1D0);
    {
        u32 q0 = U32(arg1, 0x210), q1 = U32(arg1, 0x214);
        U32(sp50, 0) = q0;
        U32(sp50, 4) = q1;
    }
    fn_800D32DC(sp50, 0, lbl_80386FF8, lbl_80386FF8);
    {
        u32 q0 = U32(arg1, 0x210), q1 = U32(arg1, 0x214);
        U32(sp48, 0) = q0;
        U32(sp48, 4) = q1;
    }
    fn_800D32DC(sp48, 1, lbl_80386FFC, lbl_80386FD0);
    {
        u32 q0 = U32(arg1, 0x210), q1 = U32(arg1, 0x214);
        U32(sp40, 0) = q0;
        U32(sp40, 4) = q1;
    }
    fn_800D2F78(sp40, p);
    {
        u32 q0 = U32(arg1, 0x210), q1 = U32(arg1, 0x214);
        U32(sp38, 0) = q0;
        U32(sp38, 4) = q1;
    }
    fn_800D2EF8(sp38, p + 0x110);
    {
        u32 q0 = U32(arg1, 0x210), q1 = U32(arg1, 0x214);
        U32(sp30, 0) = q0;
        U32(sp30, 4) = q1;
    }
    fn_800D22B4(sp30, lbl_80386FC8, lbl_80387000);
    if (U8(lbl_802A2B60, 0x13F) == 1 && U8(lbl_80223B40 + U16(arg1, 0x168) * 0xE, 6) == 0) {
        U32(sp28, 0) = U32(arg1, 0x210);
        U32(sp28, 4) = U32(arg1, 0x214);
        fn_800D24DC(sp28, lbl_80387004);
    } else {
        U32(sp20, 0) = U32(arg1, 0x210);
        U32(sp20, 4) = U32(arg1, 0x214);
        fn_800D24DC(sp20, lbl_80387008);
    }
    {
        u8 ty = U8(tbl, 0);
        if (ty == 0xC || ty == 0x1B || ty == 0x11) {
            fn_80021B58(p, p + 0x40, ty, 1, 0, 0);
        }
    }
    if (U8(tbl, 1) == 1) {
        tyv = 0;
    } else {
        u8 ty = U8(tbl, 0);
        u32 two = 0;
        if (ty == 0x14 || ty == 0x15 || ty == 0x16) {
            two = 1;
        }
        tyv = 1;
        if (two != 0) {
            tyv = 2;
        }
    }
    U32(p, 0x158) = tyv;
    if (lbl_803851D4 == lbl_80386FD0 && (s32)U32(p, 0x158) == 2) {
        U32(p, 0x158) = 1;
    }
    switch ((s32)U32(p, 0x158)) {
    case 0:
        flag = 1;
        F32(p, 0xC4) = lbl_80386FE4;
        F32(p, 0xC8) = lbl_80386FC8;
        break;
    case 1:
        flag = 0;
        F32(p, 0xC4) = lbl_803851C4;
        F32(p, 0xC8) = lbl_80386FF8;
        break;
    case 2:
        flag = 0;
        F32(p, 0xC4) = lbl_803851D0;
        F32(p, 0xC8) = lbl_80386FF8;
        break;
    }
    if (flag != 0) {
        if ((s32)U32(p, 0x158) == 0) {
            fv = lbl_80386FC8;
        } else {
            fv = lbl_8038700C;
        }
        fn_800D335C(sp18, p + 0x150, p, 0x18F, 0, 0, 0, 1, fv);
        {
            u32 q0 = U32(p, 0x150), q1 = U32(p, 0x154);
            U32(sp10, 0) = q0;
            U32(sp10, 4) = q1;
        }
        fn_800D2D78(sp10, p + 0x80);
        {
            u32 q0 = U32(p, 0x150), q1 = U32(p, 0x154);
            U32(sp8, 0) = q0;
            U32(sp8, 4) = q1;
        }
        fn_800D255C(sp8, lbl_80386FD0, lbl_80387010, lbl_80386FD0);
    }
}

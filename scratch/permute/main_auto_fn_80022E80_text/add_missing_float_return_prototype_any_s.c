#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A6580;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386170;
extern s32 lbl_80386174;
extern f32 lbl_80386FBC;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FDC;
extern const f32 lbl_80386FF8;
extern const f32 lbl_80387040;
extern const f32 lbl_80387044;

    extern M2C_UNK fn_800231D4;
    extern M2C_UNK fn_80023218;
    extern M2C_UNK fn_80023498;
u32 fn_80022E80(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spC;
    s32 sp2C;
    f32 sp40;
    f32 sp3C;
    M2C_UNK sp34;
    s32 sp30;
    f32 sp44;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    M2C_UNK sp14;
    M2C_UNK sp48;
    s32 sp10;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f64 temp_f1_2;
    s32 temp_r31;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r5;

    u8 *sp78;
    if ((u8) arg2 >= 0x1EU) {
        return 0U;
    }
    if ((s8) *((u8 *)&lbl_802A6580 + (u8) arg2) == 0) {
        return 0U;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, 0, 0x220);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 9U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80023498);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int)) (fn_80023218);
        if ((u8) arg2 == 0x1D) {
            M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int)) (fn_800231D4);
        }
        temp_r31 = (u8) arg2 * 0xE;
        temp_r3_2 = (u8 *)&lbl_80223B40 + temp_r31;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r3_2, u16 *, 0xC);
        M2C_FIELD(temp_r3, s16 *, 0x16E) = (s16) M2C_FIELD(temp_r3_2, u8 *, 5);
        M2C_FIELD(temp_r3, s16 *, 0x168) = (s16) (u8) arg2;
        M2C_FIELD(temp_r3, u8 *, 0x173) = (u8) arg4;
        if ((s32) M2C_FIELD(temp_r3, u8 *, 0x173) != 1) {
            M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80387040;
            M2C_FIELD(temp_r3, s16 *, 0x16A) = -1;
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80387044;
            M2C_FIELD(temp_r3, s16 *, 0x16A) = (s16) arg3;
        }
        temp_r5 = (u8 *)&lbl_80223B40 + temp_r31;
        M2C_FIELD(temp_r3, s8 *, 0x170) = 6;
        var_f1 = (f32) M2C_FIELD(temp_r5, u8 *, 4) / lbl_80386FBC;
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) && ((u8) M2C_FIELD(temp_r5, u8 *, 6) == 0)) {
            var_f1 *= lbl_80386FDC;
        }
        M2C_FIELD(temp_r3, f32 *, 0x9C) = var_f1;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = var_f1;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = var_f1;
        fn_80031484(temp_r3 + 0x130);
        temp_f4 = M2C_FIELD(arg1, f32 *, 0);
        temp_r4 = (u8 *)&lbl_80223B40 + temp_r31;
        temp_f3 = M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xE0) = temp_f4;
        temp_f1 = (f32) (s8) M2C_FIELD(temp_r4, u8 *, 3);
        temp_f2 = M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0xE4) = temp_f3;
        M2C_FIELD(temp_r3, f32 *, 0xE8) = temp_f2;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) (temp_f1 / lbl_80386FBC);
        if ((u8) M2C_FIELD(temp_r4, u8 *, 6) != 0) {
            sp3C = temp_f4;
            sp44 = temp_f2;
            sp40 = lbl_80386FF8 + temp_f3;
            temp_f1_2 = M2C_BITWISE(f64, fn_80066520((u32) &sp3C, (u32) &sp48, 0U, 0x7FFU, temp_f1));
            sp40 = (f32) temp_f1_2;
            M2C_FIELD(temp_r3, f32 *, 0xE4) = (f32) temp_f1_2;
            if (sp78 != 0U) {
                M2C_FIELD(temp_r3, s8 *, 0x175) = 1;
            }
            fn_800D335C((u32) &sp34, (u32) &lbl_80386170, temp_r3, 0x29DU, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_80386FC8);
            sp2C = lbl_80386170;
            sp30 = lbl_80386174;
            fn_800D32DC(&sp2C, 1, lbl_80386170, ((s32)0));
            sp24 = lbl_80386170;
            sp28 = lbl_80386174;
            sp8 = M2C_FIELD(((u8 *)&lbl_80223B40 + temp_r31), s32 *, 7);
            fn_800D1834(&sp24, &sp8, -1);
            sp1C = lbl_80386170;
            sp20 = lbl_80386174;
            fn_800D2EF8(&sp1C, temp_r3 + 0xF0);
            fn_800D335C((u32) &sp14, (u32) &lbl_80386170, temp_r3, 0x43U, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_80386FC8);
            spC = lbl_80386170;
            sp10 = lbl_80386174;
            fn_800D2EF8(&spC, temp_r3 + 0xF0);
        }
        fn_80021B58(temp_r3, temp_r3 + 0x40, (u32) (arg2 & 0xFF), 0U, temp_r3 + 0x210, temp_r3 + 0x1D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0xE0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0xE4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0xE8);
    }
    return temp_r3;
}

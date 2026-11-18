#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_803851C4;
extern f32 lbl_803851D0;
extern f32 lbl_803851D4;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FE4;
extern const f32 lbl_80386FF8;
extern f32 lbl_8038700C;
extern const f32 lbl_80387010;

extern void *memcpy(...);
    extern M2C_UNK fn_8002248C;
    extern M2C_UNK fn_800226DC;
u32 fn_8002201C(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    s32 sp20;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 temp_r4;
    M2C_UNK sp18;
    s32 sp14;
    s32 temp_r0;
    s32 spC;
    u32 b0;
    s32 *sp8;
    s32 *temp_r3_2;
    s32 *sp10;
    s32 sp54;
    s32 temp_r5;
    s32 temp_r5_2;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r3_3;
    u8 temp_r5_3;
    void *temp_r30;
    s32 phi_r0;
    u8 phi_r0_2;
    s32 phi_r3;
    u32 phi_r29;
    f32 phi_f1;
    u32 phi_r3_2;

    u32 saved_reg_r29;
    phi_r29 = saved_reg_r29;
    phi_r3_2 = arg0;
    if (arg0 != 0) {
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
        temp_r3 = temp_ret;
        phi_r3_2 = temp_r3;
        if (temp_r3 != 0) {
            fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
            M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int, float, float, float, float, float, float)) (fn_800226DC);
            M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x24) = (unsigned int (*)(unsigned int, float, float, float)) (fn_8002248C);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_80386FD0;
            M2C_FIELD(temp_r3, s32 **, 0x150) = NULL;
            temp_r3_2 = M2C_FIELD(temp_r3, s32 **, 0x150);
            if (temp_r3_2 != NULL) {
                phi_r0 = *temp_r3_2;
            } else {
                phi_r0 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x154) = phi_r0;
            M2C_FIELD(temp_r3, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 4);
            temp_r30 = (u8 *)&lbl_80223B40 + (M2C_FIELD(arg1, u16 *, 0x168) * 0xE);
            M2C_FIELD(temp_r3, void **, 0x160) = temp_r30;
            M2C_FIELD(temp_r3, f64 *, 0x40) = (f64) M2C_FIELD(arg1, f64 *, 0x40);
            M2C_FIELD(temp_r3, f64 *, 0x48) = (f64) M2C_FIELD(arg1, f64 *, 0x48);
            M2C_FIELD(temp_r3, f64 *, 0x50) = (f64) M2C_FIELD(arg1, f64 *, 0x50);
            M2C_FIELD(temp_r3, f64 *, 0x58) = (f64) M2C_FIELD(arg1, f64 *, 0x58);
            M2C_FIELD(temp_r3, f64 *, 0x60) = (f64) M2C_FIELD(arg1, f64 *, 0x60);
            M2C_FIELD(temp_r3, f64 *, 0x68) = (f64) M2C_FIELD(arg1, f64 *, 0x68);
            M2C_FIELD(temp_r3, f64 *, 0x70) = (f64) M2C_FIELD(arg1, f64 *, 0x70);
            M2C_FIELD(temp_r3, f64 *, 0x78) = (f64) M2C_FIELD(arg1, f64 *, 0x78);
            M2C_STRUCT_COPY(temp_r3, arg1, 0xC);
            M2C_STRUCT_COPY(temp_r3, arg1, 0xC);
            M2C_STRUCT_COPY(temp_r3, arg1, 0xC);
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(arg1, s32 *, 0xA8);
            M2C_FIELD(temp_r3, u8 *, 0xAC) = (u8) M2C_FIELD(arg1, u8 *, 0xAC);
            M2C_FIELD(temp_r3, s32 *, 0xB0) = (s32) M2C_FIELD(arg1, s32 *, 0xB0);
            M2C_FIELD(temp_r3, s8 *, 0x164) = (s8) M2C_FIELD(arg1, s16 *, 0x16E);
            M2C_FIELD(temp_r3, f64 *, 0x110) = (f64) M2C_FIELD(arg1, f64 *, 0x1D0);
            M2C_FIELD(temp_r3, f64 *, 0x118) = (f64) M2C_FIELD(arg1, f64 *, 0x1D8);
            M2C_FIELD(temp_r3, f64 *, 0x120) = (f64) M2C_FIELD(arg1, f64 *, 0x1E0);
            M2C_FIELD(temp_r3, f64 *, 0x128) = (f64) M2C_FIELD(arg1, f64 *, 0x1E8);
            M2C_FIELD(temp_r3, f64 *, 0x130) = (f64) M2C_FIELD(arg1, f64 *, 0x1F0);
            M2C_FIELD(temp_r3, f64 *, 0x138) = (f64) M2C_FIELD(arg1, f64 *, 0x1F8);
            M2C_FIELD(temp_r3, f64 *, 0x140) = (f64) M2C_FIELD(arg1, f64 *, 0x200);
            M2C_FIELD(temp_r3, f64 *, 0x148) = (f64) M2C_FIELD(arg1, f64 *, 0x208);
            temp_r5 = M2C_FIELD(arg1, s32 *, 0x210);
            sp50 = temp_r5;
            sp54 = M2C_FIELD(arg1, s32 *, 0x214);
            fn_800D32DC(&sp50, 0, temp_r5, ((s32)0));
            temp_r5_2 = M2C_FIELD(arg1, s32 *, 0x210);
            sp48 = temp_r5_2;
            sp4C = M2C_FIELD(arg1, s32 *, 0x214);
            fn_800D32DC(&sp48, 1, temp_r5_2, ((s32)0));
            sp40 = M2C_FIELD(arg1, s32 *, 0x210);
            sp44 = M2C_FIELD(arg1, s32 *, 0x214);
            fn_800D2F78(&sp40, (s32) temp_r3);
            sp38 = M2C_FIELD(arg1, s32 *, 0x210);
            sp3C = M2C_FIELD(arg1, s32 *, 0x214);
            fn_800D2EF8(&sp38, temp_r3 + 0x110);
            temp_r4 = M2C_FIELD(arg1, s32 *, 0x210);
            sp30 = temp_r4;
            sp34 = M2C_FIELD(arg1, s32 *, 0x214);
            fn_800D22B4(&sp30, temp_r4, ((s32)0));
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) && ((u8) M2C_FIELD(((u8 *)&lbl_80223B40 + (M2C_FIELD(arg1, u16 *, 0x168) * 0xE)), u8 *, 6) == 0)) {
                sp28 = M2C_FIELD(arg1, s32 *, 0x210);
                sp2C = M2C_FIELD(arg1, s32 *, 0x214);
                fn_800D24DC(&sp28);
            } else {
                sp20 = M2C_FIELD(arg1, s32 *, 0x210);
                sp24 = M2C_FIELD(arg1, s32 *, 0x214);
                fn_800D24DC(&sp20);
            }
            temp_r5_3 = M2C_FIELD(temp_r30, u8 *, 0);
            if ((temp_r5_3 == 0xC) || (temp_r5_3 == 0x1B) || (temp_r5_3 == 0x11)) {
                fn_80021B58(temp_r3, temp_r3 + 0x40, (u32) temp_r5_3, 1U, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            if ((u8) M2C_FIELD(temp_r30, u8 *, 1) == 1) {
                phi_r3 = 0;
                phi_r3_2 = 0U;
            } else {
                temp_r3_3 = M2C_FIELD(temp_r30, u8 *, 0);
                phi_r0_2 = 0U;
                if ((temp_r3_3 == 0x14) || (temp_r3_3 == 0x15) || (temp_r3_3 == 0x16)) {
                    phi_r0_2 = 1U;
                }
                phi_r3 = 1;
                phi_r3_2 = 1U;
                if (phi_r0_2 != 0) {
                    phi_r3 = 2;
                    phi_r3_2 = 2U;
                }
            }
            M2C_FIELD(temp_r3, s32 *, 0x158) = phi_r3;
            if ((lbl_803851D4 == lbl_80386FD0) && ((s32) M2C_FIELD(temp_r3, s32 *, 0x158) == 2)) {
                M2C_FIELD(temp_r3, s32 *, 0x158) = 1;
            }
            temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x158);
            if (temp_r0 != 1) {
                if (temp_r0 < 1) {
                    if (temp_r0 < 0) {

                    } else {
                        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_80386FE4;
                        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_80386FC8;
                        phi_r29 = 1U;
                    }
                } else if (temp_r0 < 3) {
                    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803851D0;
                    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_80386FF8;
                    phi_r29 = 0U;
                }
            } else {
                M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803851C4;
                M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_80386FF8;
                phi_r29 = 0U;
            }
            if (phi_r29 != 0U) {
                if ((s32) M2C_FIELD(temp_r3, s32 *, 0x158) == 0) {
                    phi_f1 = lbl_80386FC8;
                } else {
                    phi_f1 = lbl_8038700C;
                }
                fn_800D335C((u32) &sp18, temp_r3 + 0x150, temp_r3, 0x18FU, 0U, 0U, 0U, 1U, phi_f1);
                sp10 = M2C_FIELD(temp_r3, s32 **, 0x150);
                sp14 = M2C_FIELD(temp_r3, s32 *, 0x154);
                fn_800D2D78(&sp10, temp_r3 + 0x80);
                sp8 = M2C_FIELD(temp_r3, s32 **, 0x150);
                spC = M2C_FIELD(temp_r3, s32 *, 0x154);
                /* add `extern f32 fn_800D255C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                phi_r3_2 = fn_800D255C(lbl_80386FD0, lbl_80387010, lbl_80386FD0, ((s32)0));
            }
        }
    }
    return phi_r3_2;
}

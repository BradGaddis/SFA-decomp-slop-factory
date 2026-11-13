#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_18_28C0();                         /* extern */
extern M2C_UNK fn_18_2D0C();                         /* extern */
extern M2C_UNK fn_18_385C();                         /* extern */
extern M2C_UNK fn_18_3E58();                         /* extern */
extern M2C_UNK fn_18_4F44();                         /* extern */
extern M2C_UNK fn_18_AD8();               /* extern */
extern M2C_UNK fn_800463C0(); /* extern */
extern M2C_UNK fn_80047C64();                              /* extern */
extern void fn_18_1D88();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void fn_18_5E68();
extern void fn_18_6044();
extern void fn_18_AB8();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern M2C_UNK lbl_18_data_4D4;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern const f32 lbl_18_rodata_78;
__declspec(section ".data") extern const f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_80;
__declspec(section ".data") extern const f32 lbl_18_rodata_84;
__declspec(section ".data") extern const f32 lbl_18_rodata_88;
__declspec(section ".data") extern const f32 lbl_18_rodata_8C;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_3E8(void *arg0) {
    s32 *temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_ret;
    s32 phi_r0;

    temp_r3 = fn_8001DB04((u32) M2C_FIELD(arg0, u8 *, 0xD4));
    if (temp_r3 != 0) {
        M2C_FIELD(arg0, u32 *, 0xC0) = temp_r3;
        M2C_FIELD(arg0, u8 ***, 0xC4) = (unsigned char **) ((s32) M2C_FIELD(temp_r3, M2C_UNK *, 0));
        fn_80047C64();
        M2C_FIELD(arg0, s8 *, 0xE4) = 0;
        M2C_FIELD(arg0, s8 *, 0xE5) = 0;
        M2C_FIELD(arg0, s8 *, 0xE6) = 0;
        M2C_FIELD(arg0, s8 *, 0xE7) = 0;
        M2C_FIELD(arg0, s8 *, 0xE8) = 0;
        M2C_FIELD(arg0, s8 *, 0xE9) = 0;
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_18_rodata_78;
        M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_18_rodata_7C;
        M2C_FIELD(arg0, f32 *, 0xFC) = (f32) lbl_18_rodata_7C;
        M2C_FIELD(arg0, f32 *, 0x100) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, s8 *, 0x108) = 0;
        M2C_FIELD(arg0, s8 *, 0x109) = 0;
        M2C_FIELD(arg0, s32 *, 0x10C) = 0;
        M2C_FIELD(arg0, s32 *, 0x110) = 0;
        M2C_FIELD(arg0, s32 *, 0x114) = 0;
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, s8 *, 0x120) = 0;
        M2C_FIELD(arg0, s8 *, 0x12C) = 0;
        M2C_FIELD(arg0, s8 *, 0x12D) = 0;
        M2C_FIELD(arg0, s8 *, 0x12E) = 0;
        M2C_FIELD(arg0, s8 *, 0x12F) = 0;
        M2C_FIELD(arg0, s8 *, 0x130) = 0;
        M2C_FIELD(arg0, s8 *, 0x131) = 0;
        M2C_FIELD(arg0, s8 *, 0x132) = 0;
        M2C_FIELD(arg0, s8 *, 0x133) = 0;
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, s32 *, 0x140) = 0;
        M2C_FIELD(arg0, s32 *, 0x144) = 0;
        M2C_FIELD(arg0, s32 *, 0x148) = 0;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0;
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x100);
        temp_r3_2 = temp_ret;
        if (temp_r3_2 != 0) {
            fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
            M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x14) >= 0) {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x14);
            } else {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x1C);
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x20);
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x24);
            M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x18) >= 0) {
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x18) == 0x20D) {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x18), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
                } else {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x18), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
                    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
                }
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
            } else {
                M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
            }
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
            M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 0x11;
        }
        fn_18_4F44(arg0);
        fn_18_3E58(arg0);
        fn_18_385C(arg0);
        fn_18_2D0C(arg0);
        fn_18_28C0(arg0);
        temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x64);
        if (temp_r3_3 != 0) {
            M2C_FIELD(temp_r3_3, s32 *, 0x38) = (s32) M2C_FIELD(temp_r3_3, s32 *, 0x10);
            M2C_FIELD(temp_r3_3, s32 *, 0x3C) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x40) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x44) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x48) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x4C) = 0;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_18_5E68);
        }
        temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x15C);
        if (temp_r3_4 != 0) {
            M2C_FIELD(temp_r3_4, s32 *, 0x38) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x10);
            M2C_FIELD(temp_r3_4, f32 *, 0x144) = (f32) lbl_18_rodata_74;
            M2C_FIELD(temp_r3_4, s32 *, 0x148) = 0;
            M2C_FIELD(temp_r3_4, s8 *, 0x14C) = 0;
            M2C_FIELD(temp_r3_4, s8 *, 0x14D) = 0;
            M2C_FIELD(temp_r3_4, s32 **, 0x150) = NULL;
            temp_r4 = M2C_FIELD(temp_r3_4, s32 **, 0x150);
            if (temp_r4 != NULL) {
                phi_r0 = *temp_r4;
            } else {
                phi_r0 = -1;
            }
            M2C_FIELD(temp_r3_4, s32 *, 0x154) = phi_r0;
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_18_1D88);
            M2C_FIELD(temp_r3_4, s16 *, 0x158) = -1;
        }
        temp_r3_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xB0);
        if (temp_r3_5 != 0) {
            M2C_FIELD(temp_r3_5, u32 *, 0x38) = fn_800554C8(temp_r3_5, 0U, 0U, 2U);
            if ((u32) M2C_FIELD(temp_r3_5, u32 *, 0x38) != 0) {
                fn_80020BC4(temp_r3_5 + 0x40);
                M2C_FIELD(temp_r3_5, f32 *, 0x54) = (f32) lbl_18_rodata_80;
                M2C_FIELD(temp_r3_5, f32 *, 0x58) = (f32) lbl_18_rodata_84;
                M2C_FIELD(temp_r3_5, s32 *, 0x6C) = 0x3000;
                M2C_FIELD(temp_r3_5, s32 *, 0x70) = 0x400;
                M2C_FIELD(temp_r3_5, s32 *, 0x74) = 0x10;
                M2C_FIELD(temp_r3_5, s32 *, 0x78) = 0x2000;
                M2C_FIELD(temp_r3_5, s32 *, 0x7C) = -0x2000;
                M2C_FIELD(temp_r3_5, f32 *, 0x50) = (f32) lbl_18_rodata_88;
                M2C_FIELD(M2C_FIELD(temp_r3_5, u32 *, 0x38), f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0);
                M2C_FIELD(M2C_FIELD(temp_r3_5, u32 *, 0x38), f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 4);
                M2C_FIELD(M2C_FIELD(temp_r3_5, u32 *, 0x38), f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 8);
                M2C_FIELD(M2C_FIELD(temp_r3_5, u32 *, 0x38), s32 *, 0x94) = 0x8000;
                temp_r4_2 = M2C_FIELD(temp_r3_5, u32 *, 0x38);
                M2C_FIELD(temp_r4_2, f32 *, 0x19C) = (f32) lbl_18_rodata_8C;
                M2C_FIELD(M2C_FIELD(temp_r3_5, u32 *, 0x38), s16 *, 0x268) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x48);
                fn_800463C0(M2C_FIELD(temp_r3_5, u32 *, 0x38), temp_r4_2, 0x10000, &lbl_18_data_4D4, &lbl_18_rodata_88, -0x2000, 0x2000, 0x10, M2C_FIELD(&lbl_18_data_4D4, f32 *, 8));
                M2C_FIELD(temp_r3_5, s8 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0x20) = (int *) (&fn_18_6044);
            } else {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r3_5);
            }
        }
        temp_r3_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xB0);
        if (temp_r3_6 != 0) {
            M2C_FIELD(temp_r3_6, u32 *, 0x38) = fn_800554C8(temp_r3_6, 0U, 0U, 1U);
            if ((u32) M2C_FIELD(temp_r3_6, u32 *, 0x38) != 0) {
                fn_80020BC4(temp_r3_6 + 0x40);
                M2C_FIELD(temp_r3_6, f32 *, 0x54) = (f32) lbl_18_rodata_80;
                M2C_FIELD(temp_r3_6, f32 *, 0x58) = (f32) lbl_18_rodata_84;
                M2C_FIELD(temp_r3_6, s32 *, 0x6C) = 0x3000;
                M2C_FIELD(temp_r3_6, s32 *, 0x70) = 0x400;
                M2C_FIELD(temp_r3_6, s32 *, 0x74) = 0x10;
                M2C_FIELD(temp_r3_6, s32 *, 0x78) = 0x2000;
                M2C_FIELD(temp_r3_6, s32 *, 0x7C) = -0x2000;
                M2C_FIELD(temp_r3_6, f32 *, 0x50) = (f32) lbl_18_rodata_88;
                M2C_FIELD(M2C_FIELD(temp_r3_6, u32 *, 0x38), f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0xC);
                M2C_FIELD(M2C_FIELD(temp_r3_6, u32 *, 0x38), f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x10);
                M2C_FIELD(M2C_FIELD(temp_r3_6, u32 *, 0x38), f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x14);
                M2C_FIELD(M2C_FIELD(temp_r3_6, u32 *, 0x38), s32 *, 0x94) = 0x8000;
                temp_r4_3 = M2C_FIELD(temp_r3_6, u32 *, 0x38);
                M2C_FIELD(temp_r4_3, f32 *, 0x19C) = (f32) lbl_18_rodata_8C;
                M2C_FIELD(M2C_FIELD(temp_r3_6, u32 *, 0x38), s16 *, 0x268) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x38);
                fn_800463C0(M2C_FIELD(temp_r3_6, u32 *, 0x38), temp_r4_3, 0x10000, &lbl_18_data_4D4, &lbl_18_rodata_88, -0x2000, 0x2000, 0x10, M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x14));
                M2C_FIELD(temp_r3_6, s8 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (int *) (&fn_18_6044);
            } else {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r3_6);
            }
        }
        temp_r3_7 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xB0);
        if (temp_r3_7 != 0) {
            M2C_FIELD(temp_r3_7, u32 *, 0x38) = fn_800554C8(temp_r3_7, 0U, 0U, 3U);
            if ((u32) M2C_FIELD(temp_r3_7, u32 *, 0x38) != 0) {
                fn_80020BC4(temp_r3_7 + 0x40);
                M2C_FIELD(temp_r3_7, f32 *, 0x54) = (f32) lbl_18_rodata_80;
                M2C_FIELD(temp_r3_7, f32 *, 0x58) = (f32) lbl_18_rodata_84;
                M2C_FIELD(temp_r3_7, s32 *, 0x6C) = 0x3000;
                M2C_FIELD(temp_r3_7, s32 *, 0x70) = 0x400;
                M2C_FIELD(temp_r3_7, s32 *, 0x74) = 0x10;
                M2C_FIELD(temp_r3_7, s32 *, 0x78) = 0x2000;
                M2C_FIELD(temp_r3_7, s32 *, 0x7C) = -0x2000;
                M2C_FIELD(temp_r3_7, f32 *, 0x50) = (f32) lbl_18_rodata_88;
                M2C_FIELD(M2C_FIELD(temp_r3_7, u32 *, 0x38), f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x18);
                M2C_FIELD(M2C_FIELD(temp_r3_7, u32 *, 0x38), f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x1C);
                M2C_FIELD(M2C_FIELD(temp_r3_7, u32 *, 0x38), f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x20);
                M2C_FIELD(M2C_FIELD(temp_r3_7, u32 *, 0x38), s32 *, 0x94) = 0x8000;
                temp_r4_4 = M2C_FIELD(temp_r3_7, u32 *, 0x38);
                M2C_FIELD(temp_r4_4, f32 *, 0x19C) = (f32) lbl_18_rodata_8C;
                M2C_FIELD(M2C_FIELD(temp_r3_7, u32 *, 0x38), s16 *, 0x268) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x58);
                fn_800463C0(M2C_FIELD(temp_r3_7, u32 *, 0x38), temp_r4_4, 0x10000, &lbl_18_data_4D4, &lbl_18_rodata_88, -0x2000, 0x2000, 0x10, M2C_FIELD(&lbl_18_data_4D4, f32 *, 0x20));
                M2C_FIELD(temp_r3_7, s8 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0x20) = (int *) (&fn_18_6044);
            } else {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r3_7);
            }
        }
        M2C_FIELD(arg0, M2C_UNK (**)(void *, M2C_UNK *), 0x20) = fn_18_AD8;
        M2C_FIELD(arg0, M2C_UNK **, 0x24) = (int *) (&fn_18_AB8);
        fn_18_AD8(arg0, &fn_18_AB8);
    }
}

#include "types.h"

void fn_17_8C10(void *);                            /* extern */
void fn_17_93C4(void *);                            /* extern */
M2C_UNK fn_17_94C0(u32, s32);                       /* extern */
extern void fn_17_8BC0();
extern void fn_17_91D8();
extern void fn_17_935C();
extern void fn_17_942C();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
__declspec(section ".data") extern M2C_UNK lbl_17_data_E8;
__declspec(section ".data") extern const f32 lbl_17_rodata_13C;
__declspec(section ".data") extern f32 lbl_17_rodata_1D0;
__declspec(section ".data") extern const f32 lbl_17_rodata_1D4;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_17_85E8(s32 arg0, s32 arg1) {
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x3F0);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
        if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xDC) >= 0) {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xDC);
        } else {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xE4);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xE8);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xEC);
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xE0) >= 0) {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xE0), temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
        }
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 7;
    }
    if (temp_r3 != 0) {
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x278);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x10), void **, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0xC8);
            M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x10C) = arg1;
            M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
            M2C_FIELD(temp_r3, u32 *, 0x110) = temp_r3_2;
            M2C_FIELD(temp_r3, s32 *, 0x37C) = arg0;
            M2C_FIELD(temp_r3, s8 *, 0x380) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x382) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x383) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x384) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(temp_r3, s32 **, 0x3E0) = NULL;
            temp_r3_3 = M2C_FIELD(temp_r3, s32 **, 0x3E0);
            if (temp_r3_3 != NULL) {
                var_r0 = *temp_r3_3;
            } else {
                var_r0 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x3E4) = var_r0;
            M2C_FIELD(temp_r3, s32 **, 0x3E8) = NULL;
            temp_r3_4 = M2C_FIELD(temp_r3, s32 **, 0x3E8);
            if (temp_r3_4 != NULL) {
                var_r0_2 = *temp_r3_4;
            } else {
                var_r0_2 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x3EC) = var_r0_2;
            M2C_FIELD((M2C_FIELD(temp_r3, u8 **, 0x100) + (arg1 * 4)), u32 *, 0x1BC) = temp_r3;
            fn_800950A4(temp_r3 + 0x114, M2C_FIELD(temp_r3, u32 *, 0x110) + 0x38, (u32) (&lbl_80230734 + 0xD4));
            M2C_FIELD(temp_r3, s32 *, 0x378) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, s32 *, 0x37C), s32 *, 0x2B8);
            fn_80094D18(temp_r3 + 0x114, M2C_FIELD(temp_r3, s32 *, 0x378), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_91D8);
            M2C_FIELD(temp_r3, void (**)(void *), 0x24) = fn_17_8C10;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_8BC0);
            fn_17_94C0(temp_r3, arg1);
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
            temp_r3_5 = temp_ret_2;
            if (temp_r3_5 != 0) {
                fn_8002010C(temp_r3_5, 4U, M2C_BITWISE(f32, temp_ret_2), ((s32)0));
                M2C_FIELD(temp_r3_5, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
                M2C_FIELD(temp_r3_5, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
                if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x28) >= 0) {
                    M2C_FIELD(temp_r3_5, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x28);
                } else {
                    M2C_FIELD(temp_r3_5, s32 *, 0xA8) = 0;
                    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = NULL;
                    M2C_FIELD(temp_r3_5, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 6) & 0xFFFE);
                }
                M2C_FIELD(temp_r3_5, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x30);
                M2C_FIELD(temp_r3_5, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x34);
                M2C_FIELD(temp_r3_5, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x38);
                M2C_FIELD(temp_r3_5, s32 *, 0x98) = 0;
                M2C_FIELD(temp_r3_5, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_5, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_5, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 0xB0) | 0x80);
                if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x2C) >= 0) {
                    M2C_FIELD(temp_r3_5, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x2C), temp_r3_5, 0U, temp_r3_5 + 0x40, 0x1801U);
                    M2C_FIELD(temp_r3_5, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 0xC8) | 0x2000);
                    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
                }
                M2C_FIELD(temp_r3_5, s8 *, 0xCC) = 7;
            }
            if (temp_r3_5 != 0) {
                M2C_FIELD(temp_r3_5, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10);
                M2C_FIELD(temp_r3_5, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_5, void **, 0x100), s32 *, 0xC8);
                M2C_FIELD(temp_r3_5, s32 *, 0x108) = 0;
                M2C_FIELD(temp_r3_5, s32 *, 0x10C) = arg1;
                M2C_FIELD(temp_r3_5, f32 *, 0x80) = (f32) lbl_17_rodata_13C;
                M2C_FIELD(temp_r3_5, f32 *, 0x84) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(temp_r3_5, f32 *, 0x88) = (f32) lbl_17_rodata_1D0;
                M2C_FIELD(temp_r3_5, s32 *, 0x90) = 0x8000;
                M2C_FIELD(temp_r3_5, s32 *, 0x94) = 0x4000;
                M2C_FIELD(temp_r3_5, s32 *, 0x98) = 0x4000;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0x20) = (int *) (&fn_17_942C);
                M2C_FIELD(temp_r3_5, void (**)(void *), 0x24) = fn_17_93C4;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = (int *) (&fn_17_935C);
            }
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
            temp_r3_6 = temp_ret_3;
            if (temp_r3_6 != 0) {
                fn_8002010C(temp_r3_6, 4U, M2C_BITWISE(f32, temp_ret_3), ((s32)0));
                M2C_FIELD(temp_r3_6, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
                M2C_FIELD(temp_r3_6, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
                if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x28) >= 0) {
                    M2C_FIELD(temp_r3_6, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x28);
                } else {
                    M2C_FIELD(temp_r3_6, s32 *, 0xA8) = 0;
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x2C) = NULL;
                    M2C_FIELD(temp_r3_6, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_6, u16 *, 6) & 0xFFFE);
                }
                M2C_FIELD(temp_r3_6, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x30);
                M2C_FIELD(temp_r3_6, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x34);
                M2C_FIELD(temp_r3_6, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x38);
                M2C_FIELD(temp_r3_6, s32 *, 0x98) = 0;
                M2C_FIELD(temp_r3_6, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_6, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_6, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_6, u8 *, 0xB0) | 0x80);
                if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x2C) >= 0) {
                    M2C_FIELD(temp_r3_6, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x2C), temp_r3_6, 0U, temp_r3_6 + 0x40, 0x1801U);
                    M2C_FIELD(temp_r3_6, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_6, u16 *, 0xC8) | 0x2000);
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
                }
                M2C_FIELD(temp_r3_6, s8 *, 0xCC) = 7;
            }
            if (temp_r3_6 != 0) {
                M2C_FIELD(temp_r3_6, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10);
                M2C_FIELD(temp_r3_6, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_6, void **, 0x100), s32 *, 0xC8);
                M2C_FIELD(temp_r3_6, s32 *, 0x108) = 0;
                M2C_FIELD(temp_r3_6, s32 *, 0x10C) = arg1;
                M2C_FIELD(temp_r3_6, f32 *, 0x80) = (f32) lbl_17_rodata_13C;
                M2C_FIELD(temp_r3_6, f32 *, 0x84) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(temp_r3_6, f32 *, 0x88) = (f32) lbl_17_rodata_1D4;
                M2C_FIELD(temp_r3_6, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_6, s32 *, 0x94) = 0x4000;
                M2C_FIELD(temp_r3_6, s32 *, 0x98) = 0x4000;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (int *) (&fn_17_942C);
                M2C_FIELD(temp_r3_6, void (**)(void *), 0x24) = fn_17_93C4;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x2C) = (int *) (&fn_17_935C);
            }
        } else {
            fn_8003CE84((u32) &lbl_802B2900, temp_r3);
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
    }
}

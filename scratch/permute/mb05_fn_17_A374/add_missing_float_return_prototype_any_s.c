#include "types.h"

extern void fn_17_A824(...);
extern void fn_17_A91C();
extern void fn_17_A960();
extern void fn_17_AA04();
extern void fn_17_ADA8();
extern void fn_17_ADFC();
extern void fn_17_B2F8();
extern void fn_17_B31C();
extern void fn_17_B360();
extern void fn_17_B548();
extern void *lbl_17_bss_268;
__declspec(section ".data") extern M2C_UNK lbl_17_data_0;
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_204;
__declspec(section ".data") extern f32 lbl_17_rodata_208;
__declspec(section ".data") extern f32 lbl_17_rodata_20C;
__declspec(section ".data") extern f32 lbl_17_rodata_210;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
extern M2C_UNK lbl_802B2900;

void fn_17_A374(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 temp_r0_3;
    s32 temp_r3_5;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 temp_ret_2;
    void *temp_r4;
    void *temp_r6;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x170);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        if (arg2 == 0) {
            fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(lbl_17_bss_268, s16 *, 8));
            M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(lbl_17_bss_268, s16 *, 0xA);
        } else {
            fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(lbl_17_bss_268, s16 *, 0x10));
            M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(lbl_17_bss_268, s16 *, 0x12);
        }
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_A824);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_AA04);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_17_A960);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_A91C);
        temp_r0 = *((u8 *)&lbl_17_data_0 + 0x278 + (arg2 * 7));
        if (temp_r0 < 0x13) {
            temp_r4 = (u8 *)&lbl_17_data_0 + 0xE8 + (temp_r0 * 0x14);
            temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0);
            if (!(temp_r0_2 < 0)) {
                M2C_FIELD(temp_r3, s32 *, 0xA8) = temp_r0_2;
            } else {
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
            M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
            temp_r3_2 = M2C_FIELD(temp_r4, s32 *, 4);
            if (!(temp_r3_2 < 0)) {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_2, temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
                M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
            }
            M2C_FIELD(temp_r3, s8 *, 0xCC) = 7;
        }
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x1E;
        M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10), void **, 0x10);
        M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0xC8);
        M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = arg1;
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
        temp_r3_3 = temp_ret_2;
        if (temp_r3_3 != 0) {
            fn_8002010C(temp_r3_3, 1U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
            M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
            if (arg2 == 0) {
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) lbl_17_rodata_204;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) lbl_17_rodata_208;
                M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0x8000;
                M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
            } else {
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) lbl_17_rodata_20C;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) lbl_17_rodata_210;
                M2C_FIELD(temp_r3_3, s32 *, 0x90) = -0x4000;
                M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0x8000;
                M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
            }
            M2C_FIELD(temp_r3_3, f32 *, 0xA4) = (f32) lbl_17_rodata_10C;
            M2C_FIELD(temp_r3_3, f32 *, 0xA0) = (f32) lbl_17_rodata_10C;
            M2C_FIELD(temp_r3_3, f32 *, 0x9C) = (f32) lbl_17_rodata_10C;
            M2C_FIELD(temp_r3_3, s8 *, 0xAC) = 0;
            M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
            M2C_FIELD(temp_r3_3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10);
            M2C_FIELD(temp_r3_3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x100), s32 *, 0xC8);
            M2C_FIELD(temp_r3_3, s32 *, 0x108) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x10C) = arg1;
            M2C_FIELD(temp_r3_3, s32 *, 0x110) = arg2;
            M2C_FIELD(temp_r3_3, f32 *, 0x114) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_17_ADFC);
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x24) = (int *) (&fn_17_ADA8);
        }
        if (arg2 == 1) {
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
            temp_r3_4 = temp_ret_3;
            if (temp_r3_4 != 0) {
                fn_8002010C(temp_r3_4, 4U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
                M2C_FIELD(temp_r3_4, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC4) = (int *) (&fn_17_B2F8);
                temp_r6 = (u8 *)&lbl_17_data_0 + 0xE8;
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_17_B360);
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = (int *) (&fn_17_B31C);
                temp_r0_3 = M2C_FIELD(temp_r6, s32 *, 0x168);
                if (!(temp_r0_3 < 0)) {
                    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = temp_r0_3;
                } else {
                    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = 0;
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = NULL;
                    M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) & 0xFFFE);
                }
                M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(temp_r6, f32 *, 0x170);
                M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(temp_r6, f32 *, 0x174);
                M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(temp_r6, f32 *, 0x178);
                M2C_FIELD(temp_r3_4, s32 *, 0x98) = 0;
                M2C_FIELD(temp_r3_4, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_4, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_4, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 0xB0) | 0x80);
                temp_r3_5 = M2C_FIELD(temp_r6, s32 *, 0x16C);
                if (temp_r3_5 >= 0) {
                    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_5, temp_r3_4, 0U, temp_r3_4 + 0x40, 0x1801U);
                    M2C_FIELD(temp_r3_4, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 0xC8) | 0x2000);
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
                }
                M2C_FIELD(temp_r3_4, s8 *, 0xCC) = 7;
                M2C_FIELD(temp_r3_4, s8 *, 0xCC) = 0x1E;
                M2C_FIELD(temp_r3_4, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3_4, void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10);
                M2C_FIELD(temp_r3_4, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_4, void **, 0x100), s32 *, 0xC8);
                M2C_FIELD(temp_r3_4, s32 *, 0x108) = 0;
                M2C_FIELD(temp_r3_4, s32 *, 0x10C) = arg1;
            }
        }
        M2C_FIELD(temp_r3, s32 *, 0x110) = arg2;
        M2C_FIELD(temp_r3, s32 *, 0x114) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x118) = 0;
        M2C_FIELD((M2C_FIELD(temp_r3, u8 **, 0x100) + arg1), s8 *, 0x184) = (s8) arg2;
        M2C_FIELD((M2C_FIELD(temp_r3, u8 **, 0x100) + arg1), s8 *, 0x190) = 0;
    }
}

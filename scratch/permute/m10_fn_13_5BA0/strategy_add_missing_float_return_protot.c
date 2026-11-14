#include "types.h"

extern void fn_13_5258(...);
extern void fn_13_5400(...);
extern void fn_13_57FC();
extern void fn_13_6464();
extern void fn_13_79E0();
extern void fn_13_7EA0();
extern void fn_13_85E4();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_1DA4;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_4F8;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A8;
__declspec(section ".data") extern f32 lbl_13_rodata_6AC;
__declspec(section ".data") extern f32 lbl_13_rodata_6B0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern const f32 lbl_13_rodata_6C8;
__declspec(section ".data") extern const f32 lbl_13_rodata_6E0;
__declspec(section ".data") extern f32 lbl_13_rodata_70C;
__declspec(section ".data") extern const f32 lbl_13_rodata_710;
__declspec(section ".data") extern const f32 lbl_13_rodata_714;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;

void fn_13_5BA0(u8 *arg0, s32 arg4, s32 arg5) {
    u8 sp_frame[36] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    s16 temp_r0;
    s16 temp_r3;
    s16 temp_r4;
    s32 temp_r29;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r28_2;
    u16 temp_r4_2;
    u32 *var_r28;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u8 *temp_r28;

    temp_r6 = M2C_FIELD(arg0, s32 *, 0x218);
    temp_r28 = (unsigned char *) (temp_r6 + (M2C_FIELD(arg0, s16 *, 0x21E) * 0x18));
    M2C_FIELD(arg0, s32 *, 0x1F0) = (s32) M2C_FIELD(temp_r28, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) M2C_FIELD(temp_r28, s32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) M2C_FIELD(temp_r28, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x20C) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) ((lbl_13_rodata_6BC / M2C_FIELD(temp_r28, f32 *, 0xC)) / lbl_80385AF8);
    M2C_FIELD(arg0, s32 *, 0x1FC) = (s32) M2C_FIELD(arg0, s32 *, 0x160);
    M2C_FIELD(arg0, s32 *, 0x200) = (s32) M2C_FIELD(arg0, s32 *, 0x164);
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) M2C_FIELD(arg0, f32 *, 0x168);
    temp_r4 = M2C_FIELD(temp_r28, s16 *, 0x10);
    if (temp_r4 > 0) {
        fn_80094D18((s32) &lbl_13_bss_1DA4, (s32) temp_r4, (s32) &lbl_13_rodata_6A0, temp_r6, arg4, arg5);
    }
    temp_r3 = M2C_FIELD(temp_r28, s16 *, 0x14);
    if (temp_r3 > 0) {
        temp_r4_2 = M2C_FIELD(arg0, u16 *, 0xE2);
        if ((s32) temp_r4_2 >= temp_r3) {
            M2C_FIELD(arg0, s16 *, 0x1EE) = (s16) (temp_r4_2 + 1);
        } else {
            M2C_FIELD(arg0, s16 *, 0x1EE) = temp_r3;
        }
    }
    temp_r0 = M2C_FIELD(temp_r28, s16 *, 0x12);
    if ((u32) temp_r0 <= 0xAU) {
        switch (temp_r0) {
        case 4:
            M2C_FIELD(arg0, s8 *, 0x224) = 0;
            var_r28 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
            if ((var_r28 != NULL) && ((u32) *var_r28 == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4))) {

            } else {
                var_r28 = NULL;
            }
            if (var_r28 != NULL) {
                fn_8015D214((s32) (arg0 + 0x40));
                fn_8015EAE8(&arg_sp10, &lbl_80223480);
                fn_8015E8DC(&arg_sp1C, &arg_sp10, (s32) &lbl_13_rodata_70C);
                fn_80020318(&arg_sp1C);
                fn_8015D25C(&arg_sp30);
                arg_sp1C += M2C_FIELD(arg0, f32 *, 0x80);
                arg_sp20 += M2C_FIELD(arg0, f32 *, 0x84);
                arg_sp24 += M2C_FIELD(arg0, f32 *, 0x88);
                fn_80026DFC((s32) arg0, (s32) &arg_sp1C, (s32) &arg_sp10, (s32) M2C_FIELD(arg0, s16 *, 0xF6), (s32) var_r28);
                fn_8015E8DC(&arg_sp1C, &lbl_80223480, (s32) &lbl_13_rodata_70C);
                fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &arg_sp1C, 1U, lbl_13_rodata_6BC);
            }
            break;
        case 1:
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            temp_r3_2 = temp_ret;
            if (temp_r3_2 != 0) {
                fn_8002010C(temp_r3_2, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_13_85E4);
                M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) lbl_13_rodata_710;
                M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) lbl_13_rodata_6A8;
                M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) lbl_13_rodata_6BC;
                M2C_FIELD(temp_r3_2, void **, 0xC0) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_2, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
            }
            break;
        case 2:
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            temp_r3_3 = temp_ret_2;
            if (temp_r3_3 != 0) {
                fn_8002010C(temp_r3_3, 1U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_13_5400);
                M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_3, f32 *, 0xCC) = (f32) lbl_13_rodata_6E0;
                M2C_FIELD(temp_r3_3, void **, 0xC0) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_3, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_3, f32 *, 0xE4) = (f32) lbl_13_rodata_6C8;
            }
            break;
        case 5:
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            temp_r3_4 = temp_ret_3;
            if (temp_r3_4 != 0) {
                fn_8002010C(temp_r3_4, 1U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_13_6464);
                M2C_FIELD(temp_r3_4, s32 *, 0x24) = 0;
                M2C_FIELD(temp_r3_4, void **, 0xC0) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_4, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_4, s8 *, 0xAC) = 2;
                M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_4, f32 *, 0x180) = (f32) lbl_13_rodata_714;
                M2C_FIELD(temp_r3_4, s8 *, 0x16E) = 0;
                M2C_FIELD(temp_r3_4, s8 *, 0x16F) = 1;
                M2C_FIELD(temp_r3_4, s8 *, 0x170) = 2;
                M2C_FIELD(temp_r3_4, s8 *, 0x171) = 3;
                M2C_FIELD(temp_r3_4, s8 *, 0x172) = 4;
                M2C_FIELD(temp_r3_4, s8 *, 0x173) = 5;
                M2C_FIELD(temp_r3_4, s8 *, 0x174) = 6;
                M2C_FIELD(temp_r3_4, s8 *, 0x175) = 7;
                M2C_FIELD(temp_r3_4, s8 *, 0x176) = 8;
                fn_8015D1C4();
                fn_8015D25C(temp_r3_4 + 0x40);
            }
            break;
        case 6:
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            temp_r3_5 = temp_ret_4;
            if (temp_r3_5 != 0) {
                fn_8002010C(temp_r3_5, 1U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0x20) = (int *) (&fn_13_7EA0);
                M2C_FIELD(temp_r3_5, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3_5, void **, 0xC0) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_5, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_5, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 0xB0) | 0x80);
                M2C_FIELD(temp_r3_5, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_5, f32 *, 0x180) = (f32) lbl_13_rodata_714;
                M2C_FIELD(temp_r3_5, s8 *, 0x16E) = 0;
                M2C_FIELD(temp_r3_5, s8 *, 0x168) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x16F) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x169) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x170) = 2;
                M2C_FIELD(temp_r3_5, s8 *, 0x16A) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x171) = 3;
                M2C_FIELD(temp_r3_5, s8 *, 0x16B) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x172) = 4;
                M2C_FIELD(temp_r3_5, s8 *, 0x16C) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x173) = 5;
                M2C_FIELD(temp_r3_5, s8 *, 0x16D) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x174) = 6;
                M2C_FIELD(temp_r3_5, s8 *, 0x16E) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x175) = 7;
                M2C_FIELD(temp_r3_5, s8 *, 0x16F) = 1;
                M2C_FIELD(temp_r3_5, s8 *, 0x176) = 8;
                M2C_FIELD(temp_r3_5, s8 *, 0x170) = 1;
                M2C_FIELD(temp_r3_5, s16 *, 0x1B6) = 1;
                fn_8015D1C4();
                fn_8015D25C(temp_r3_5 + 0x40);
            }
            break;
        case 9:
            temp_ret_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            temp_r3_6 = temp_ret_5;
            if (temp_r3_6 != 0) {
                fn_8002010C(temp_r3_6, 1U, (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (int *) (&fn_13_79E0);
                M2C_FIELD(temp_r3_6, void **, 0xC0) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_6, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_6, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_6, u8 *, 0xB0) | 0x80);
                var_r28_2 = 0;
                M2C_FIELD(temp_r3_6, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_6, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_6, f32 *, 0x180) = (f32) lbl_13_rodata_714;
                M2C_FIELD(temp_r3_6, s8 *, 0x16E) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x168) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x16F) = 1;
                M2C_FIELD(temp_r3_6, s8 *, 0x169) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x170) = 2;
                M2C_FIELD(temp_r3_6, s8 *, 0x16A) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x171) = 3;
                M2C_FIELD(temp_r3_6, s8 *, 0x16B) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x172) = 4;
                M2C_FIELD(temp_r3_6, s8 *, 0x16C) = 0;
                M2C_FIELD(temp_r3_6, s8 *, 0x173) = 5;
                M2C_FIELD(temp_r3_6, s8 *, 0x16D) = 0;
                do {
                    temp_r29 = fn_800203E4(5);
                    temp_r5 = fn_800203E4(5) + 0x16E;
                    temp_r4_3 = temp_r29 + 0x16E;
                    var_r28_2 += 1;
                    M2C_FIELD(temp_r3_6 + temp_r4_3, M2C_UNK *, 0) = M2C_FIELD(temp_r3_6 + temp_r5, M2C_UNK *, 0);
                    M2C_FIELD(temp_r3_6 + temp_r5, u8 ***, 0) = (unsigned char **) ((s8) M2C_FIELD(temp_r3_6 + temp_r4_3, M2C_UNK *, 0));
                } while (var_r28_2 < 0x14);
                M2C_FIELD(temp_r3_6, s16 *, 0x1B6) = 0;
                fn_8015D1C4();
                fn_8015D25C(temp_r3_6 + 0x40);
            }
            break;
        case 3:
            temp_r3_7 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            if (temp_r3_7 != 0) {
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0x20) = (int *) (&fn_13_57FC);
                M2C_FIELD(temp_r3_7, void **, 0x38) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_7, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0x4C) = &lbl_13_rodata_4F8;
                temp_ret_6 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x250), -1, 0x400);
                temp_r3_8 = temp_ret_6;
                if (temp_r3_8 != 0) {
                    fn_8002010C(temp_r3_8, 1U, (*( f32 *)(void *)&(temp_ret_6)), ((s32)0));
                    M2C_FIELD(temp_r3_8, M2C_UNK **, 0x20) = (int *) (&fn_13_5258);
                    M2C_FIELD(temp_r3_8, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_8, u16 *, 6) & 0xFFFE);
                    M2C_FIELD(temp_r3_8, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_8, u8 *, 0xB0) | 0x80);
                    M2C_FIELD(temp_r3_8, f32 *, 0x80) = (f32) lbl_13_rodata_6A8;
                    M2C_FIELD(temp_r3_8, f32 *, 0x88) = (f32) lbl_13_rodata_6AC;
                    M2C_FIELD(temp_r3_8, void **, 0xC8) = arg0;
                    if (arg0 != NULL) {
                        M2C_FIELD(temp_r3_8, s32 *, 0xCC) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    }
                    M2C_FIELD(temp_r3_8, f32 *, 0xD0) = (f32) lbl_13_rodata_6B0;
                }
            }
            break;
        case 7:
            temp_r3_9 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            if (temp_r3_9 != 0) {
                M2C_FIELD(temp_r3_9, M2C_UNK **, 0x20) = (int *) (&fn_13_57FC);
                M2C_FIELD(temp_r3_9, void **, 0x38) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_9, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_9, void **, 0x4C) = (void *) ((u8 *)&lbl_13_rodata_4F8 + 0x14);
                temp_ret_7 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x250), -1, 0x400);
                temp_r3_10 = temp_ret_7;
                if (temp_r3_10 != 0) {
                    fn_8002010C(temp_r3_10, 1U, (*( f32 *)(void *)&(temp_ret_7)), ((s32)0));
                    M2C_FIELD(temp_r3_10, M2C_UNK **, 0x20) = (int *) (&fn_13_5258);
                    M2C_FIELD(temp_r3_10, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_10, u16 *, 6) & 0xFFFE);
                    M2C_FIELD(temp_r3_10, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_10, u8 *, 0xB0) | 0x80);
                    M2C_FIELD(temp_r3_10, f32 *, 0x80) = (f32) lbl_13_rodata_6A8;
                    M2C_FIELD(temp_r3_10, f32 *, 0x88) = (f32) lbl_13_rodata_6AC;
                    M2C_FIELD(temp_r3_10, void **, 0xC8) = arg0;
                    if (arg0 != NULL) {
                        M2C_FIELD(temp_r3_10, s32 *, 0xCC) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    }
                    M2C_FIELD(temp_r3_10, f32 *, 0xD0) = (f32) lbl_13_rodata_6B0;
                }
            }
            break;
        case 8:
            temp_r3_11 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
            if (temp_r3_11 != 0) {
                M2C_FIELD(temp_r3_11, M2C_UNK **, 0x20) = (int *) (&fn_13_57FC);
                M2C_FIELD(temp_r3_11, void **, 0x38) = arg0;
                if (arg0 != NULL) {
                    M2C_FIELD(temp_r3_11, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0);
                }
                M2C_FIELD(temp_r3_11, void **, 0x4C) = (void *) ((u8 *)&lbl_13_rodata_4F8 + 0x28);
                temp_ret_8 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x250), -1, 0x400);
                temp_r3_12 = temp_ret_8;
                if (temp_r3_12 != 0) {
                    fn_8002010C(temp_r3_12, 1U, (*( f32 *)(void *)&(temp_ret_8)), ((s32)0));
                    M2C_FIELD(temp_r3_12, M2C_UNK **, 0x20) = (int *) (&fn_13_5258);
                    M2C_FIELD(temp_r3_12, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_12, u16 *, 6) & 0xFFFE);
                    M2C_FIELD(temp_r3_12, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_12, u8 *, 0xB0) | 0x80);
                    M2C_FIELD(temp_r3_12, f32 *, 0x80) = (f32) lbl_13_rodata_6A8;
                    M2C_FIELD(temp_r3_12, f32 *, 0x88) = (f32) lbl_13_rodata_6AC;
                    M2C_FIELD(temp_r3_12, void **, 0xC8) = arg0;
                    if (arg0 != NULL) {
                        M2C_FIELD(temp_r3_12, s32 *, 0xCC) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    }
                    M2C_FIELD(temp_r3_12, f32 *, 0xD0) = (f32) lbl_13_rodata_6B0;
                }
            }
            break;
        case 10:
            M2C_FIELD(arg0, s8 *, 0x224) = 1;
            break;
        }
    }
    M2C_FIELD(arg0, s16 *, 0x21E) = (s16) (M2C_FIELD(arg0, s16 *, 0x21E) + 1);
}

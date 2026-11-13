#include "types.h"

extern void fn_14_1E3C();
extern void fn_14_1EEC();
extern void fn_14_1F38();
extern void fn_14_2B1C();
extern void fn_14_2EA8();
extern void fn_14_306C();
extern void fn_14_310C();
extern void fn_14_318C();
extern void fn_14_33C8();
extern void fn_14_33E4();
__declspec(section ".data") extern M2C_UNK lbl_14_data_2BC;
__declspec(section ".data") extern M2C_UNK lbl_14_data_C8;
__declspec(section ".data") extern const f32 lbl_14_rodata_114;
__declspec(section ".data") extern const f32 lbl_14_rodata_118;
__declspec(section ".data") extern const f32 lbl_14_rodata_11C;
__declspec(section ".data") extern f32 lbl_14_rodata_120;
__declspec(section ".data") extern f32 lbl_14_rodata_124;
__declspec(section ".data") extern f32 lbl_14_rodata_128;
__declspec(section ".data") extern f32 lbl_14_rodata_12C;
__declspec(section ".data") extern M2C_UNK lbl_14_rodata_88;
__declspec(section ".data") extern f32 lbl_14_rodata_A8;
__declspec(section ".data") extern f32 lbl_14_rodata_BC;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802B2900;

void fn_14_19D8(s32 arg0, s8 arg1) {
    u16 s0;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s16 temp_r6;
    s16 temp_r6_2;
    s32 *temp_r3_2;
    s32 temp_r26;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    s32 phi_r0;
    u8 *phi_r27;
    s32 phi_r26;
    u32 b0;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x180);
    if (temp_r3) {
        M2C_FIELD(temp_r3, u32 *, 0x13C) = fn_8015FFD4(0x640);
        temp_ret = fn_8015FFD4(0x640);
        M2C_FIELD(temp_r3, u32 *, 0x140) = temp_ret;
        if (((u32) M2C_FIELD(temp_r3, u32 *, 0x13C) != 0) && ((u32) M2C_FIELD(temp_r3, u32 *, 0x140) != 0)) {
            fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
            fn_8001F4C0((void *) temp_r3, 0xDAC);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 0xB;
            M2C_FIELD(temp_r3, s8 *, 0xAC) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x100) = arg1;
            M2C_FIELD(temp_r3, s8 *, 0x101) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x102) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x103) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_14_rodata_A8;
            M2C_FIELD(temp_r3, s8 *, 0x109) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x10A) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x10B) = 0;
            M2C_FIELD(temp_r3, s32 **, 0x164) = NULL;
            temp_r3_2 = M2C_FIELD(temp_r3, s32 **, 0x164);
            if (temp_r3_2 != NULL) {
                phi_r0 = *temp_r3_2;
            } else {
                phi_r0 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x168) = phi_r0;
            if (!arg1) {
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5E4;
                fn_800950A4(temp_r3 + 0x118, M2C_FIELD(temp_r3, u32 *, 0x13C), (u32) (&lbl_80230734 + 0xE0));
                temp_r6 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), s16 *, 0xC4);
                M2C_FIELD(temp_r3, u8 *, 0x10F) = 1U;
                M2C_FIELD(temp_r3, s16 *, 0x10C) = temp_r6;
                M2C_FIELD(temp_r3, s8 *, 0x10E) = 1;
                M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_14_rodata_A8;
                M2C_FIELD(temp_r3, s16 **, 0x110) = (s16 *) *((u8 *)&lbl_14_data_C8 + (temp_r6 * 0xC) + (M2C_FIELD(temp_r3, u8 *, 0x10F) * 4));
                fn_80094D18(temp_r3 + 0x118, (s32) *M2C_FIELD(temp_r3, s16 **, 0x110), 1, (s32) temp_r6, ((s32)0), ((s32)0));
            } else {
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5E6;
                fn_800950A4(temp_r3 + 0x118, M2C_FIELD(temp_r3, u32 *, 0x13C), (u32) (&lbl_80230734 + 0x104));
                temp_r6_2 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), s16 *, 0xC4);
                M2C_FIELD(temp_r3, u8 *, 0x10F) = 2U;
                M2C_FIELD(temp_r3, s16 *, 0x10C) = temp_r6_2;
                M2C_FIELD(temp_r3, s8 *, 0x10E) = 1;
                M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_14_rodata_A8;
                M2C_FIELD(temp_r3, s16 **, 0x110) = (s16 *) *((u8 *)&lbl_14_data_C8 + (temp_r6_2 * 0xC) + (M2C_FIELD(temp_r3, u8 *, 0x10F) * 4));
                fn_80094D18(temp_r3 + 0x118, (s32) *M2C_FIELD(temp_r3, s16 **, 0x110), 1, (s32) temp_r6_2, ((s32)0), ((s32)0));
            }
            sp18 = M2C_FIELD(&lbl_14_rodata_88, s32 *, 0);
            sp1C = M2C_FIELD(&lbl_14_rodata_88, s32 *, 4);
            sp20 = M2C_FIELD(&lbl_14_rodata_88, s32 *, 8);
            fn_800D335C((u32) &sp10, temp_r3 + 0x144, temp_r3, 0x111U, (u32) &sp18, 0U, 0U, 1U, lbl_14_rodata_BC);
            sp8 = M2C_FIELD(temp_r3, s32 *, 0x144);
            spC = M2C_FIELD(temp_r3, s32 *, 0x148);
            fn_800D2EF8(&sp8, temp_r3 + 0x40);
            M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_14_rodata_A8;
            M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_14_rodata_114;
            M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_14_rodata_118;
            M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_14_rodata_11C;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_14_2B1C);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_14_1F38);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_14_1EEC);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_14_1E3C);
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
            temp_r3_3 = temp_ret_2;
            if (temp_r3_3 != 0) {
                fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
                if ((u8) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x10), u8 *, 0x100) != 0) {
                    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) lbl_14_rodata_120;
                    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) lbl_14_rodata_124;
                    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) lbl_14_rodata_128;
                } else {
                    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) lbl_14_rodata_12C;
                    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) lbl_14_rodata_124;
                    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) lbl_14_rodata_128;
                }
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_14_2EA8);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_14_318C);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x24) = (int *) (&fn_14_310C);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_14_306C);
            }
            phi_r27 = (u8 *)&lbl_14_data_2BC + (arg1 * 0x78);
            phi_r26 = 0;
            do {
                /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
                temp_r3_4 = temp_ret_3;
                if (temp_r3_4 != 0) {
                    fn_8002010C(temp_r3_4, 4U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
                    M2C_FIELD(temp_r3_4, s16 *, 0xE4) = 0;
                    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = 0;
                    M2C_FIELD(temp_r3_4, s32 *, 0x90) = (s32) M2C_FIELD(phi_r27, s16 *, 4);
                    M2C_FIELD(temp_r3_4, s32 *, 0x94) = (s32) M2C_FIELD(phi_r27, s16 *, 6);
                    M2C_FIELD(temp_r3_4, s32 *, 0x98) = (s32) M2C_FIELD(phi_r27, s16 *, 8);
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC4) = (int *) (&fn_14_33C8);
                    M2C_FIELD(temp_r3_4, s8 *, 0xCC) = 7;
                    M2C_FIELD(temp_r3_4, s32 *, 0x100) = (s32) arg1;
                    M2C_FIELD(temp_r3_4, s32 *, 0x104) = phi_r26;
                    M2C_FIELD(temp_r3_4, s32 *, 0x20) = 0;
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x24) = (int *) (&fn_14_33E4);
                    M2C_FIELD(temp_r3_4, s32 *, 0x2C) = 0;
                    M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) & 0xFFFE);
                }
                temp_r26 = phi_r26 + 1;
                phi_r27 += 0xA;
                phi_r26 = temp_r26;
            } while (temp_r26 < 0xC);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    }
}

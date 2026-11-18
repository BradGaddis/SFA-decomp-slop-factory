#include "types.h"

extern M2C_UNK fn_14_19D8();                   /* extern */
extern void fn_14_13E8();
extern void fn_14_1434();
extern void fn_14_35A4();
extern void fn_14_35BC();
extern void fn_14_360C();
extern void fn_14_3670();
__declspec(section ".data") extern M2C_UNK lbl_14_data_19C;
__declspec(section ".data") extern M2C_UNK lbl_14_data_C8;
__declspec(section ".data") extern f32 lbl_14_rodata_104;
__declspec(section ".data") extern const f32 lbl_14_rodata_108;
__declspec(section ".data") extern M2C_UNK lbl_14_rodata_70;
__declspec(section ".data") extern f32 lbl_14_rodata_A8;
__declspec(section ".data") extern f32 lbl_14_rodata_BC;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385418;

void fn_14_1060(s32 arg0) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 b0;
    s32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    M2C_UNK *phi_r27;
    M2C_UNK sp8;
    s32 phi_r29;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x270);
    if (temp_r3 != 0) {
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x188);
        temp_r3_2 = temp_ret;
        if (temp_r3_2) {
            fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, s8 *, 0xAC) = 0;
            M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
            M2C_FIELD(temp_r3, u32 *, 0xC0) = temp_r3_2;
            fn_800950A4(temp_r3 + 0xD0, M2C_FIELD(temp_r3, u32 *, 0xC0) + 0x38, (u32) (&lbl_80385418 + 0x10));
            M2C_FIELD(temp_r3, u8 *, 0xC7) = 0U;
            M2C_FIELD(temp_r3, s16 *, 0xC4) = 0;
            M2C_FIELD(temp_r3, s8 *, 0xC6) = 1;
            M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_14_rodata_A8;
            M2C_FIELD(temp_r3, s16 **, 0xC8) = (s16 *) *((u8 *)&lbl_14_data_C8 + (M2C_FIELD(temp_r3, u8 *, 0xC7) * 4));
            fn_80094D18(temp_r3 + 0xD0, (s32) *M2C_FIELD(temp_r3, s16 **, 0xC8), (s32) &lbl_14_rodata_A8, ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(temp_r3, s8 *, 0x246) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x245) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x244) = 1;
            M2C_FIELD(temp_r3, s32 *, 0x248) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x24C) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x250) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x254) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x258) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x25C) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x260) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x264) = 0;
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
            temp_r3_3 = temp_ret_2;
            if (temp_r3_3 != 0) {
                fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C(0x1E6U, temp_r3_3, 0U, temp_r3_3 + 0x40, 0x1801U);
                M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_14_35A4);
                M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 7;
                sp18 = M2C_FIELD(&lbl_14_rodata_70, s32 *, 0);
                sp1C = M2C_FIELD(&lbl_14_rodata_70, s32 *, 4);
                sp20 = M2C_FIELD(&lbl_14_rodata_70, s32 *, 8);
                fn_800D335C((u32) &sp8, temp_r3_3 + 0x100, temp_r3_3, 0x111U, (u32) &sp18, 0U, 0U, 1U, lbl_14_rodata_BC);
                sp10 = M2C_FIELD(temp_r3_3, s32 *, 0x100);
                sp14 = M2C_FIELD(temp_r3_3, s32 *, 0x104);
                fn_800D2EF8(&sp10, temp_r3_3 + 0x40);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x24) = (int *) (&fn_14_360C);
                M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_14_35BC);
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
                phi_r27 = &lbl_14_data_19C;
                phi_r29 = 0;
                do {
                    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_3, -1, 0xD0);
                    temp_r3_4 = temp_ret_3;
                    if (temp_r3_4 != 0) {
                        fn_8002010C(temp_r3_4, 1U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
                        M2C_FIELD(temp_r3_4, s32 *, 0xA8) = (s32) M2C_FIELD(phi_r27, s32 *, 0);
                        M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(phi_r27, f32 *, 4);
                        M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(phi_r27, f32 *, 8);
                        M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(phi_r27, f32 *, 0xC);
                        M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r3_4, f32 *, 0x84) - lbl_14_rodata_104);
                        M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) (M2C_FIELD(temp_r3_4, f32 *, 0x88) - lbl_14_rodata_108);
                        M2C_FIELD(temp_r3_4, s32 *, 0x90) = (s32) M2C_FIELD(phi_r27, s16 *, 0x10);
                        M2C_FIELD(temp_r3_4, s32 *, 0x94) = (s32) M2C_FIELD(phi_r27, s16 *, 0x12);
                        M2C_FIELD(temp_r3_4, s32 *, 0x98) = (s32) M2C_FIELD(phi_r27, s16 *, 0x14);
                        M2C_FIELD(temp_r3_4, u8 *, 0xAC) = (u8) M2C_FIELD(phi_r27, u8 *, 0x16);
                        M2C_FIELD(temp_r3_4, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 0xB0) | 0x80);
                        M2C_FIELD(temp_r3_4, s32 *, 0xC0) = phi_r29;
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = NULL;
                        M2C_FIELD(temp_r3_4, s32 *, 0x28) = 0;
                        if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xA8) == 0x15F2) {
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_14_3670);
                            M2C_FIELD(temp_r3_4, f32 *, 0xC4) = (f32) lbl_14_rodata_A8;
                        }
                    }
                    temp_r29 = phi_r29 + 1;
                    phi_r27 += 0x18;
                    phi_r29 = temp_r29;
                } while (temp_r29 < 0xC);
            }
            fn_14_19D8(temp_r3, 0);
            fn_14_19D8(temp_r3, 1);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_14_1434);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_14_13E8);
            return;
        }
        fn_8003CE84((u32) &lbl_802B2900, temp_r3);
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    }
}

#include "types.h"

extern void fn_18_22AC();
__declspec(section ".data") extern f32 lbl_18_rodata_70;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_8C;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
__declspec(section ".data") extern f32 lbl_18_rodata_98;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
__declspec(section ".data") extern f32 lbl_18_rodata_B0;
__declspec(section ".data") extern f32 lbl_18_rodata_D8;
__declspec(section ".data") extern f32 lbl_18_rodata_DC;
__declspec(section ".data") extern f32 lbl_18_rodata_E0;
__declspec(section ".data") extern f32 lbl_18_rodata_E4;
__declspec(section ".data") extern f32 lbl_18_rodata_E8;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_18_1D88(u8 *arg0) {
    f32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_ret;
    s32 temp_r26;
    s32 temp_r30;
    u32 *temp_r3;
    u32 *temp_r6;
    u32 temp_r3_6;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    u8 phi_r4;
    f32 phi_f1;
    void *phi_r30;
    s32 phi_r26;
    u8 *phi_r25;
    s16 phi_r27;
    u32 b0;

    sp1C = 0;
    sp20 = lbl_18_rodata_D8;
    sp18 = (s32) (lbl_18_rodata_90 * M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0x100));
    fn_8003C754(arg0 + 0x3C, &sp18);
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_18_rodata_DC;
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0xE7) != 0) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x14D) == 0) {
            temp_r3 = M2C_FIELD(arg0, u32 **, 0x150);
            phi_r4 = 0U;
            if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x154))) {
                phi_r4 = 1U;
            }
            if (phi_r4 == 0) {
                fn_800D335C((u32) &sp10, (u32) (arg0 + 0x150), (u32) arg0, 0x26AU, (u32) (arg0 + 0x3C), 0U, 0U, 1U, lbl_18_rodata_E0);
                M2C_FIELD(arg0, u8 *, 0x14D) = 1U;
            }
        }
    } else if ((u8) M2C_FIELD(arg0, u8 *, 0x14D) != 0) {
        temp_r6 = M2C_FIELD(arg0, u32 **, 0x150);
        sp8 = temp_r6;
        spC = M2C_FIELD(arg0, u32 *, 0x154);
        fn_800D32DC(&sp8, 0, (s32) &lbl_18_rodata_8C, (s32) temp_r6);
        M2C_FIELD(arg0, u8 *, 0x14D) = 0U;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x38);
    if (((u8) M2C_FIELD(temp_r3_2, u8 *, 0xE8) != 0) && ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x108) == 0)) {
        M2C_FIELD(arg0, s32 *, 0x148) = (s32) (M2C_FIELD(arg0, s32 *, 0x148) + ((s32) (lbl_80385AFC << 0xA) >> 8));
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x38);
        temp_f31 = fn_8003C844((s32) M2C_FIELD(arg0, void **, 0x38));
        fn_8015F1BC(M2C_FIELD(temp_r3_3, f32 *, 0xC8), M2C_FIELD(temp_r3_3, f32 *, 0xD0), ((s32)0));
        if (fn_8003C7E8((s32) &lbl_18_rodata_90) < lbl_18_rodata_74) {
            temp_r3_4 = M2C_FIELD(arg0, void **, 0x38);
            /* add `extern f32 fn_8003C844(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f31_2 = fn_8003C844((s32) M2C_FIELD(arg0, void **, 0x38));
            fn_8015F1BC(M2C_FIELD(temp_r3_4, f32 *, 0xC8), M2C_FIELD(temp_r3_4, f32 *, 0xD0), ((s32)0));
            phi_f1 = -fn_8003C7E8((s32) &lbl_18_rodata_90);
        } else {
            temp_r3_5 = M2C_FIELD(arg0, void **, 0x38);
            temp_f31_3 = fn_8003C844((s32) M2C_FIELD(arg0, void **, 0x38));
            fn_8015F1BC(M2C_FIELD(temp_r3_5, f32 *, 0xC8), M2C_FIELD(temp_r3_5, f32 *, 0xD0), ((s32)0));
            phi_f1 = fn_8003C7E8((s32) &lbl_18_rodata_90);
        }
        if ((phi_f1 < lbl_18_rodata_70) != 0) {
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0xC8);
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0xCC);
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0xD0);
            phi_r30 = arg0 + 0x48;
        } else {
            sp20 = lbl_18_rodata_E4;
            sp18 += (s32) (lbl_18_rodata_90 * (lbl_18_rodata_70 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x148))));
            fn_8003C754(arg0 + ((M2C_FIELD(arg0, u8 *, 0x14C) * 0xC) + 0x54), &sp18);
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x14C) * 0xC)), f32 *, 0x58) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0xCC);
            phi_r30 = arg0 + ((M2C_FIELD(arg0, u8 *, 0x14C) * 0xC) + 0x54);
        }
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x144) == lbl_18_rodata_74) {
            temp_r3_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x134);
            if (temp_r3_6 != 0) {
                M2C_FIELD(temp_r3_6, f32 *, 0x40) = (f32) lbl_18_rodata_74;
                M2C_FIELD(temp_r3_6, f32 *, 0x44) = (f32) lbl_18_rodata_98;
                M2C_FIELD(temp_r3_6, void **, 0x4C) = (void *) (arg0 + 0x3C);
                M2C_FIELD(temp_r3_6, void **, 0x50) = phi_r30;
                temp_f31_4 = lbl_18_rodata_E8;
                phi_r26 = 0;
                phi_r27 = fn_8003C9A4(0, 0xFFFF);
                phi_r25 = (void *) temp_r3_6;
                do {
                    temp_f30 = temp_f31_4 * fn_8015F068((s32) (((phi_r26 + 1) << 0xF) / 9));
                    M2C_FIELD(phi_r25, f32 *, 0x64) = (f32) (temp_f30 * fn_8015F068((s32) phi_r27));
                    temp_ret = fn_8015EFD0((s32) phi_r27);
                    M2C_FIELD(phi_r25, f32 *, 0x68) = (f32) (temp_f30 * temp_ret);
                    temp_r30 = fn_8003C8FC((*( s32 *)(void *)&(temp_ret)));
                    temp_r26 = phi_r26 + 1;
                    phi_r26 = temp_r26;
                    phi_r27 = (s16) (phi_r27 + (fn_8003C9A4(0x2000, 0x6000) * temp_r30));
                    phi_r25 += 8;
                } while (temp_r26 < 8);
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (int *) (&fn_18_22AC);
            }
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_18_rodata_AC;
            M2C_FIELD(arg0, u8 *, 0x14C) = (u8) (M2C_FIELD(arg0, u8 *, 0x14C) + 1);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x14C) >= 0x14U) {
                M2C_FIELD(arg0, u8 *, 0x14C) = 0U;
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x158) < 0) {
            M2C_FIELD(arg0, s16 *, 0x158) = fn_8009145C(0x71U, (u32) (arg0 + 0x3C), 0U, (u32) arg0, ((s32)0), ((s32)0), ((s32)0), lbl_18_rodata_7C, lbl_18_rodata_74);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_18_rodata_74;
        M2C_FIELD(arg0, s32 *, 0x148) = 0;
        M2C_FIELD(arg0, u8 *, 0x14C) = 0U;
        M2C_FIELD(arg0, s16 *, 0x158) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x158), lbl_18_rodata_B0);
    }
}

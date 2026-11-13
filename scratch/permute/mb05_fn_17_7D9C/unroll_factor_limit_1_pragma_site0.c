#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_17_8280();
__declspec(section ".data") extern const f32 lbl_17_rodata_1CC;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;

void fn_17_7D9C(u8 *arg0) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f31;
    s32 temp_r0;
    u32 temp_r3;
    s32 temp_r30;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                return;
            }
            temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xD0);
            if (temp_r3 != 0) {
                M2C_FIELD(temp_r3, void **, 0x38) = arg0;
                M2C_FIELD(temp_r3, s32 *, 0x3C) = 0xD;
                M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_8280);
            }
            M2C_FIELD(arg0, u8 *, 0x2D3) = 0U;
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            return;
        }
        if (temp_r0 < 3) {
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015D2A4((u32) ((s32) -(lbl_80385AFC << 9) >> 8), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D25C(arg0 + 0x40);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + M2C_FIELD(arg0, f32 *, 0x2D4));
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) (M2C_FIELD(arg0, f32 *, 0x74) + M2C_FIELD(arg0, f32 *, 0x2D8));
            M2C_FIELD(arg0, f32 *, 0x78) = (f32) (M2C_FIELD(arg0, f32 *, 0x78) + M2C_FIELD(arg0, f32 *, 0x2DC));
            if (M2C_FIELD(arg0, f32 *, 0x78) < lbl_17_rodata_C0) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            }
        }
    } else if ((u8) M2C_FIELD(arg0, u8 *, 0x2D3) != 0) {
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x10C) * 0x2AAA;
        temp_f31 = lbl_17_rodata_1CC * fn_8015F068(temp_r30);
        temp_f2 = lbl_17_rodata_1CC * fn_8015EFD0(temp_r30);
        sp8 = temp_f31 - M2C_FIELD(arg0, f32 *, 0x70);
        spC = temp_f2 - M2C_FIELD(arg0, f32 *, 0x74);
        sp10 = lbl_17_rodata_C0 - M2C_FIELD(arg0, f32 *, 0x78);
        fn_8015E904(&sp8, &sp8);
        fn_8015E8DC(arg0 + 0x2D4, &sp8, (s32) &lbl_17_rodata_CC);
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        fn_80091E9C(0x39U, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    }
}

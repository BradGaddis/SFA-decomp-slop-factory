#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_15_bss_0;
__declspec(section ".data") extern f32 lbl_15_rodata_12C;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_1C8;
__declspec(section ".data") extern f32 lbl_15_rodata_1D8;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F4;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_15_43A4(u8 * __restrict arg0) {
    u8 *self = arg0;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_r0;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r6;
    u8 var_r4;
    u8 var_r4_2;
    u8 *temp_r31;
    void *temp_r3;

    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_r3 = self + 0x80;
        fn_8015E874(temp_r3, temp_r3, self + 0x100);
        if (M2C_FIELD(self, f32 *, 0x88) < lbl_15_rodata_C0) {
            M2C_FIELD(self, f32 *, 0x88) = (f32) lbl_15_rodata_C0;
            var_r4 = 0;
            M2C_FIELD(self, f32 *, 0x10C) = (f32) lbl_15_rodata_130;
            temp_r31 = M2C_FIELD(self, void **, 0x110);
            temp_r3_2 = M2C_FIELD(temp_r31, u32 **, 0xC);
            if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(temp_r31, u32 *, 0x10))) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                M2C_FIELD(temp_r31, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x80);
                M2C_FIELD(temp_r31, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x84);
                M2C_FIELD(temp_r31, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x88);
            }
            temp_r3_3 = M2C_FIELD(temp_r31, u32 **, 4);
            var_r4_2 = 0;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(temp_r31, u32 *, 8))) {
                var_r4_2 = 1;
            }
            if (var_r4_2 == 0) {
                fn_800D335C((u32) &sp8, (u32) (temp_r31 + 4), 0U, 0x254U, 0U, 0U, 0U, 1U, lbl_15_rodata_EC);
                sp10 = M2C_FIELD(temp_r31, u32 **, 4);
                sp14 = M2C_FIELD(temp_r31, u32 *, 8);
                fn_800D21CC(&sp10, 0);
                sp18 = M2C_FIELD(temp_r31, u32 **, 4);
                sp1C = M2C_FIELD(temp_r31, u32 *, 8);
                fn_800D20C8(&sp18, 1);
            }
            sp20 = M2C_FIELD(temp_r31, u32 **, 4);
            sp24 = M2C_FIELD(temp_r31, u32 *, 8);
            fn_800D2A50(&sp20, (s32) (self + 0x80));
            temp_r6 = M2C_FIELD(temp_r31, u32 **, 4);
            sp28 = temp_r6;
            sp2C = M2C_FIELD(temp_r31, u32 *, 8);
            fn_800D32DC(&sp28, 0, (s32) &lbl_15_rodata_1C8, (s32) temp_r6);
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            return;
        }
        return;
    case 1:
        M2C_FIELD(self, f32 *, 0x10C) = (f32) (M2C_FIELD(self, f32 *, 0x10C) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(self, f32 *, 0x10C) == lbl_15_rodata_C0) {
            M2C_FIELD(self, f32 *, 0x10C) = (f32) lbl_15_rodata_1D8;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        memset(&lbl_15_bss_0, 0, 0x2C);
        M2C_FIELD(&lbl_15_bss_0, void **, 0) = self;
        M2C_FIELD(&lbl_15_bss_0, s32 *, 0x24) = 0x2F0;
        M2C_FIELD(&lbl_15_bss_0, s8 *, 0x20) = 1;
        M2C_FIELD(&lbl_15_bss_0, f32 *, 4) = (f32) M2C_FIELD(self, f32 *, 0x80);
        M2C_FIELD(&lbl_15_bss_0, f32 *, 8) = (f32) M2C_FIELD(self, f32 *, 0x84);
        temp_f1 = M2C_FIELD(self, f32 *, 0x88);
        M2C_FIELD(&lbl_15_bss_0, f32 *, 0xC) = temp_f1;
        M2C_FIELD(&lbl_15_bss_0, f32 *, 0x10) = (f32) lbl_15_rodata_F4;
        M2C_FIELD(&lbl_15_bss_0, s16 *, 0x28) = 0x3F;
        M2C_FIELD(&lbl_15_bss_0, s8 *, 0x2A) = 5;
        fn_80025494((u32) &lbl_15_bss_0, temp_f1);
        return;
    case 2:
        M2C_FIELD(self, f32 *, 0x10C) = (f32) (M2C_FIELD(self, f32 *, 0x10C) - lbl_80385B08);
        temp_f1_2 = M2C_FIELD(self, f32 *, 0x10C);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f1_2 == lbl_15_rodata_C0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1_2 == lbl_15_rodata_12C) {
            memset(&lbl_15_bss_0, 0, 0x2C);
            M2C_FIELD(&lbl_15_bss_0, void **, 0) = self;
            M2C_FIELD(&lbl_15_bss_0, s32 *, 0x24) = 0x2F0;
            M2C_FIELD(&lbl_15_bss_0, s8 *, 0x20) = 1;
            M2C_FIELD(&lbl_15_bss_0, f32 *, 4) = (f32) M2C_FIELD(self, f32 *, 0x80);
            M2C_FIELD(&lbl_15_bss_0, f32 *, 8) = (f32) M2C_FIELD(self, f32 *, 0x84);
            temp_f1_3 = M2C_FIELD(self, f32 *, 0x88);
            M2C_FIELD(&lbl_15_bss_0, f32 *, 0xC) = temp_f1_3;
            M2C_FIELD(&lbl_15_bss_0, f32 *, 0x10) = (f32) lbl_15_rodata_F4;
            M2C_FIELD(&lbl_15_bss_0, s16 *, 0x28) = 0x3F;
            M2C_FIELD(&lbl_15_bss_0, s8 *, 0x2A) = 5;
            fn_80025494((u32) &lbl_15_bss_0, temp_f1_3);
        }
        break;
    }
}

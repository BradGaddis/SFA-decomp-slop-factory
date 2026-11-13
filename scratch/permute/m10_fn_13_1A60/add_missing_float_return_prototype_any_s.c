#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_13_bss_190;
__declspec(section ".data") extern M2C_UNK lbl_13_data_40;
__declspec(section ".data") extern M2C_UNK lbl_13_data_50;
__declspec(section ".data") extern const f32 lbl_13_rodata_188;
__declspec(section ".data") extern const f32 lbl_13_rodata_18C;
__declspec(section ".data") extern f32 lbl_13_rodata_190;
__declspec(section ".data") extern const f32 lbl_13_rodata_1A0;
__declspec(section ".data") extern const f32 lbl_13_rodata_1A4;
__declspec(section ".data") extern const f32 lbl_13_rodata_1A8;
extern M2C_UNK lbl_802A2B60;
extern volatile s32 lbl_80385AF4;
extern volatile f32 lbl_80385B08;

void fn_13_1A60(u8 *arg0) {
    u8 sp_frame __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    f32 temp_f4;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    u32 *var_r0;
    u32 *var_r30;
    u32 *var_r5;

    if ((s8) M2C_FIELD(&lbl_13_bss_190, u8 *, 0x2E4) == 0) {
        M2C_FIELD(&lbl_13_bss_190, u8 *, 0x2E4) = 1U;
        M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2E0) = (f32) lbl_13_rodata_1A0;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 5U) {
        var_r30 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2C0);
        if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4))) {
            var_r0 = var_r30;
        } else {
            var_r0 = NULL;
        }
        if (var_r0 != NULL) {
            if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4))) {

            } else {
                var_r30 = NULL;
            }
            if (var_r30 != NULL) {
                temp_f1 = (lbl_80385B08 * lbl_13_rodata_18C) + M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4);
                M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) = temp_f1;
                if (temp_f1 > lbl_13_rodata_1A4) {
                    M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) = (f32) lbl_13_rodata_1A4;
                }
  arg_sp14 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(&lbl_13_data_50, f32 *, 4) - M2C_FIELD(&lbl_13_data_40, f32 *, 4))) + M2C_FIELD(&lbl_13_data_40, f32 *, 4);
                 arg_sp10 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(&lbl_13_data_50, f32 *, 0) - M2C_FIELD(&lbl_13_data_40, f32 *, 0))) + M2C_FIELD(&lbl_13_data_40, f32 *, 0);
                arg_sp18 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(&lbl_13_data_50, f32 *, 8) - M2C_FIELD(&lbl_13_data_40, f32 *, 8))) + M2C_FIELD(&lbl_13_data_40, f32 *, 8);
                fn_8015D1C4();
                fn_80020318(var_r30 + 0x80);
                fn_8015D484(M2C_FIELD(var_r30, u32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8015EA1C(&arg_sp50, &arg_sp10, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                var_r5 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2B8);
                if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2B8), u32 *, 4))) {

                } else {
                    var_r5 = NULL;
                }
                if (var_r5 != NULL) {
                    arg_sp40 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x80) + M2C_FIELD(var_r30, f32 *, 0x80));
                    arg_sp44 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x84) + M2C_FIELD(var_r30, f32 *, 0x84));
                    arg_sp48 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x88) + M2C_FIELD(var_r30, f32 *, 0x88));
                } else {
                    arg_sp40 = M2C_FIELD(var_r30, f32 *, 0x80);
                    arg_sp44 = M2C_FIELD(var_r30, f32 *, 0x84);
                    arg_sp48 = M2C_FIELD(var_r30, f32 *, 0x88);
                }
                fn_8015E8A8(&arg_sp1C, &arg_sp50, &arg_sp40);
                fn_800319F0(arg0 + 0x50, arg0 + 0x54, (u32) &arg_sp1C, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
            M2C_FIELD(arg0, f32 *, 0x1C0) = arg_sp50;
            M2C_FIELD(arg0, f32 *, 0x1C4) = arg_sp54;
            M2C_FIELD(arg0, f32 *, 0x1C8) = arg_sp58;
            M2C_FIELD(arg0, s32 *, 0x1D0) = (s32) M2C_FIELD(arg0, s32 *, 0x50);
            M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) M2C_FIELD(arg0, s32 *, 0x54);
            M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_13_rodata_1A4;
            M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_13_rodata_1A4;
            M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x20C) == lbl_13_rodata_188) {
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) ((lbl_13_rodata_190 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_18C);
                M2C_FIELD(arg0, s16 *, 0x208) = (s16) (fn_800203E4(0x1FFF) + 0x2000);
                temp_r3 = M2C_FIELD(arg0, s16 *, 0x208);
                if (temp_r3 & 1) {
                    M2C_FIELD(arg0, s16 *, 0x208) = (s16) -temp_r3;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x210) == lbl_13_rodata_188) {
                M2C_FIELD(arg0, f32 *, 0x210) = (f32) ((lbl_13_rodata_190 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_18C);
                M2C_FIELD(arg0, s16 *, 0x20A) = (s16) (fn_800203E4(0x1FFF) + 0x800);
                temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x20A);
                if (temp_r3_2 & 1) {
                    M2C_FIELD(arg0, s16 *, 0x20A) = (s16) -temp_r3_2;
                }
            }
            M2C_FIELD(arg0, s16 *, 0x204) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x204), (s32) M2C_FIELD(arg0, s16 *, 0x208), 0x96, 0);
            M2C_FIELD(arg0, s16 *, 0x206) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x206), (s32) M2C_FIELD(arg0, s16 *, 0x20A), 0x96, 0);
            M2C_FIELD(arg0, s16 *, 0x200) = (s16) (M2C_FIELD(arg0, s16 *, 0x200) + ((s16) M2C_FIELD(arg0, s16 *, 0x204) / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, s16 *, 0x202) = (s16) (M2C_FIELD(arg0, s16 *, 0x202) + ((s16) M2C_FIELD(arg0, s16 *, 0x206) / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, f32 *, 0x220) = (f32) (M2C_FIELD(arg0, f32 *, 0x220) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x220) == lbl_13_rodata_188) {
                M2C_FIELD(arg0, f32 *, 0x220) = (f32) ((lbl_13_rodata_190 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_18C);
                M2C_FIELD(arg0, s16 *, 0x21C) = (s16) (fn_800203E4(0x1FFF) + 0x2000);
                temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x21C);
                if (temp_r3_3 & 1) {
                    M2C_FIELD(arg0, s16 *, 0x21C) = (s16) -temp_r3_3;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x224) = (f32) (M2C_FIELD(arg0, f32 *, 0x224) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x224) == lbl_13_rodata_188) {
                M2C_FIELD(arg0, f32 *, 0x224) = (f32) ((lbl_13_rodata_190 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_18C);
                M2C_FIELD(arg0, s16 *, 0x21E) = (s16) (fn_800203E4(0x1FFF) + 0x800);
                temp_r3_4 = M2C_FIELD(arg0, s16 *, 0x21E);
                if (temp_r3_4 & 1) {
                    M2C_FIELD(arg0, s16 *, 0x21E) = (s16) -temp_r3_4;
                }
            }
            M2C_FIELD(arg0, s16 *, 0x218) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x218), (s32) M2C_FIELD(arg0, s16 *, 0x21C), 0x1AE, 0);
            M2C_FIELD(arg0, s16 *, 0x21A) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x21A), (s32) M2C_FIELD(arg0, s16 *, 0x21E), 0x1AE, 0);
            M2C_FIELD(arg0, s16 *, 0x214) = (s16) (M2C_FIELD(arg0, s16 *, 0x214) + ((s16) M2C_FIELD(arg0, s16 *, 0x218) / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, s16 *, 0x216) = (s16) (M2C_FIELD(arg0, s16 *, 0x216) + ((s16) M2C_FIELD(arg0, s16 *, 0x21A) / (s32) lbl_80385AF4));
  temp_f30 = lbl_13_rodata_1A8 * fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x202)) * temp_f31;
             temp_f31 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x200));
  temp_f31_3 = lbl_13_rodata_1A8 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x202)) * temp_f31_2;
             temp_f31_2 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x200));
            temp_f1_2 = lbl_13_rodata_1A8 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C0) + temp_f30);
            M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C4) + temp_f1_2);
            M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C8) + temp_f31_3);
            temp_f31_4 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x214));
            arg_sp30 = lbl_13_rodata_1A4 * fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x216)) * temp_f31_4;
            /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f31_5 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x214));
            arg_sp38 = lbl_13_rodata_1A4 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x216)) * temp_f31_5;
            temp_f4 = lbl_13_rodata_1A4 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x214));
            arg_sp34 = temp_f4;
            arg_sp30 += arg_sp40;
            arg_sp34 = temp_f4 + arg_sp44;
            arg_sp38 += arg_sp48;
            fn_8015E8A8(&arg_sp30, arg0 + 0x1C0, &arg_sp30);
            fn_800319F0((u32) (arg0 + 0x1D0), (u32) (arg0 + 0x1D4), (u32) &arg_sp30, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x1C0);
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x1C4);
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
            M2C_FIELD(arg0, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x1D0);
            M2C_FIELD(arg0, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x1D4);
            M2C_FIELD(arg0, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x1D8);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
            M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        }
    }
}

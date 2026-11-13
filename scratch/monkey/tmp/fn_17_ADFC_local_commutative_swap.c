#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_17_data_264;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_19C;
__declspec(section ".data") extern f32 lbl_17_rodata_1B4;
__declspec(section ".data") extern f32 lbl_17_rodata_1B8;
__declspec(section ".data") extern f32 lbl_17_rodata_21C;
__declspec(section ".data") extern f32 lbl_17_rodata_220;
__declspec(section ".data") extern f32 lbl_17_rodata_224;
__declspec(section ".data") extern f32 lbl_17_rodata_228;
__declspec(section ".data") extern f32 lbl_17_rodata_22C;
__declspec(section ".data") extern f32 lbl_17_rodata_230;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E4;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
extern f32 lbl_80385B08;

void fn_17_ADFC(u8 *arg0) {
    M2C_UNK sp74;
    M2C_UNK sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r5;
    s32 temp_r8;
    s32 temp_r9;
    u32 temp_r3_2;
    u8 temp_r30;
    temp_r3 * void;
    u8 *temp_r4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    __typeof__(fn_800284DC(M2C_FIELD(arg0, u32 *, 0x10), (u32) &sp44, (u32) &sp38, 0x70U)) __m2c_bw1;
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                return;
            }
            if ((u8) M2C_FIELD((M2C_FIELD(arg0, void **, 0x100) + M2C_FIELD(arg0, s32 *, 0x10C)), u8 *, 0x17E) == 6) {
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            }
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x114) == lbl_17_rodata_C0) {
            temp_r4 = M2C_FIELD(arg0, void **, 0x100);
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x70);
            temp_r3 = temp_r4 + M2C_FIELD(arg0, s32 *, 0x10C);
            temp_r30 = M2C_FIELD(temp_r3, u8 *, 0x18A);
            sp44 = temp_f2;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x74);
            sp48 = temp_f1;
            temp_f4 = M2C_FIELD(arg0, f32 *, 0x78);
            sp4C = temp_f4;
            temp_f0 = M2C_FIELD(temp_r4, f32 *, 0x140);
            sp38 = temp_f0;
            temp_f0_2 = M2C_FIELD(temp_r4, f32 *, 0x144);
            sp3C = temp_f0_2;
            temp_f3 = M2C_FIELD(temp_r4, f32 *, 0x148);
            sp40 = temp_f3;
            sp38 = temp_f0 - temp_f2;
            sp3C = temp_f0_2 - temp_f1;
            sp40 = temp_f3 - temp_f4;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x110) == 0) {
                temp_r29 = (s32) ((lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) *((u8 *)&lbl_17_data_264 + temp_r30))) / lbl_17_rodata_E8);
                sp2C = lbl_17_rodata_1B4 * fn_8015F068(temp_r29);
                temp_f1_2 = lbl_17_rodata_1B4 * fn_8015EFD0(temp_r29);
                sp34 = lbl_17_rodata_C0;
                sp30 = temp_f1_2;
                if ((s32) temp_r30 >= 6) {
                    sp30 = temp_f1_2 - lbl_17_rodata_21C;
                }
                fn_80011AE8((u32) &sp74, 0U, (u32) (arg0 + 0x40));
                fn_800131C4(&sp20, &sp2C, &sp74);
                sp44 += sp20;
                sp48 += sp24;
                sp4C += sp28;
                __m2c_bw1 = (fn_800284DC(M2C_FIELD(arg0, u32 *, 0x10), (u32) &sp44, (u32) &sp38, 0x70U));
                M2C_FIELD(arg0, f32 *, 0x114) = (*( f32 *)(void *)&__m2c_bw1);
                fn_800CF3D0((u32) arg0, 0x70U, (u32) (arg0 + 0x40), (u32) &sp2C, 1U, lbl_17_rodata_154);
            } else {
                if ((s32) temp_r30 < 6) {
                    temp_r5 = ((temp_r30 + 1) & 2) - 1;
                    sp14 = lbl_17_rodata_154 * (f32) temp_r5;
                    var_f31 = (f32) temp_r5;
                    sp18 = lbl_17_rodata_220 * (f32) ((s32) temp_r30 >> 1);
                    sp1C = lbl_17_rodata_C0;
                } else {
                    temp_r9 = M2C_FIELD(temp_r3, u8 *, 0x18A) % 6;
                    temp_r8 = ((temp_r9 + 1) & 2) - 1;
                    sp1C = lbl_17_rodata_228;
                    sp14 = lbl_17_rodata_1B8 * (f32) temp_r8;
                    var_f31 = lbl_17_rodata_19C * (f32) temp_r8;
                    sp18 = (lbl_17_rodata_220 * (f32) (temp_r9 >> 1)) - lbl_17_rodata_224;
                }
                sp1C += lbl_17_rodata_C8;
                fn_80011AE8((u32) &sp50, 0U, (u32) (arg0 + 0x40));
                fn_800131C4(&sp8, &sp14, &sp50);
                sp44 += sp8;
                sp48 += spC;
                sp4C += sp10;
                temp_r29_2 = -(M2C_FIELD(arg0, s32 *, 0x10C) * 0x2AAA);
                sp38 = var_f31 * fn_8015EFD0(temp_r29_2);
                sp3C = var_f31 * fn_8015F068(temp_r29_2);
                sp40 = lbl_17_rodata_19C;
                temp_r3_2 = fn_80125C0C(M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x10), u32 *, 0x10), (u32) &sp44, (u32) &sp38, 0x71U);
                fn_8009145C(3U, temp_r3_2 + 0x80, 0U, temp_r3_2, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_17_rodata_C8, lbl_17_rodata_C0);
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_17_rodata_22C;
                fn_800CF3D0((u32) arg0, 0x71U, (u32) (arg0 + 0x40), (u32) &sp14, 1U, lbl_17_rodata_230);
            }
            if ((s32) (temp_r30 + 1) >= 0xC) {
                M2C_FIELD((M2C_FIELD(arg0, void **, 0x100) + M2C_FIELD(arg0, s32 *, 0x10C)), s8 *, 0x17E) = 7;
                M2C_FIELD(arg0, s32 *, 0x34) = 0;
            }
            M2C_FIELD((M2C_FIELD(arg0, void **, 0x100) + M2C_FIELD(arg0, s32 *, 0x10C)), s8 *, 0x18A) = (s8) (temp_r30 + 1);
        }
    }
}

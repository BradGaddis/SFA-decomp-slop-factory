#include "types.h"

__declspec(section ".data") extern const f32 lbl_12_rodata_A0C;
__declspec(section ".data") extern f32 lbl_12_rodata_A14;
__declspec(section ".data") extern f32 lbl_12_rodata_A38;
extern f32 lbl_80385B08;

void fn_12_16A24(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp10;
    f32 phi_f31;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    u32 temp_r0;
    u32 temp_r3;
    s32 spC;
    f32 phi_f3;
    f32 phi_f3_2;
    f32 phi_f3_3;

    if ((s32) M2C_FIELD(self, u8 *, 0xFE) == 1) {
        /* add `extern f32 fn_80070990(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_80070990((void *)0x604, (s32) (self + 0x40), (s32) &lbl_12_rodata_A14);
        temp_f0 = M2C_FIELD(self, f32 *, 0x1AC);
        *((s32 *) &phi_f31) = temp_f1;
        if (temp_f0 < temp_f1) {
            phi_f31 = temp_f0;
        }
        if (lbl_12_rodata_A0C == phi_f31) {
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
            return;
        }
        M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) | 2);
        fn_80019BE0();
        fn_80019A1C(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        if (lbl_12_rodata_A0C == M2C_FIELD(self, f32 *, 0xE8)) {
            fn_80019C50(self + 0x260);
            fn_80019808(NULL, self + 0x288, self + 0x270);
        } else {
            fn_8012427C((u32) (self + 0xE8), (u32) (self + 0x70), lbl_12_rodata_A0C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        }
        fn_800930D8(0x5D6, M2C_FIELD(self, void **, 0x150), (s32) (self + 0x40));
        temp_r3 = M2C_FIELD(self, u32 *, 0x2A4);
        if ((temp_r3 == 5U) || ((u32) (temp_r3 - 6) <= 2U) || (temp_r3 == 9U)) {
            if ((temp_r3 == 8U) || (temp_r3 == 9U)) {
                M2C_FIELD(self, f32 *, 0x22C) = (f32) -((lbl_12_rodata_A38 * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x22C));
                temp_f0_2 = M2C_FIELD(self, f32 *, 0x22C);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                phi_f3_3 = lbl_12_rodata_A0C;
                if (temp_f0_2 == lbl_12_rodata_A0C) {

                } else {
                    phi_f3_3 = temp_f0_2;
                }
                M2C_FIELD(self, f32 *, 0x22C) = phi_f3_3;
            } else if ((temp_r3 == 5U) && ((s32) M2C_FIELD(self, s32 *, 0x2B4) >= 0x50)) {
                M2C_FIELD(self, f32 *, 0x22C) = (f32) ((lbl_12_rodata_A38 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x22C));
                temp_f0_3 = M2C_FIELD(self, f32 *, 0x22C);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                phi_f3 = lbl_12_rodata_A14;
                if (temp_f0_3 == lbl_12_rodata_A14) {

                } else {
                    phi_f3 = temp_f0_3;
                }
                M2C_FIELD(self, f32 *, 0x22C) = phi_f3;
            } else {
                M2C_FIELD(self, f32 *, 0x22C) = (f32) ((lbl_12_rodata_A38 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x22C));
                temp_f0_4 = M2C_FIELD(self, f32 *, 0x22C);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                phi_f3_2 = lbl_12_rodata_A14;
                if (temp_f0_4 == lbl_12_rodata_A14) {

                } else {
                    phi_f3_2 = temp_f0_4;
                }
                M2C_FIELD(self, f32 *, 0x22C) = phi_f3_2;
            }
            M2C_FIELD(self, f32 *, 0x230) = fn_8003C180(3, (s32) &lbl_12_rodata_A0C, (s32) &lbl_12_rodata_A38, M2C_ERROR(/* Read from unset register $r6 */));
            fn_8015D1C4();
            fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
            fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
            sp8 = M2C_FIELD(self, s32 *, 0x90);
            spC = M2C_FIELD(self, s32 *, 0x94);
            sp10 = M2C_FIELD(self, s32 *, 0x98);
            fn_800FB880(&sp8);
            temp_r0 = M2C_FIELD(self, u32 *, 0x2A4);
            if ((temp_r0 == 3U) || (temp_r0 == 8U)) {
                fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
            }
            fn_801621B0(0x604, M2C_ERROR(/* Read from unset register $r4 */));
        }
        fn_80124254();
        fn_800198B8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
}

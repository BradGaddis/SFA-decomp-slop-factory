#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D80D0;
extern s32 lbl_80385B04;
extern void *lbl_80386328;
extern u32 lbl_80386338;
extern const f32 lbl_80389D40;
extern const f64 lbl_80389D48;

void fn_800FCD50(f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *var_r8;
    f64 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 var_ctr;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
        var_f1 = lbl_80389D48;
        var_r8 = &lbl_802D80D0;
        M2C_FIELD(lbl_80386328, s32 *, 0x15C) = (s32) (M2C_FIELD(lbl_80386328, s32 *, 0x15C) - (s32) (lbl_80389D40 * (f32) lbl_80385B04));
        var_ctr = 0x20;
        do {
            temp_r0 = M2C_FIELD(var_r8, s32 *, 0x18);
            if ((temp_r0 == 6) || (temp_r0 == 4) || (temp_r0 == 5)) {
                M2C_FIELD(var_r8, s32 *, 0x24) = 0x4000;
            }
            temp_r0_2 = M2C_FIELD(var_r8, s32 *, 0x40);
            temp_r8 = (unsigned char *)(var_r8 + 0x28);
            if ((temp_r0_2 == 6) || (temp_r0_2 == 4) || (temp_r0_2 == 5)) {
                M2C_FIELD(temp_r8, s32 *, 0x24) = 0x4000;
            }
            temp_r0_3 = M2C_FIELD(temp_r8, s32 *, 0x40);
            temp_r8_2 = temp_r8 + 0x28;
            if ((temp_r0_3 == 6) || (temp_r0_3 == 4) || (temp_r0_3 == 5)) {
                M2C_FIELD(temp_r8_2, s32 *, 0x24) = 0x4000;
            }
            temp_r0_4 = M2C_FIELD(temp_r8_2, s32 *, 0x40);
            temp_r8_3 = temp_r8_2 + 0x28;
            if ((temp_r0_4 == 6) || (temp_r0_4 == 4) || (temp_r0_4 == 5)) {
                M2C_FIELD(temp_r8_3, s32 *, 0x24) = 0x4000;
            }
            var_r8 = (int *)(temp_r8_3 + 0x28);
            var_ctr -= 1;
        } while (var_ctr != 0);
        if ((void *) lbl_80386328 != NULL) {
            var_f1 = M2C_BITWISE(f64, fn_800FEFBC(0U, 1U, (f32) var_f1, lbl_80389D40, farg2, farg3, farg4, farg5, farg6, farg7));
        }
        if ((u32) lbl_80386338 != 0U) {
            fn_800FD76C(0U, 1U, (f32) var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        }
    }
}

#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8018EE74();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern void *lbl_80301848;
__declspec(section ".data") extern M2C_UNK lbl_80301C48;
extern M2C_UNK (*lbl_80386B08)();
extern const f32 lbl_8038AFCC;
extern const f32 lbl_8038AFD8;
extern const f32 lbl_8038AFDC;
extern const f32 lbl_8038AFE0;
extern f32 lbl_8038AFE4;

void fn_8018B9E8(void) {
    M2C_UNK *var_r28;
    M2C_UNK *var_r30;
    M2C_UNK *var_r3;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 var_r4;
    s32 temp_r0_2;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r27;
    s32 var_r29;
    u8 temp_r0;
    void **var_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r5;

    var_r31 = &lbl_80301848;
    var_r29 = 0;
    var_r30 = &lbl_802FD048;
    do {
        temp_r3 = *var_r31;
        if (temp_r3 != NULL) {
            M2C_FIELD(var_r30, f32 *, 0x20) = (f32) ((M2C_FIELD(var_r30, f32 *, 0x1C) * M2C_FIELD(var_r30, f32 *, 4)) + M2C_FIELD(var_r30, f32 *, 0x20));
            temp_r0 = M2C_FIELD(var_r30, u8 *, 0);
            switch ((s32) temp_r0) {                /* irregular */
            case 0:
                fn_801488D8(temp_r3, 1);
                M2C_FIELD(var_r30, u8 *, 0) = 1U;
                break;
            case 1:
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(var_r30, f32 *, 0x20) == lbl_8038AFD8) {
                    M2C_FIELD(var_r30, u8 *, 0) = 2U;
                    M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0xC);
                }
            default:
block_21:
                var_r4 = (s16) (((M2C_FIELD(var_r30, f32 *, 0x20) * M2C_FIELD(var_r30, f32 *, 0x3C)) / lbl_8038AFE4) - lbl_8038AFCC);
                if (var_r4 > 0) {
                    var_r4 = 0;
                }
                if (var_r4 < -0x388) {
                    var_r4 = -0x388;
                }
                fn_80192BF0(*var_r31, (s32) var_r4);
                goto block_26;
            case 2:
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(var_r30, f32 *, 0x20) == (f32) M2C_FIELD(var_r30, s32 *, 0x18)) {
                    M2C_FIELD(var_r30, u8 *, 0) = 3U;
                    M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0x10);
                }
                goto block_21;
            case 3:
                temp_f2 = M2C_FIELD(var_r30, f32 *, 0x20);
                if ((temp_f2 < lbl_8038AFDC) || (temp_f2 > (f32) M2C_FIELD(var_r30, s32 *, 0x18))) {
                    M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) lbl_8038AFE0;
                    M2C_FIELD(var_r30, u8 *, 0) = 5U;
                    M2C_FIELD(var_r30, f32 *, 0x20) = (f32) lbl_8038AFE0;
                }
                goto block_21;
            case 4:
                temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0x20);
                if ((temp_f2_2 < lbl_8038AFDC) || (temp_f2_2 > (f32) M2C_FIELD(var_r30, s32 *, 0x18))) {
                    M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) lbl_8038AFE0;
                    M2C_FIELD(var_r30, u8 *, 0) = 5U;
                    M2C_FIELD(var_r30, f32 *, 0x20) = (f32) lbl_8038AFE0;
                }
                goto block_21;
            }
        } else {
block_26:
            temp_r3_2 = *var_r31;
            if ((temp_r3_2 != NULL) && ((u8) M2C_FIELD(var_r30, u8 *, 0) != 5) && ((u16) M2C_FIELD(temp_r3_2, u16 *, 0x146) == 0)) {
                M2C_FIELD(var_r30, u8 *, 0) = 4U;
                M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0x14);
            }
            if (((void *) *var_r31 != NULL) && ((u8) M2C_FIELD(var_r30, u8 *, 0) == 5)) {
                var_r27 = 0;
                var_r28 = &lbl_80301C48;
                do {
                    temp_r0_2 = M2C_FIELD(var_r28, s32 *, 0);
                    var_r3 = var_r28;
                    var_r26 = 0;
                    var_ctr = temp_r0_2;
                    if (temp_r0_2 > 0) {
loop_34:
                        if (var_r29 == (s32) M2C_FIELD(var_r3, s32 *, 8)) {
                            fn_8018CE8C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            temp_r5 = var_r28 + (var_r26 * 4);
                            M2C_FIELD(var_r28, s32 *, 4) = (s32) (M2C_FIELD(var_r28, s32 *, 4) - 1);
                            M2C_FIELD(temp_r5, s32 *, 8) = -1;
                            M2C_FIELD(temp_r5, s32 *, 0xF8) = -1;
                            fn_8018BDE8(var_r29);
                        } else {
                            var_r3 += 4;
                            var_r26 += 1;
                            var_ctr -= 1;
                            if (var_ctr != 0) {
                                goto loop_34;
                            }
                        }
                    }
                    var_r27 += 1;
                    var_r28 += 0x1E8;
                } while (var_r27 < 0x20);
            }
        }
        var_r29 += 1;
        var_r30 += 0x48;
        var_r31 += 4;
    } while (var_r29 < 0x100);
    fn_8018EE74();
    if (((M2C_UNK (*)()) lbl_80386B08) != NULL) {
        lbl_80386B08();
    }
    fn_80192D40();
    fn_8014CC3C();
}

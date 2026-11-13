#include "types.h"

__declspec(section ".data") extern f32 lbl_8025EB40;
__declspec(section ".data") extern f32 lbl_8025EB7C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A030;
extern const f32 lbl_8038A068;
extern const f32 lbl_8038A06C;
extern const f32 lbl_8038A070;

void fn_801098C8(u32 arg0) {
    f32 *var_r6;
    f32 *var_r6_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r7;
    s32 var_r7_2;
    u32 var_r29;
    u32 var_r31;
    u32 var_r5;
    u32 var_r5_2;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        var_r29 = 0;
        var_r31 = arg0;
        do {
            if ((s32) M2C_FIELD(var_r31, s32 *, 0x1E0) > -1) {
                temp_r0 = M2C_FIELD(var_r31, s32 *, 0x1E8);
                switch (temp_r0) {                  /* irregular */
                case 0:
                    fn_80109524(arg0, var_r29, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
                    M2C_FIELD(var_r31, s32 *, 0x1E8) = (s32) (M2C_FIELD(var_r31, s32 *, 0x1E8) + 1);
                    /* fallthrough */
                case 1:
                    M2C_FIELD(var_r31, f32 *, 0x1EC) = (f32) (M2C_FIELD(var_r31, f32 *, 0x1EC) + lbl_80385B08);
                    if (M2C_FIELD(var_r31, f32 *, 0x1EC) > lbl_8038A068) {
                        M2C_FIELD(var_r31, f32 *, 0x1EC) = (f32) lbl_8038A030;
                        M2C_FIELD(var_r31, s32 *, 0x1E8) = (s32) (M2C_FIELD(var_r31, s32 *, 0x1E8) + 1);
                    }
                    break;
                case 2:
                    var_r6 = &lbl_8025EB7C;
                    var_r5 = var_r31;
                    var_r7 = 0;
                    var_ctr = 5;
                    do {
                        M2C_FIELD(var_r5, f32 *, 0x1F4) = (f32) ((lbl_8038A06C * lbl_80385B00) + M2C_FIELD(var_r5, f32 *, 0x1F4));
                        temp_f1 = *var_r6;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (M2C_FIELD(var_r5, f32 *, 0x1F4) == temp_f1) {
                            M2C_FIELD(var_r5, f32 *, 0x1F4) = temp_f1;
                            M2C_FIELD(var_r31, u32 *, 0x1F0) = (u32) (M2C_FIELD(var_r31, u32 *, 0x1F0) | (1 << var_r7));
                        }
                        var_r5 += 4;
                        var_r6 += 4;
                        var_r7 += 1;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    if ((u32) M2C_FIELD(var_r31, u32 *, 0x1F0) == 0x1F) {
                        M2C_FIELD(var_r31, u32 *, 0x1F0) = 0U;
                        M2C_FIELD(var_r31, s32 *, 0x1E8) = (s32) (M2C_FIELD(var_r31, s32 *, 0x1E8) + 1);
                    }
                    break;
                case 3:
                    M2C_FIELD(var_r31, f32 *, 0x1EC) = (f32) (M2C_FIELD(var_r31, f32 *, 0x1EC) + lbl_80385B08);
                    if (M2C_FIELD(var_r31, f32 *, 0x1EC) > lbl_8038A070) {
                        M2C_FIELD(var_r31, f32 *, 0x1EC) = (f32) lbl_8038A030;
                        M2C_FIELD(var_r31, s32 *, 0x1E8) = (s32) (M2C_FIELD(var_r31, s32 *, 0x1E8) + 1);
                    }
                    break;
                case 4:
                    var_r6_2 = &lbl_8025EB40;
                    var_r5_2 = var_r31;
                    var_r7_2 = 0;
                    var_ctr_2 = 5;
                    do {
                        M2C_FIELD(var_r5_2, f32 *, 0x1F4) = (f32) -((lbl_8038A06C * lbl_80385B00) - M2C_FIELD(var_r5_2, f32 *, 0x1F4));
                        temp_f1_2 = *var_r6_2;
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(var_r5_2, f32 *, 0x1F4) == temp_f1_2) {
                            M2C_FIELD(var_r5_2, f32 *, 0x1F4) = temp_f1_2;
                            M2C_FIELD(var_r31, u32 *, 0x1F0) = (u32) (M2C_FIELD(var_r31, u32 *, 0x1F0) | (1 << var_r7_2));
                        }
                        var_r5_2 += 4;
                        var_r6_2 += 4;
                        var_r7_2 += 1;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                    if ((u32) M2C_FIELD(var_r31, u32 *, 0x1F0) == 0x1F) {
                        M2C_FIELD(var_r31, u32 *, 0x1F0) = 0U;
                        M2C_FIELD(var_r31, s32 *, 0x1E8) = 0;
                        M2C_FIELD(var_r31, s32 *, 0x1E0) = -1;
                        M2C_FIELD(var_r31, s32 *, 0x1E4) = -1;
                    }
                    break;
                }
            }
            var_r29 += 1;
            var_r31 += 0x50;
        } while ((s32) var_r29 < 3);
    }
}

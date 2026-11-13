#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 saved_reg_f28;

s32 fn_8006F160(M2C_UNK);                           /* extern */
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern const f32 lbl_8038A6F0;
extern f32 lbl_8038A6F4;
extern const f32 lbl_8038A6F8;
extern f32 lbl_8038A6FC;
extern const f32 lbl_8038A700;
extern const f32 lbl_8038A704;
extern const f32 lbl_8038A708;
extern f32 lbl_8038A70C;

u32 fn_8011B37C(u32 arg0) {
    M2C_UNK sp60;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    u32 sp1C;
    M2C_UNK sp30;
    f32 sp18;
    M2C_UNK sp10;
    f32 var_f2;
    f32 var_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r27;
    s8 var_r0;
    u8 var_r24;
    s8 var_r25;
    s8 var_r26;
    s8 var_r3_2;
    u32 temp_ret;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r0_3;
    void *temp_r30;
    void *temp_r3;
    void *temp_r3_2;
    u8 *var_r29;

    u32 saved_reg_lr;
    M2C_UNK sp40;
    u32 sp20;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    var_r29 = M2C_FIELD(arg0, void **, 0xC0);
    var_r3 = fn_8001DA20(0U, (u32) &sp60);
    var_r31 = arg0;
    var_r27 = 0;
    var_r26 = 0;
    var_r25 = 0;
    var_r24 = 0;
loop_48:
    if (var_r27 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
        temp_r0 = M2C_FIELD(var_r29, s32 *, 0xA8);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0x482:                                 /* switch 1 */
            if (((s32) (fn_8006F160(0x44) + 1) >= var_r26) && (fn_8006F028(0x44U, (u32) var_r26, (u32) &sp18, (u32) &sp10) >= 0) && (&sp50 != NULL)) {
                sp50 = sp18;
                sp54 = sp1C;
                sp58 = sp20;
            }
            if (M2C_FIELD(var_r29, u8 *, 0xB1) & 1) {
                var_f2 = lbl_8038A6F4;
                var_f3 = lbl_8038A6F0;
                M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((var_f3 * (var_f2 * lbl_80385B08)) + M2C_FIELD(arg0, f32 *, 0xD0));
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0xD0) == var_f2) {
                    M2C_FIELD(arg0, f32 *, 0xD0) = var_f2;
                    M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) & ~1);
                }
            } else {
                var_f3 = lbl_8038A6F8;
                var_f2 = lbl_8038A6F4 * lbl_80385B08;
                M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((var_f3 * var_f2) - M2C_FIELD(arg0, f32 *, 0xD0));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0xD0) == lbl_8038A6FC) {
                    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_8038A6FC;
                    M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) | 1);
                }
            }
            M2C_FIELD(var_r29, f32 *, 0x84) = (f32) (sp54 + M2C_FIELD(arg0, f32 *, 0xD0));
            temp_ret = fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(sp54, var_f2, var_f3, M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            var_r3 = temp_ret;
            if (M2C_BITWISE(f32, temp_ret) < lbl_8038A700) {
                if ((s32) M2C_FIELD(var_r31, s32 *, 0xD4) < 0) {
                    var_r3 = fn_800911D4(0x1DU, (u32) (var_r29 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A6DC, lbl_8038A6D8);
                    M2C_FIELD(var_r31, s32 *, 0xD4) = (s32) var_r3;
                }
            } else {
                var_r3 = (u32) M2C_FIELD(var_r31, s32 *, 0xD4);
                if ((s32) var_r3 >= 0) {
                    var_r3 = fn_80091020(var_r3, lbl_8038A6D8);
                    M2C_FIELD(var_r31, s32 *, 0xD4) = -1;
                }
            }
            var_r31 += 4;
            var_r26 += 1;
            break;
        case 0x484:                                 /* switch 1 */
            var_r3 = M2C_FIELD(var_r29, u32 *, 0x94);
            M2C_FIELD(var_r29, u32 *, 0x94) = (u32) (s32) -((lbl_8038A704 * lbl_80385B08) - (f32) var_r3);
            break;
        case 0x485:                                 /* switch 1 */
            temp_r0_2 = var_r25 >> 1;
            if (var_r24 == 0) {
                temp_r30 = (void *) (arg0 + (s8) temp_r0_2);
                temp_r0_3 = M2C_FIELD(temp_r30, u8 *, 0x16C);
                switch ((s8) temp_r0_3) {           /* switch 2; irregular */
                default:                            /* switch 2 */
                    if (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_8001DA20(0U, (u32) &sp30)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) < lbl_8038A708) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 0;
                    }
                    var_r3_2 = var_r0;
                    break;
                case 1:                             /* switch 2 */
                    if ((s32) *((u8 *) (arg0) + (((s8) temp_r0_2 * 4) + 0xEC)) == 0x4000) {
                        var_r3_2 = 0;
                        M2C_FIELD(temp_r30, u8 *, 0x16C) = 2U;
                    } else {
                        var_r3_2 = 1;
                    }
                    break;
                case 2:                             /* switch 2 */
                    if ((s32) *((u8 *) (arg0) + (((s8) temp_r0_2 * 4) + 0xEC)) == 0) {
                        var_r3_2 = 1;
                        M2C_FIELD(temp_r30, u8 *, 0x16C) = 1U;
                    } else {
                        var_r3_2 = 0;
                    }
                    break;
                }
                if (var_r3_2 != 0) {
                    temp_r3 = (void *) (arg0 + ((s8) temp_r0_2 * 4));
                    M2C_FIELD(temp_r3, s32 *, 0xEC) = (s32) ((lbl_8038A704 * lbl_80385B08 * M2C_FIELD(temp_r3, f32 *, 0x14C)) + (f32) M2C_FIELD(temp_r3, s32 *, 0xEC));
                    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xEC) >= 0x4000) {
                        M2C_FIELD(temp_r3, s32 *, 0xEC) = 0x4000;
                        if ((s8) M2C_FIELD(temp_r30, u8 *, 0x174) == 0) {
                            fn_8009145C(0x2BU, (u32) (var_r29 + 0x70), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A70C, lbl_8038A6D8);
                            M2C_FIELD(temp_r30, u8 *, 0x174) = 1U;
                        }
                    }
                } else {
                    temp_r3_2 = (void *) (arg0 + ((s8) temp_r0_2 * 4));
                    M2C_FIELD(temp_r3_2, s32 *, 0xEC) = (s32) -((lbl_8038A704 * lbl_80385B08 * M2C_FIELD(temp_r3_2, f32 *, 0x14C)) - (f32) M2C_FIELD(temp_r3_2, s32 *, 0xEC));
                    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xEC) <= 0) {
                        M2C_FIELD(temp_r3_2, s32 *, 0xEC) = 0;
                    }
                    M2C_FIELD(temp_r30, u8 *, 0x174) = 0U;
                }
            }
            var_r3 = ((s8) temp_r0_2 * 8) + (var_r24 * 4) + 0x10C;
            var_r24 ^= 1;
            var_r25 += 1;
            M2C_FIELD(var_r29, s32 *, 0x98) = (s32) (*((u8 *) (arg0) + var_r3) - *((u8 *) (arg0) + (((s8) temp_r0_2 * 4) + 0xEC)));
            break;
        }
        var_r27 += 1;
        var_r29 += 0xC0;
        goto loop_48;
    }
    return var_r3;
}

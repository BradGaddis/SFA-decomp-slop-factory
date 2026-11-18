#include "types.h"

extern f32 fn_8015EFD0(s16 arg0);
extern f32 fn_800119A0(void *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern const f32 lbl_80386D50;
extern const f32 lbl_80386D54;
extern f32 lbl_80386D58;
extern const f32 lbl_80386D5C;
extern const f32 lbl_80386D60;
extern const f32 lbl_80386D64;
extern const f32 lbl_80386D68;

u32 fn_80018068(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 var_f2;
    f32 var_f31;
    f32 var_f3;
    s32 temp_r27;
    s32 var_r30;
    u32 var_r29;
    void *var_r31;

    var_f3 = farg2;
    var_f2 = lbl_80386D50;
    var_r31 = M2C_FIELD(&lbl_802B2900, void **, 0);
    var_f31 = (var_f2 * -M2C_FIELD(lbl_80385190, f32 *, 0x8C)) / lbl_80386D54;
    if ((s32) lbl_80385194 >= 3) {
        var_f31 *= lbl_80386D58;
    }
    var_r29 = arg0;
    var_r30 = 0;
    temp_r27 = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
loop_25:
    if (var_r30 < temp_r27) {
        if (((u8) M2C_FIELD(var_r31, u8 *, 4) == 5) && (var_r31 != NULL) && ((s8) M2C_FIELD(var_r31, u8 *, 0x1FA) != (s32) arg0) && ((s8) M2C_FIELD(var_r31, u8 *, 0x1FE) != 0)) {
            sp8 = M2C_FIELD(var_r31, f32 *, 0x13C);
            temp_f1 = M2C_FIELD(var_r31, f32 *, 0x140);
            spC = temp_f1;
            temp_f1_2 = M2C_FIELD(var_r31, f32 *, 0x144);
            sp10 = temp_f1_2;
            spC = temp_f1 + lbl_80386D5C;
            /* add `extern f32 fn_800119A0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f30 = fn_800119A0(&sp8, lbl_80385190, lbl_80385190 + 0xC, (s32) M2C_FIELD(lbl_80385190, s16 *, 0x12), (s32) M2C_FIELD(lbl_80385190, s16 *, 0x14), temp_f1_2, var_f2, var_f3);
            temp_f5 = lbl_80386D5C / fn_8015EFD0((s16) M2C_FIELD(lbl_80385190, s16 *, 0x14) >> 1);
            var_f3 = sp10;
            var_f2 = lbl_80386D60;
            temp_f6 = var_f2 * M2C_FIELD(lbl_80385190, f32 *, 0x20);
            if (var_f3 > var_f31) {
                if (lbl_80386D64 == var_f3) {
                    var_f31 = lbl_80386D64;
                    var_r29 = (u32) (s8) M2C_FIELD(var_r31, u8 *, 0x1FA);
                } else if ((var_f3 < lbl_80386D64) && (var_f3 > var_f31)) {
                    temp_f5_2 = temp_f5 * temp_f30;
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if ((sp8 + temp_f5_2) == lbl_80386D68) {
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if ((sp8 - temp_f5_2) == var_f2) {
                            var_f2 = spC;
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if ((var_f2 + temp_f5_2) == -temp_f6) {
                                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                if ((var_f2 - temp_f5_2) == temp_f6) {
                                    var_f31 = var_f3;
                                    var_r29 = (u32) (s8) M2C_FIELD(var_r31, u8 *, 0x1FA);
                                }
                            }
                        }
                    }
                } else if (var_f3 > lbl_80386D64) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f3 == lbl_80386D5C) {
                        var_f2 = sp8;
                        temp_f5_3 = temp_f5 * -temp_f30;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if ((var_f2 + temp_f5_3) == lbl_80386D68) {
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if ((var_f2 - temp_f5_3) == lbl_80386D60) {
                                var_f2 = spC;
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if ((var_f2 + temp_f5_3) == -temp_f6) {
                                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                    if ((var_f2 - temp_f5_3) == temp_f6) {
                                        var_f31 = var_f3;
                                        var_r29 = (u32) (s8) M2C_FIELD(var_r31, u8 *, 0x1FA);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r31 = M2C_FIELD(var_r31, void **, 0x18);
        var_r30 += 1;
        goto loop_25;
    }
    M2C_FIELD(lbl_80385190, s16 *, 0xB8) = (s16) arg0;
    M2C_FIELD(lbl_80385190, s16 *, 0xBA) = (s16) var_r29;
    return (u32) lbl_80385190;
}

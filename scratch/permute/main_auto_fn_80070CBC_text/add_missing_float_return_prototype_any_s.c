#include "types.h"
extern u32 sp20;
extern u32 sp2C;
extern u32 sp28;

M2C_UNK fn_80014854(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A3D0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern void *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;

void fn_80070CBC(u32 arg0, u32 arg1) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    M2C_UNK sp30;
    f32 sp24;
    M2C_UNK sp14;
    f32 sp10;
    f32 sp8;
    f32 spC;
    M2C_UNK (*temp_r12)(M2C_UNK, u32);
    M2C_UNK (*temp_r12_2)(M2C_UNK, u32);
    M2C_UNK (*temp_r12_3)(M2C_UNK, u32);
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    s32 temp_r30;
    s16 var_r30;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r5;
    s32 var_r6;
    void *temp_r31;
    u32 temp_ret;
    s32 var_r7;
    void *temp_r5;

    if ((void *) lbl_80385DD0 != NULL) {
        lbl_80385E2C &= ~0x340;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 8) {
            var_r6 = 2;
            var_r5 = 4;
        } else {
            var_r6 = 1;
            var_r5 = 3;
        }
        var_r0 = 0x200;
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) <= var_r6) {
            var_r0 = 0x100;
        }
        *((s32 *) &var_r7) = var_r0;
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= var_r5) {
            var_r7 = var_r0 | 0x40;
        }
        lbl_80385E2C |= var_r7;
        switch ((s32) arg0) {                       /* irregular */
        case 1:
            temp_r30 = M2C_FIELD(lbl_80385DD0, s32 *, 0);
            fn_8008AD70((s32) M2C_FIELD(lbl_80385DD0, void **, 0x1C));
            temp_r4 = arg1 * 8;
            if (!(M2C_FIELD((temp_r30 + temp_r4), s16 *, 6) & 0x80)) {
                if ((void *) lbl_80385DD0 != NULL) {
                    temp_r31 = (void *)(M2C_FIELD(lbl_80385DD0, s32 *, 0) + temp_r4);
                    fn_80014854(&sp30);
                    if (!(M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C)) {
                        if ((s16) M2C_FIELD(temp_r31, s16 *, 4) != 1) {
                            sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                            sp58 = lbl_80387DEC;
                            sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                        } else {
                            sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                            sp58 = M2C_FIELD(lbl_80385190, f32 *, 4);
                            sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                        }
                        var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
loop_33:
                        if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
                            /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_ret = fn_80160E14((u32) var_r30, -1U, (u32) &sp14);
                            if (temp_ret != 0) {
                                fn_80013454(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                                temp_r5 = lbl_80385190 + 0x2C;
                                sp8 = sp24 - M2C_FIELD(temp_r5, f32 *, 0x24);
                                spC = sp28 - M2C_FIELD(temp_r5, f32 *, 0x28);
                                sp10 = sp2C - M2C_FIELD(temp_r5, f32 *, 0x2C);
                                fn_80013160(&sp8, &sp8, temp_r5);
                                if (sp10 > sp20) {
                                    var_r0_2 = 0;
                                } else {
                                    temp_f1 = fabs(sp10);
                                    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                                    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                                    if (((f32) ((f64) temp_f3 * fabs(sp8)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp20)) || ((f32) ((f64) temp_f3 * fabs(spC)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp20))) {
                                        var_r0_2 = 0;
                                    } else {
                                        var_r0_2 = 1;
                                    }
                                }
                                if (var_r0_2 != 0) {
                                    fn_8016106C((s32) var_r30, 3);
                                    fn_80016D70((s32) var_r30, (s32) &sp30, M2C_ERROR(/* Read from unset register $r5 */));
                                }
                            }
                            if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                                fn_80177604();
                                fn_801775E4();
                            }
                            var_r30 += 1;
                            goto loop_33;
                        }
                    }
                }
            } else {
                temp_r12 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
                if (temp_r12 != NULL) {
                    temp_r12(1, arg1);
                }
            }
            fn_8008ABB4();
            return;
        case 2:
            if (!(M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 4) + (arg1 * 0x18)), s16 *, 6) & 0x80)) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            temp_r12_2 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
            if (temp_r12_2 != NULL) {
                temp_r12_2(2, arg1);
                return;
            }
            break;
        case 3:
            if (!(M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg1 * 0x30)), s16 *, 8) & 0x80)) {
                fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
                return;
            }
            temp_r12_3 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
            if (temp_r12_3 != NULL) {
                temp_r12_3(3, arg1);
            }
            break;
        }
    }
}

#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802BD0EC;
extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;
extern u32 (*lbl_80385E40)(u32, u32, u32, f32, f32);
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387ED4;
extern f32 lbl_80387ED8;

extern M2C_UNK fn_8006DFFC;
u32 fn_8006A884(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK sp10;
    f32 temp_f3;
    u32 var_r3;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    var_r3 = arg0;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    if ((s32) var_r3 != 2) {
        if ((s32) var_r3 < 2) {
            return var_r3;
        }
        if ((s32) var_r3 < 4) {
            if ((s32) arg1 < 0x18) {
                if ((s32) arg1 != 0x15) {
                    if ((s32) arg1 < 0x15) {
                        if ((s32) arg1 < 0x14) {
                            goto block_13;
                        }
                        /* add `extern f32 fn_8006E888(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        var_r3 = fn_8006E888(arg1, 0x3BEU, 0x3BFU, 0U);
                        /* Duplicate return node #16. Try simplifying control flow for better match */
                        return var_r3;
                    }
                    temp_f3 = __fres(lbl_80387ED4);
                    lbl_80385E78 = lbl_80387ED8;
                    lbl_80385E40 = (unsigned int (*)(unsigned int, unsigned int, unsigned int, float, float)) (fn_8006DFFC);
                    lbl_80385E74 = lbl_80387DEC;
                    lbl_80385E70 = lbl_80387DEC;
                    lbl_80385E6E = 0x5000;
                    lbl_80385E6C = (s16) ((f32) lbl_80385DE4 * temp_f3);
                    return fn_8006F414(lbl_80385DCC, arg1, (u32) &lbl_802BD0EC, lbl_80387DE8, lbl_80387DEC);
                }
                goto block_13;
            }
            if (((s32) arg1 >= 0x24) || ((s32) arg1 < 0x21)) {
block_13:
                return fn_8006F414(lbl_80385DCC, arg1, (u32) &lbl_802BD0EC, lbl_80387DE8, farg1);
            }
            /* Duplicate return node #16. Try simplifying control flow for better match */
            return var_r3;
        }
        return var_r3;
    }
    fn_80011CCC(&sp10, &lbl_802BD0EC);
    return fn_8007017C(lbl_80385DCC, arg1, (u32) &sp10, lbl_80387DE8);
}

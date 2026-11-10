#include "types.h"

s32 fn_80200018();
s32 fn_80200020(M2C_UNK *, s32);
void * fn_801EEBA4(M2C_UNK *);
void CircleBufferReadBytes(void *, void *, s32);
void CircleBufferWriteBytes(void *, void *, s32);
void MWTRACE(u32, ...);
extern s32 lbl_80386BB0;
extern u8 lbl_8021C70C[];
extern u8 lbl_8021C734[];
__declspec(section ".data") extern M2C_UNK lbl_80384780;

s32 ddh_cc_read(s32 arg0, s32 arg1) {
    u8 sp8[0x800];
    s32 temp_r3;
    s32 var_r29;

    var_r29 = 0;
    if (lbl_80386BB0 == 0) {
        return -0x2711;
    }
    MWTRACE(1U, lbl_8021C70C, arg1, arg1);
    while ((u32) fn_801EEBA4(&lbl_80384780) < (u32) arg1) {
        var_r29 = 0;
        temp_r3 = fn_80200018();
        if (temp_r3 != 0) {
            var_r29 = fn_80200020((M2C_UNK *) sp8, temp_r3);
            if (var_r29 == 0) {
                CircleBufferWriteBytes(&lbl_80384780, sp8, temp_r3);
            }
        }
    }
    if ((u32) var_r29 == 0U) {
        CircleBufferReadBytes(&lbl_80384780, (void *) arg0, arg1);
    } else {
        MWTRACE(8U, lbl_8021C734, var_r29);
    }
    return var_r29;
}

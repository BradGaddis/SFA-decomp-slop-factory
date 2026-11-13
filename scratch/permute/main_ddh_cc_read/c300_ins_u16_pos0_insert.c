#include "types.h"

extern s32 fn_80200018(void);
extern s32 fn_80200020(void);
extern void * fn_801EEBA4(void *);
extern void CircleBufferReadBytes(u32, u32, u32);
extern void CircleBufferWriteBytes(void *, u8 *, u32);
extern void MWTRACE(u32, ...);
extern s32 lbl_80386BB0;
extern u8 lbl_8021C70C[];
extern u8 lbl_8021C734[];
extern u8 lbl_80384780[];

s32 ddh_cc_read(s32 arg0, s32 arg1) {
    u16 s0;
    u8 sp8;
    s32 var_r29;
    s32 temp_r3;
    void *temp_ret;

    var_r29 = 0;
    if ((s32) lbl_80386BB0 == 0) {
        return -0x2711;
    }
    MWTRACE(1U, lbl_8021C70C, arg1, arg1);
loop_6:
    temp_ret = fn_801EEBA4(lbl_80384780);
    if ((u32) temp_ret < (u32) (unsigned int) arg1) {
        var_r29 = 0;
        temp_r3 = fn_80200018();
        if (temp_r3 != 0) {
            var_r29 = fn_80200020();
            if (var_r29 == 0) {
                CircleBufferWriteBytes(lbl_80384780, &sp8, (u32) temp_r3);
            }
        }
        goto loop_6;
    }
    if ((u32) var_r29 == 0U) {
        CircleBufferReadBytes((u32) lbl_80384780, (u32) arg0, (u32) arg1);
    } else {
        MWTRACE(8U, lbl_8021C734, var_r29);
    }
    return var_r29;
}

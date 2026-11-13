#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021C7EC;
__declspec(section ".data") extern M2C_UNK lbl_8021C814;
__declspec(section ".data") extern M2C_UNK lbl_80384CA0;
extern s32 lbl_80386BB8;

u32 gdev_cc_read(u32 arg0, u32 arg1) {
    u16 s0;
    M2C_UNK sp8;
    s32 temp_r3;
    s32 var_r28;

    var_r28 = 0;
    if ((s32) lbl_80386BB8 == 0) {
        return -0x2711U;
    }
    MWTRACE(1, (s32) &lbl_8021C7EC);
loop_6:
    if (fn_801EEBA4(&lbl_80384CA0) < arg1) {
        var_r28 = 0;
        temp_r3 = DBQueryData();
        if (temp_r3 != 0) {
            var_r28 = DBRead(&sp8, (s32) arg1);
            if (var_r28 == 0) {
                CircleBufferWriteBytes(&lbl_80384CA0, &sp8, temp_r3);
            }
        }
        goto loop_6;
    }
    if ((u32) var_r28 == 0U) {
        CircleBufferReadBytes((s32) &lbl_80384CA0, (s32) arg0, (s32) arg1);
    } else {
        MWTRACE(8, (s32) &lbl_8021C814);
    }
    return (u32) var_r28;
}

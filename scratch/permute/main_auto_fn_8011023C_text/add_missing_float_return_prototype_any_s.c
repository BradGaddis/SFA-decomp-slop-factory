#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_803863F8;
extern s32 lbl_803863FC;

u32 fn_8011023C(u32 arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r30;
    s32 var_r25;
    s32 var_r26;
    s32 var_r27;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;
    u8 *temp_r24;

    var_r3 = arg0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 6U) {
        goto block_3;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        goto block_11;
    }
    return fn_8003CE84((u32) &lbl_802B2900, arg0);
block_3:
    if ((s32) lbl_803863FC == 0) {
        goto block_11;
    }
    var_r28 = var_r3;
    var_r26 = 0;
    var_r27 = 0;
    goto loop_9;
block_5:
    temp_r30 = fn_8010E49C(M2C_FIELD(var_r28, s32 *, 0x54));
    var_r3 = fn_8010E420(M2C_FIELD(var_r28, s32 *, 0x54));
    var_r29 = var_r3;
    var_r25 = 0;
    temp_r24 = (unsigned char *) (lbl_803863F8 + (var_r27 + 0x40));
    goto loop_7;
block_6:
    sp8 = M2C_FIELD(var_r29, s32 *, 0);
    spC = (s32) M2C_FIELD(var_r29, s16 *, 0x16);
    sp10 = M2C_FIELD(temp_r24, s32 *, 4);
    /* add `extern f32 fn_80110844(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80110844(arg0, M2C_FIELD(temp_r24, u32 *, 0), (u32) M2C_FIELD(var_r29, s16 *, 0x14), (u32) M2C_FIELD(temp_r24, u8 *, 8), M2C_FIELD(temp_r24, u32 *, 0x14), temp_r24 + 0x18, temp_r24 + 0x30, var_r29 + 8, M2C_FIELD(temp_r24, f32 *, 0x10), M2C_FIELD(var_r29, f32 *, 4));
    var_r29 += 0x18;
    var_r25 += 1;
loop_7:
    if ((var_r25 < temp_r30) != 0) {
        goto block_6;
    }
    var_r28 += 0x40;
    var_r27 += 0x40;
    var_r26 += 1;
loop_9:
    if (var_r26 < (s32) lbl_803863FC) {
        goto block_5;
    }
    lbl_803863FC = 0;
block_11:
    return var_r3;
}

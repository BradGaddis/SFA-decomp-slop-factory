#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80296F80;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 (*lbl_80386B84)(void *, s32, s32);
extern volatile s32 lbl_80386B88;

u32 fn_80196C84(u32 arg0, u32 arg1) {
    u16 s0;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    u32 temp_r30;
    u8 *temp_r31;
    u32 var_r3;
    u32 b0;

    var_r3 = arg0;
    *((s32 *) &temp_r30) = var_r3;
  temp_r31 = (u8 *)&lbl_80336E20 + temp_r5_2;
     temp_r5_2 = temp_r30 * 0xA040;
    M2C_FIELD(temp_r31, s8 *, 0xC) = 0;
    if ((s32) arg1 == 0) {
        goto block_2;
    }
    goto block_4;
block_2:
    M2C_FIELD(temp_r31, s8 *, 0xA) = 1;
    M2C_FIELD(temp_r31, s8 *, 8) = 0;
    M2C_FIELD(temp_r31, s8 *, 9) = 0;
    M2C_FIELD(temp_r31, s8 *, 7) = 0;
    fn_8014FAAC(var_r3, (u32) (temp_r31 + 0x28), (u32) (temp_r31 + 0x2C));
    /* add `extern f32 fn_801551DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801551DC(temp_r30, (u32) (temp_r31 + 0x18));
    if (((u32 (*)(void *, s32, s32)) lbl_80386B84) == NULL) {
        goto block_10;
    }
    temp_r5 = temp_r30 * 8;
    return lbl_80386B84((u8 *)&lbl_80296F80 + temp_r5, lbl_80386B88, temp_r5);
block_4:
    if ((s32) arg1 != -6) {
        goto block_6;
    }
    M2C_FIELD(temp_r31, s8 *, 8) = 1;
block_6:
    if ((s32) arg1 != -5) {
        goto block_8;
    }
    var_r3 = (u32) ((u8 *)&lbl_80336E20 + temp_r5_2);
    M2C_FIELD(var_r3, s8 *, 7) = 1;
block_8:
    if (((u32 (*)(void *, s32, s32)) lbl_80386B84) == NULL) {
        goto block_10;
    }
    temp_r5_3 = temp_r30 * 8;
    var_r3 = lbl_80386B84((u8 *)&lbl_80296F80 + temp_r5_3, lbl_80386B88, temp_r5_3);
block_10:
    return var_r3;
}

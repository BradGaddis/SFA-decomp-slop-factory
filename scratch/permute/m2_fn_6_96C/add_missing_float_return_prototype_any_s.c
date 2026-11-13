#include "types.h"

extern u32 fn_8009F84C();                               /* extern */
extern void *lbl_6_bss_260;

s32 fn_6_96C(s32 arg0) {
    M2C_UNK sp8;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r3;
    s32 var_r20;
    s32 var_r27;
    s32 var_r28;
    s32 var_r31;
    u32 temp_r25;
    u32 temp_r26;
    u32 var_r20_2;
    u32 var_r21;
    void *temp_r24;
    u8 *temp_r29;
    u8 *temp_r30;

    u8 *sp40;
    var_r27 = 0;
    fn_8001A598(arg0, &sp8);
    if ((u32) sp40 != 3) {
        goto block_16;
    }
    if (arg0 == 1) {
        goto block_17;
    }
    if (arg0 >= 1) {
        goto block_17;
    }
    if (arg0 >= 0) {
        goto block_5;
    }
    goto block_17;
block_5:
    var_r31 = 0;
    temp_r30 = lbl_6_bss_260;
    var_r28 = 0;
    M2C_FIELD(temp_r30, s32 *, 0x12C) = 0x10010000;
    temp_r29 = temp_r30 + 0x1D8;
    M2C_FIELD(temp_r30, s32 *, 0x130) = 0x10020000;
loop_6:
    fn_8009F818(M2C_FIELD(temp_r30, s32 *, 0x48), var_r31);
    temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x48);
    if (var_r31 != 0) {
        goto block_8;
    }
    fn_8009F818(temp_r3, 0);
    fn_8017AF20(((s32)0), 0U, 0U, 0xFAU);
    goto block_14;
block_8:
    temp_r24 = temp_r29 + var_r28;
    fn_8009F818(temp_r3, var_r31);
    fn_8009F818(((s32)0), 0);
    temp_r22 = ((s32)0);
    fn_8009F818(((s32)0), 1);
    temp_r23 = ((s32)0);
    temp_r25 = fn_8009F84C(temp_r22);
    /* add `extern f32 fn_8009F84C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r26 = fn_8009F84C(temp_r23);
    var_r21 = 0U;
    M2C_FIELD(temp_r24, u32 *, 8) = fn_8015FFD4(temp_r25 * 4);
    var_r20 = 0;
    goto loop_10;
block_9:
    *(M2C_FIELD(temp_r24, u8 ***, 8) + var_r20) = (unsigned char *) (M2C_FIELD(temp_r30, u32 *, 0x12C));
    fn_8009F818(temp_r22, (s32) var_r21);
    fn_8017AF20(((s32)0), M2C_FIELD(temp_r30, u32 *, 0x12C), 1U, 0xFAU);
    var_r20 += 4;
    var_r21 += 1;
    M2C_FIELD(temp_r30, u32 *, 0x12C) = (u32) (M2C_FIELD(temp_r30, u32 *, 0x12C) + 1);
loop_10:
    if (var_r21 < temp_r25) {
        goto block_9;
    }
    var_r20_2 = 0U;
    goto loop_13;
block_12:
    fn_8009F818(temp_r23, (s32) var_r20_2);
    fn_8017AF20(((s32)0), M2C_FIELD(temp_r30, u32 *, 0x130), 1U, 0xFAU);
    var_r20_2 += 1;
    M2C_FIELD(temp_r30, u32 *, 0x130) = (u32) (M2C_FIELD(temp_r30, u32 *, 0x130) + 1);
loop_13:
    if (var_r20_2 < temp_r26) {
        goto block_12;
    }
block_14:
    var_r31 += 1;
    var_r28 += 0x14;
    if (var_r31 < 0xA) {
        goto loop_6;
    }
    goto block_17;
block_16:
    var_r27 = -1;
block_17:
    return var_r27;
}

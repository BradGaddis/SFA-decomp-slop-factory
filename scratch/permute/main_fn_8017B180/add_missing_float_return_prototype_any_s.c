#include "types.h"

extern s32 lbl_80386AA0;
extern volatile s32 lbl_80386AA4;
extern s32 lbl_80386AA8;

u32 fn_8017B180(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 __attribute__((aligned(16))) s0;
    s32 temp_r0;
    s32 __attribute__((aligned(16))) temp_r0_2;
    s32 __attribute__((aligned(16))) temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r24;
    s32 var_r27;
    s32 var_r3;
    u32 temp_r3_3;
    u8 *var_r26;
    u32 var_r25;
    u32 var_r3_2;
    u32 var_r28;

    var_r25 = arg1;
    temp_r3 = fn_8017C534((void *) arg0);
    if (temp_r3 >= 1) {
        goto block_2;
    }
    return -2U;
block_2:
  var_ctr = 2;
     var_r3 = 0;
loop_3:
    if ((u8) M2C_FIELD(arg0 + (var_r3 + 0x10), M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_2 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_3 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0_3, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_4 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(temp_r0_4 + arg0, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_5 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0_5, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_6 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0_6, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    temp_r0_7 = var_r3 + 0x11;
    var_r3 += 1;
    if ((u8) M2C_FIELD(arg0 + temp_r0_7, M2C_UNK *, 0) != 0) {
        goto block_12;
    }
    var_r3 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_3;
    }
block_12:
    var_r0 = 0x10;
    if (!(0x10 <= var_r3)) {
        goto block_14;
    }
    var_r0 = 0x20;
block_14:
    var_r26 = (unsigned char *) (var_r0 + arg0);
    var_r27 = 0;
    goto loop_33;
block_15:
    if ((u32) (arg2 & 1) == 0) {
        goto block_17;
    }
    var_r3_2 = var_r25;
    var_r25 += 1;
    goto block_19;
block_17:
    /* add `extern f32 fn_8017C798(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_2 = fn_8017C798(var_r26);
    if ((s32) var_r3_2 >= 0) {
        goto block_19;
    }
    return -3U;
block_19:
    var_r28 = var_r3_2;
    if (!(var_r3_2 < 0x10000000U)) {
        goto block_21;
    }
    var_r28 = var_r3_2 + lbl_80386AA0;
block_21:
    fn_8017CBF0(arg3, var_r28);
    var_r24 = 0;
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x11) == 0) {
        goto block_26;
    }
    temp_r3_2 = fn_8017DB2C(lbl_80386AA4, (s32) var_r28, (s32) var_r26);
    var_r24 = temp_r3_2;
    if (var_r24 != 0) {
        goto block_24;
    }
    return -1U;
block_24:
    if ((u32) M2C_FIELD(var_r24, s16 *, 0x20) != 1U) {
        goto block_26;
    }
    M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0), M2C_UNK (**)(void *), 0x10)(var_r26 + M2C_FIELD(var_r26, u16 *, 0xC));
    DCFlushRange(M2C_FIELD(var_r24, void **, 0x1C), M2C_FIELD(var_r26, s32 *, 8));
block_26:
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x12) == 0) {
        goto block_32;
    }
    temp_r3_3 = fn_8017DF78(lbl_80386AA4, (s32) var_r28, (s32) var_r26);
    if (temp_r3_3 != 0) {
        goto block_29;
    }
    return -1U;
block_29:
    if ((u32) M2C_FIELD(temp_r3_3, s16 *, 0x20) != 1U) {
        goto block_32;
    }
    M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0), M2C_UNK (**)(void *), 0x10)(var_r26 + (M2C_FIELD(var_r26, u16 *, 0xC) + M2C_FIELD(var_r26, s32 *, 8)));
    DCFlushRange(M2C_FIELD(temp_r3_3, void **, 0x1C), M2C_FIELD(var_r26, s32 *, 4));
    if ((u32) var_r24 == 0U) {
        goto block_32;
    }
    fn_8017E0C0((u32) lbl_80386AA4, var_r28, var_r28);
block_32:
    var_r27 += 1;
    var_r26 += M2C_FIELD(var_r26, s32 *, 0);
loop_33:
    if (var_r27 < temp_r3) {
        goto block_15;
    }
    lbl_80386AA8 = 1;
    return (u32) var_r27;
}

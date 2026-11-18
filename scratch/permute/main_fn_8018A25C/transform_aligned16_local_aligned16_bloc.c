#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_8014BC44();                              /* extern */
extern s32 fn_80190FE0();                                  /* extern */
extern M2C_UNK fn_80191A6C();                              /* extern */
extern void fn_8018B9E8();
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern const f32 lbl_8038AFA0;

void fn_8018A25C(u32 arg0, u32 arg1) {
    M2C_UNK *var_r3;
    s32 temp_r3;
    s32 __attribute__((aligned(16))) var_ctr;
    u8 *temp_r7;
    s32 __attribute__((aligned(16))) var_r9;
    s32 __attribute__((aligned(16))) var_r9_2;
    s32 var_ctr_2;
    u8 *var_r3_2;
    u8 *var_r4;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r6_2;

    /* add `extern f32 fn_80190A74(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80190A74(arg1);
    if (temp_r3 == 0) {
        goto block_2;
    }
    return;
block_2:
    fn_80189B88(temp_r3);
    if ((s32) ((s32)0) == 0) {
        goto __attribute__((aligned(16))) block_4;
    }
    return;
block_4:
    fn_80143B14(0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_80145F34();
    fn_80191A6C();
    fn_8014BC44();
    fn_801476EC((s32) &fn_8018B9E8);
    if (fn_80190FE0() == 0) {
        goto block_6;
    }
    return;
block_6:
    var_r3 = &lbl_802FD048;
    var_r4 = (u8 *)&lbl_802FD048 + 0x4800;
    var_ctr = 0x10;
loop_7:
    M2C_FIELD(var_r3, f32 *, 0x24) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0) = 0;
    M2C_FIELD(var_r3, f32 *, 0x6C) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    M2C_FIELD(var_r3, f32 *, 0xB4) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 8) = 0;
    M2C_FIELD(var_r3, f32 *, 0xFC) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
    M2C_FIELD(var_r3, f32 *, 0x144) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x10) = 0;
    M2C_FIELD(var_r3, f32 *, 0x18C) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x14) = 0;
    M2C_FIELD(var_r3, f32 *, 0x1D4) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x18) = 0;
    M2C_FIELD(var_r3, f32 *, 0x21C) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r3, f32 *, 0x264) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x20) = 0;
    M2C_FIELD(var_r3, f32 *, 0x2AC) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x24) = 0;
    M2C_FIELD(var_r3, f32 *, 0x2F4) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x28) = 0;
    M2C_FIELD(var_r3, f32 *, 0x33C) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x2C) = 0;
    M2C_FIELD(var_r3, f32 *, 0x384) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x30) = 0;
    M2C_FIELD(var_r3, f32 *, 0x3CC) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x34) = 0;
    M2C_FIELD(var_r3, f32 *, 0x414) = (f32) lbl_8038AFA0;
    M2C_FIELD(var_r4, s32 *, 0x38) = 0;
    M2C_FIELD(var_r3, f32 *, 0x45C) = (f32) lbl_8038AFA0;
    var_r3 += 0x480;
    M2C_FIELD(var_r4, s32 *, 0x3C) = 0;
    var_r4 += 0x40;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_7;
    }
    var_r3_2 = (unsigned char *) (fn_80190A64());
    var_r7 = (u8 *)&lbl_802FD048 + 0x4C00;
    var_ctr_2 = 0x10;
loop_9:
    if ((u32) M2C_FIELD(var_r3_2, u32 *, 0) == 0U) {
        goto block_13;
    }
    var_r6 = var_r7;
    var_r9 = 0;
    M2C_FIELD(var_r7, s32 *, 0) = (s32) M2C_FIELD(var_r3_2, s32 *, 4);
    M2C_FIELD(var_r7, s32 *, 4) = 0;
    goto loop_12;
block_11:
    M2C_FIELD(var_r6, s32 *, 8) = -1;
    var_r9 += 1;
    M2C_FIELD(var_r6, s32 *, 0xF8) = -1;
    var_r6 += 4;
loop_12:
    if (var_r9 < (s32) M2C_FIELD(var_r7, s32 *, 0)) {
        goto block_11;
    }
block_13:
    temp_r7 = var_r7 + 0x1E8;
    if ((u32) M2C_FIELD(var_r3_2, u32 *, 8) == 0U) {
        goto block_17;
    }
    var_r6_2 = temp_r7;
    var_r9_2 = 0;
    M2C_FIELD(var_r7, s32 *, 0x1E8) = (s32) M2C_FIELD(var_r3_2, s32 *, 0xC);
    M2C_FIELD(temp_r7, s32 *, 4) = 0;
    goto loop_16;
block_15:
    M2C_FIELD(var_r6_2, s32 *, 8) = -1;
    var_r9_2 += 1;
    M2C_FIELD(var_r6_2, s32 *, 0xF8) = -1;
    var_r6_2 += 4;
loop_16:
    if (var_r9_2 < (s32) M2C_FIELD(var_r7, s32 *, 0x1E8)) {
        goto block_15;
    }
block_17:
    var_r3_2 += 0x10;
    var_r7 = temp_r7 + 0x1E8;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_9;
    }
    fn_8018D714(arg0);
    fn_8019407C(0x10U);
    return;
}

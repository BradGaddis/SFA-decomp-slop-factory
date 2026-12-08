#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025FDAC;
extern f32 lbl_8038A6D8;
extern f32 lbl_8038A750;
extern f32 lbl_8038A754;

void fn_8011C498(u32 arg0) {
    M2C_UNK *var_r28;
    f32 temp_f28;
    f32 __attribute__((aligned(16))) temp_f30;
    s32 __attribute__((aligned(16))) temp_r31;
    s32 __attribute__((aligned(16))) temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r27;
    u32 temp_r3_4;

    temp_r31 = arg0 + 0x40;
    if (lbl_8038A6D8 != fn_80070990(M2C_FIELD(arg0, void **, 0xA8), temp_r31)) {
        goto block_2;
    }
    M2C_FIELD(arg0, s8 *, 0xE2) = 0;
    return;
block_2:
    M2C_FIELD(arg0, s8 *, 0xE2) = 1;
    fn_8015D214(temp_r31);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    fn_80019C50(arg0 + 0x1D0);
    fn_80019808(NULL, arg0 + 0x1F8, arg0 + 0x1E0);
    fn_80019898();
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xD0);
    if (temp_r3 == 0) {
        goto block_4;
    }
    fn_8015D2A4((u32) temp_r3);
block_4:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0xD4);
    if (temp_r3_2 == 0) {
        goto block_6;
    }
    fn_8015D484((u32) temp_r3_2);
block_6:
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0xD8);
    if (temp_r3_3 == 0) {
        goto block_8;
    }
    fn_8015D660((u32) temp_r3_3);
block_8:
    fn_801621B0(M2C_FIELD(temp_r31, s32 *, 0x68));
    fn_8015D214(arg0 + 0x100);
    fn_801621B0(0x47D);
    fn_801621B0(0x47F);
    fn_8015D214(arg0 + 0x140);
    fn_801621B0(0x47E);
    fn_8015D214(arg0 + 0x180);
    fn_801621B0(0x480);
    *((s32 *) &temp_f30) = lbl_8038A750;
    var_r28 = &lbl_8025FDAC;
    temp_f28 = lbl_8038A754;
    var_r27 = 0;
loop_9:
    fn_8015D214(temp_r31);
    fn_8015D840();
    fn_8015D660((u32) (s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0x10) / temp_f28)));
    fn_8015D484((u32) (s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0xE) / temp_f28)));
    fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0xE4) + (s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0xC) / temp_f28)));
    /* add `extern f32 fn_801621B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801621B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801621B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_4 = fn_801621B0(0x481);
    var_r27 += 1;
    var_r28 += 0x14;
    if (var_r27 < 3) {
        goto loop_9;
    }
    fn_800198B8(fn_800198B8((s32) temp_r3_4));
    fn_80019B90();
    return;
}

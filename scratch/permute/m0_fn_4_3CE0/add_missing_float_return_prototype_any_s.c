#include "types.h"

extern M2C_UNK memset();             /* extern */
__declspec(section ".data") extern s32 lbl_4_bss_270;
__declspec(section ".data") extern f32 lbl_4_rodata_138;
__declspec(section ".data") extern f32 lbl_4_rodata_13C;
extern u8 lbl_802A2E54;

s32 fn_4_3CE0(s32 arg0, void *arg1, void *arg2, s32 *arg3) {
    f32 __m2c_bw1;
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(u8 *)(sp_frame + 0x20))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))

    M2C_UNK *var_r19_2;
    M2C_UNK *var_r20;
    f32 temp_f0;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r26;
    s32 var_ctr;
    s32 var_r18;
    s32 var_r19;
    s32 var_r25;
    s32 var_r28;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s8 var_r24;
    s8 var_r5_2;
    u8 *var_r30;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 *temp_r27;
    u8 *temp_r3;
    u8 *temp_r5;
    u8 *var_r31;

    M2C_FIELD(arg2, s32 *, 0) = 0;
    M2C_FIELD(arg2, s32 *, 8) = 0;
    if (!(lbl_802A2E54 & 1)) {
        goto block_2;
    }
    *arg3 = 0;
    goto block_11;
block_2:
    var_r5 = 0;
    if (!(lbl_802A2E54 & 2)) {
        goto block_4;
    }
    var_r5 = 2;
    arg_sp10 = 3U;
    arg_sp10 = 3U;
block_4:
    if (!(lbl_802A2E54 & 4)) {
        goto block_6;
    }
    (&arg_sp10)[var_r5] = 1;
    var_r5 += 1;
block_6:
    if (!(lbl_802A2E54 & 8)) {
        goto block_8;
    }
    (&arg_sp10)[var_r5] = 2;
    var_r5 += 1;
block_8:
    if (var_r5 > 0) {
        goto block_10;
    }
    var_r5 = 1;
    arg_sp10 = 0U;
block_10:
    *arg3 = (s32) (s8) (&arg_sp10)[fn_800203E4(var_r5 - 1)];
block_11:
    temp_r0 = *arg3;
    if (temp_r0 == 3) {
        goto block_16;
    }
    if (temp_r0 >= 3) {
        goto block_15;
    }
    if (temp_r0 == 0) {
        goto block_15;
    }
    if (temp_r0 >= 0) {
        goto block_17;
    }
block_15:
    var_r4 = 0;
    *arg3 = 0;
    goto block_18;
block_16:
    var_r4 = 2;
    goto block_18;
block_17:
    var_r4 = 1;
block_18:
    temp_r3 = (unsigned char *) (lbl_4_bss_270 + (var_r4 * 4));
    temp_r26 = M2C_FIELD(temp_r3, s32 *, 0x34);
    temp_r27 = (unsigned char *) (lbl_4_bss_270 + M2C_FIELD(temp_r3, s32 *, 4));
    if (temp_r26 > 0) {
        goto block_20;
    }
    M2C_FIELD(arg2, s32 *, 4) = 0;
    temp_f0 = (f32) 0;
    M2C_FIELD(arg1, f32 *, 8) = temp_f0;
    M2C_FIELD(arg1, f32 *, 4) = temp_f0;
    M2C_FIELD(arg1, f32 *, 0) = temp_f0;
    return -1;
block_20:
    memset(&arg_sp40, 0, 0x20);
    var_r25 = 0;
    var_r20 = &arg_sp60;
    var_r19 = 0;
loop_21:
    if (var_r19 == arg0) {
        goto block_24;
    }
    if (fn_8001DA20((u32) var_r19, (u32) var_r20) == 0) {
        goto block_24;
    }
    var_r20 += 0xC;
    var_r25 += 1;
block_24:
    var_r19 += 1;
    if (var_r19 < 4) {
        goto loop_21;
    }
    var_r31 = temp_r27;
    temp_f31 = lbl_4_rodata_138;
    var_r30 = &arg_sp40;
    var_r24 = 0;
    var_r28 = 0;
    goto loop_40;
block_26:
    var_r19_2 = &arg_sp60;
    var_r18 = 0;
    arg_sp30 = M2C_FIELD(var_r31, f32 *, 0);
    arg_sp34 = M2C_FIELD(var_r31, f32 *, 4);
    arg_sp38 = M2C_FIELD(var_r31, f32 *, 8);
    goto loop_32;
block_27:
    fn_8015E8A8(&arg_sp20, &arg_sp30, var_r19_2);
    __m2c_bw1 = (fn_8015ECE4());
    var_r3 = (s32) ((*( f32 *)(void *)&__m2c_bw1) / temp_f31);
    if (var_r3 <= 0xA) {
        goto block_29;
    }
    var_r3 = 0xA;
block_29:
    *var_r30 += var_r3;
    if (var_r3 >= 3) {
        goto block_31;
    }
    *var_r30 = -0x5AU;
block_31:
    var_r19_2 += 0xC;
    var_r18 += 1;
loop_32:
    if (var_r18 < var_r25) {
        goto block_27;
    }
    if (var_r25 < 2) {
        goto block_37;
    }
    if ((s32) *arg3 != 0) {
        goto block_37;
    }
    if (fn_8003ACC4((u32) &arg_sp30, lbl_4_rodata_13C) == 0) {
        goto block_37;
    }
    *var_r30 += 0x15;
block_37:
    temp_r0_2 = *var_r30;
    if ((s8) temp_r0_2 <= var_r24) {
        goto block_39;
    }
    var_r24 = (s8) temp_r0_2;
block_39:
    var_r31 += 0x10;
    var_r30 += 1;
    var_r28 += 1;
loop_40:
    if (var_r28 < temp_r26) {
        goto block_26;
    }
    /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_2 = fn_800203E4(temp_r26 - 1);
    var_r5_2 = -1;
    var_r6 = 0;
    var_ctr = temp_r26;
    if (temp_r26 <= 0) {
        goto block_47;
    }
loop_42:
    if (var_r3_2 < temp_r26) {
        goto block_44;
    }
    var_r3_2 = 0;
block_44:
    temp_r0_3 = (&arg_sp40)[var_r3_2];
    if ((s8) temp_r0_3 <= var_r5_2) {
        goto block_46;
    }
    var_r6 = var_r3_2;
    var_r5_2 = (s8) temp_r0_3;
block_46:
    var_r3_2 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_42;
    }
block_47:
    temp_r0_4 = var_r6 * 0x10;
    temp_r5 = temp_r0_4 + temp_r27;
    M2C_FIELD(arg1, f32 *, 0) = (f32) *(temp_r27 + temp_r0_4);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(temp_r5, f32 *, 8);
    temp_r0_5 = M2C_FIELD(temp_r5, s32 *, 0xC) << 0x10;
    temp_r0_6 = (s32) (MULT_HI(0x49F49F49, temp_r0_5) - temp_r0_5) >> 8;
    M2C_FIELD(arg2, s32 *, 4) = (s32) (temp_r0_6 + ((u32) temp_r0_6 >> 0x1FU));
    return 0;
}

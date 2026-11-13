#include "types.h"

extern M2C_UNK fn_11_34440();                       /* extern */
extern M2C_UNK fn_11_35DFC();                   /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1634;

s32 fn_11_3C64C(s32 arg0, u8 * __restrict arg1, void * __restrict arg2, s32 arg3) {
    u8 *self = arg1;
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    s16 *temp_r30;
    s16 *var_r31;
    s16 *var_r4;
    s16 *var_r5;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 var_ctr;
    s16 var_ctr_2;
    s16 var_ctr_3;
    s32 temp_r4;
    s32 var_r28;
    s32 var_r29;
    s32 var_r3;
    s32 var_r4_2;
    s32 var_r6;

    var_r28 = arg3;
    if (self != NULL) {
        goto block_2;
    }
    return -1;
block_2:
    fn_11_34440(M2C_FIELD(self, u8 *, 0xE), M2C_FIELD(self, s16 *, 0xA));
    temp_r3 = M2C_FIELD(self, s16 *, 2);
    var_r31 = (short *) (self + 0x20);
    var_r4 = var_r31;
    var_r29 = 0;
    *((s32 *) &var_ctr) = temp_r3;
    if ((temp_r3 <= 0) != 0) {
        goto block_8;
    }
loop_3:
    temp_r0 = *var_r4;
    if (temp_r0 != 0x14) {
        goto block_5;
    }
    var_r29 += 1;
block_5:
    if (temp_r0 != 0x13) {
        goto block_7;
    }
    var_r29 += 1;
block_7:
    var_r4 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_3;
    }
block_8:
    if (var_r29 != 0) {
        goto block_10;
    }
    return -1;
block_10:
    if (var_r29 != 1) {
        goto block_12;
    }
    var_r28 = 0;
block_12:
    temp_r30 = var_r31;
    var_r4_2 = 0;
    var_ctr_2 = temp_r3;
    if (temp_r3 <= 0) {
        goto block_32;
    }
loop_13:
    temp_r0_2 = M2C_FIELD(var_r31, s16 *, 0);
    if (temp_r0_2 == 0x14) {
        goto block_15;
    }
    if (temp_r0_2 != 0x13) {
        goto block_31;
    }
block_15:
    if (var_r4_2 == var_r28) {
        goto block_17;
    }
    var_r4_2 += 1;
    goto block_31;
block_17:
    fn_11_35DFC(arg2, M2C_FIELD(var_r31, s32 *, 0x10));
    fn_8015E8A8(&arg_sp10, arg2, arg0 + 0x80);
    if (!(M2C_BITS_F32(fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_11_rodata_1634)) {
        goto block_30;
    }
    temp_r4 = M2C_FIELD(var_r31, s32 *, 0x1C);
    if (temp_r4 == 0) {
        goto block_29;
    }
    temp_r0_3 = M2C_FIELD(self, s16 *, 2);
    var_r5 = temp_r30;
    var_r3 = 0;
    var_r6 = 0;
    var_ctr_3 = temp_r0_3;
    if (temp_r0_3 <= 0) {
        goto block_26;
    }
loop_20:
    if (var_r6 == temp_r4) {
        goto block_26;
    }
    temp_r0_4 = *var_r5;
    if (temp_r0_4 != 0x14) {
        goto block_23;
    }
    var_r3 += 1;
block_23:
    if (temp_r0_4 != 0x13) {
        goto block_25;
    }
    var_r3 += 1;
block_25:
    var_r6 += 1;
    var_r5 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_20;
    }
block_26:
    if (var_r3 < var_r29) {
        goto block_33;
    }
    return -1;
block_29:
    return -1;
block_30:
    return var_r28;
block_31:
    var_r31 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_13;
    }
block_32:
    var_r3 = -1;
block_33:
    return var_r3;
}

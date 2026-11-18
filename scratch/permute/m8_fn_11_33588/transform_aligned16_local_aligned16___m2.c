#include "types.h"

extern M2C_UNK fn_11_35DFC();                    /* extern */

s16 fn_11_33588(void *arg1, void *arg2, u32 arg4) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __attribute__((aligned(16))) __m2c_bw4;
    f32 __attribute__((aligned(16))) __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 var_r3;
    u8 *temp_r31;
    u8 *var_r4;

    var_r4 = arg1;
    var_r3 = M2C_FIELD(var_r4, s16 *, 2);
    temp_r31 = var_r4;
    arg_sp40 = M2C_FIELD(arg2, f32 *, 0);
    arg_sp44 = M2C_FIELD(arg2, f32 *, 4);
    arg_sp48 = M2C_FIELD(arg2, f32 *, 8);
    if (var_r3 == 3) {
        goto block_36;
    }
    if ((var_r3 >= 3) != 0) {
        goto block_4;
    }
    if (var_r3 == 1) {
        goto block_7;
    }
    goto block_14;
block_4:
    if (var_r3 == 5) {
        goto block_30;
    }
    if ((var_r3 >= 5) != 0) {
        goto block_14;
    }
    goto block_25;
block_7:
    temp_r0 = M2C_FIELD(temp_r31, s16 *, 0);
    if (temp_r0 != 1) {
        goto block_9;
    }
    arg_sp30 = M2C_FIELD(temp_r31, f32 *, 8);
    arg_sp34 = M2C_FIELD(temp_r31, f32 *, 0xC);
    arg_sp38 = M2C_FIELD(temp_r31, f32 *, 0x10);
    arg_sp14 = M2C_FIELD(temp_r31, f32 *, 0x14);
    goto block_12;
block_9:
    if (temp_r0 == 2) {
        goto block_11;
    }
    if (temp_r0 != 5) {
        goto block_12;
    }
block_11:
    __m2c_bw1 = (M2C_FIELD(temp_r31, f32 *, 8));
    fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, (*( u32 *)(void *)&__m2c_bw1), arg4);
block_12:
    temp_f3 = arg_sp44;
    temp_f4 = arg_sp40 - arg_sp30;
    temp_f1 = arg_sp48;
    temp_f2 = temp_f3 - arg_sp34;
    arg_sp40 = temp_f4;
    arg_sp44 = temp_f2;
    arg_sp48 = temp_f1 - arg_sp38;
    __m2c_bw2 = (fn_8015ECE4(temp_f1, temp_f2, temp_f3, temp_f4));
    if (!((*( f32 *)(void *)&__m2c_bw2) < arg_sp14)) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_14:
    temp_r0_2 = M2C_FIELD(temp_r31, s16 *, 0);
    if (temp_r0_2 != 1) {
        goto block_16;
    }
    temp_f4_2 = M2C_FIELD(temp_r31, f32 *, 8);
    var_r4 = (void *)1;
    arg_sp30 = temp_f4_2;
    arg_sp34 = M2C_FIELD(temp_r31, f32 *, 0xC);
    arg_sp38 = M2C_FIELD(temp_r31, f32 *, 0x10);
    arg_sp14 = M2C_FIELD(temp_r31, f32 *, 0x14);
    arg_sp10 = M2C_FIELD(temp_r31, f32 *, 0x18);
    goto block_19;
block_16:
    if (temp_r0_2 == 2) {
        goto block_18;
    }
    if (temp_r0_2 != 5) {
        goto block_19;
    }
block_18:
    fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, M2C_FIELD(temp_r31, u32 *, 8), arg4);
    __m2c_bw3 = (M2C_FIELD(temp_r31, f32 *, 0xC));
    var_r4 = (void *) (s8) (*( u8 *)(void *)&__m2c_bw3);
block_19:
    if (var_r4 != (void *)2) {
        goto block_22;
    }
    if (fn_80126A4C(arg_sp14, arg_sp10) <= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_22:
    if (fn_80126A4C(arg_sp14, arg_sp10) >= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_25:
    fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, (u32) M2C_FIELD(temp_r31, s16 *, 0x1A), arg4);
    __m2c_bw4 = (M2C_FIELD(temp_r31, f32 *, 8));
    fn_801268AC((u32) &arg_sp20, (u32) &arg_sp14, (u32) &arg_sp10, (*( u32 *)(void *)&__m2c_bw4));
    __m2c_bw5 = (M2C_FIELD(temp_r31, f32 *, 0xC));
    if ((s32) (*( u8 *)(void *)&__m2c_bw5) != 2) {
        goto block_28;
    }
    if (fn_80126A4C(arg_sp14, arg_sp10) <= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_28:
    if (fn_80126A4C(arg_sp14, arg_sp10) >= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_30:
    fn_11_35DFC(&arg_sp30, M2C_FIELD(temp_r31, s16 *, 0x1A));
    __m2c_bw6 = (M2C_FIELD(temp_r31, f32 *, 8));
    fn_801268AC((u32) &arg_sp20, (u32) &arg_sp14, (u32) &arg_sp10, (*( u32 *)(void *)&__m2c_bw6));
    __m2c_bw7 = (M2C_FIELD(temp_r31, f32 *, 0xC));
    if ((s32) (*( u8 *)(void *)&__m2c_bw7) != 2) {
        goto block_33;
    }
    if (fn_80126A4C(arg_sp14, arg_sp10) <= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_33:
    if (fn_80126A4C(arg_sp14, arg_sp10) >= 0) {
        goto block_35;
    }
    return M2C_FIELD(temp_r31, s16 *, 2);
block_35:
    var_r3 = -1;
block_36:
    return var_r3;
}

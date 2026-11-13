#include "types.h"

extern u32 fn_11_32660(); /* extern */
void *fn_11_342D8(s32);                             /* extern */
void *fn_11_34440(s32, s32);                        /* extern */
extern void *lbl_80386450;

u32 fn_11_3AB7C(u32 arg0, s32 arg1, s32 arg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x18))
#define arg_sp8 (*(s32 *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x8))

    s32 var_r31;
    u32 temp_r0;
    u32 temp_r3;
    u32 var_r25;
    u8 temp_r3_4;
    u8 temp_r4;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r5;
    u8 *var_r28;

    var_r25 = arg0;
    if (var_r25 != 0U) {
        goto block_4;
    }
    if ((void *) lbl_80386450 == NULL) {
        goto block_4;
    }
    temp_r0 = M2C_FIELD(lbl_80386450, u32 *, 0x10C);
    if (temp_r0 == 0U) {
        goto block_4;
    }
    *((s32 *) &var_r25) = temp_r0;
block_4:
    temp_r3_2 = fn_11_342D8(arg1);
    if (temp_r3_2 != NULL) {
        goto block_6;
    }
    return 0U;
block_6:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 4) != 0) {
        goto block_8;
    }
    return 0U;
block_8:
    temp_r3_3 = fn_11_34440(arg1, arg2);
    temp_r3_4 = M2C_FIELD(temp_r3_3, u8 *, 4);
    if (!(temp_r3_4 & 4)) {
        goto block_10;
    }
    return 0U;
block_10:
    if (temp_r3_4 & 0x20) {
        goto block_13;
    }
    if ((s32) (M2C_FIELD(temp_r3_3, s16 *, 0) + (s8) M2C_FIELD(temp_r3_3, u8 *, 0xA)) != 1) {
        goto block_13;
    }
    return 0U;
block_13:
    temp_r5 = temp_r3_2 + *(temp_r3_2 + (M2C_FIELD(temp_r3_2, s32 *, 8) + (arg2 * 4)));
    var_r28 = temp_r5 + 0x20;
    fn_801269FC(NULL, &arg_sp10);
    var_r31 = 0;
    goto loop_22;
block_14:
    if ((s16) M2C_FIELD(var_r28, s16 *, 0) != 5) {
        goto block_21;
    }
    temp_r4 = M2C_FIELD(var_r28, u8 *, 0x12);
    if ((s8) temp_r4 == 0) {
        goto block_19;
    }
    if ((s32) (M2C_FIELD(temp_r3_3, s16 *, 0) + (s8) M2C_FIELD(temp_r3_3, u8 *, 0xA)) < (s8) temp_r4) {
        goto block_18;
    }
    return 0U;
block_18:
    M2C_FIELD(temp_r3_3, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 4) | 0x20);
block_19:
    arg_sp8 = 0;
    temp_r3 = fn_11_32660(var_r28, arg2, temp_r5, temp_r3_3, (s8) M2C_FIELD(var_r28, u8 *, 0x12), arg1, var_r25, &arg_sp10);
    if (temp_r3 == 0U) {
        goto block_21;
    }
    return temp_r3;
block_21:
    var_r31 += 1;
    var_r28 += 0x20;
loop_22:
    if (var_r31 < (s16) M2C_FIELD(temp_r5, s16 *, 2)) {
        goto block_14;
    }
    return 0U;
}

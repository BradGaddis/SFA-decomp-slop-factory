#include "types.h"

extern u32 lbl_80385790;

u32 fn_80166408(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r9;
    u8 var_r31;
    u16 temp_r12;
    u16 temp_r30;
    u16 temp_r5_4;
    u16 temp_r5_5;
    u16 var_ctr_2;
    u16 var_ctr_4;
    u16 var_r27;
    u16 var_r4_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r11;
    u8 temp_r5;
    u32 saved_reg_r31;
    void *temp_r4;
    u8 *var_r28;
    u8 *var_r8;

    void *temp_r29;
    var_r31 = saved_reg_r31;
    var_r3 = fn_80169320((s32) arg0);
    if (!var_r3) {
        goto block_31;
    }
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0xC);
    if (!temp_r0) {
        goto block_3;
    }
    var_r3 = temp_r0;
block_3:
    temp_r29 = (void *) (var_r3 + 0x20);
    temp_r4 = M2C_FIELD(var_r3, void **, 0x44);
    if (temp_r4 == NULL) {
        goto block_31;
    }
    temp_r30 = M2C_FIELD(var_r3, u16 *, 0xA);
    var_r3 = 0;
    if (arg1 == 0) {
        goto block_12;
    }
    temp_r5 = M2C_FIELD(temp_r4, u8 *, 9);
    if ((s8) temp_r5 != 2) {
        goto block_7;
    }
    fn_8012E91C(lbl_80385790, M2C_FIELD(temp_r4, u32 *, 0x220), (u32) temp_r5, ((s32)0));
    var_r3 = arg1;
    var_r31 = 1;
    goto block_24;
block_7:
    if ((s8) temp_r5 != 1) {
        goto block_10;
    }
    if ((u32) M2C_FIELD(temp_r29, u32 *, 0x60) == arg1) {
        goto block_24;
    }
    var_r3 = arg1;
    var_r31 = 1;
    goto block_24;
block_10:
    if ((s8) temp_r5 != 0) {
        goto block_24;
    }
    var_r3 = arg1;
    var_r31 = 1;
    goto block_24;
block_12:
    if ((s8) M2C_FIELD(temp_r4, u8 *, 9) != 0) {
        goto block_24;
    }
    var_r31 = 2;
    var_r3_2 = fn_80169320((s32) arg0);
    if (var_r3_2 != 0) {
        goto block_15;
    }
    var_r4 = 0;
    goto block_23;
block_15:
    temp_r0_2 = M2C_FIELD(var_r3_2, u32 *, 0xC);
    if (temp_r0_2 == 0) {
        goto block_17;
    }
    var_r3_2 = temp_r0_2;
block_17:
    var_r27 = M2C_FIELD(var_r3_2, u16 *, 0xA);
    var_r4 = 0;
    var_r28 = (unsigned char *) (var_r3_2 + 0x20);
    if (var_r27 <= 0U) {
        goto block_23;
    }
    temp_r0_3 = var_r27 >> 2U;
    var_ctr = temp_r0_3;
    if (temp_r0_3 == 0) {
        goto block_21;
    }
loop_19:
  temp_r4_2 = (((M2C_FIELD(var_r28, u16 *, 0x164) * M2C_FIELD(var_r28, u8 *, 0x167) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r28, u16 *, 0x16C) * M2C_FIELD(var_r28, u8 *, 0x16F) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r28, u16 *, 0xE4) * M2C_FIELD(var_r28, u8 *, 0xE7) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r28, u16 *, 0xEC) * M2C_FIELD(var_r28, u8 *, 0xEF) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r28, u16 *, 0x64) * M2C_FIELD(var_r28, u8 *, 0x67) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r28, u16 *, 0x6C) * M2C_FIELD(var_r28, u8 *, 0x6F) * 4) + 0x1F) & 0xFFFFFFE0) + var_r4)))));
     temp_r5_2 = M2C_FIELD(var_r28, u16 *, 0x1EC) * M2C_FIELD(var_r28, u8 *, 0x1EF);
    temp_r9 = (M2C_FIELD(var_r28, u16 *, 0x1E4) * M2C_FIELD(var_r28, u8 *, 0x1E7) * 4) + 0x1F;
    var_r28 += 0x200;
    var_r4 = (temp_r9 & 0xFFFFFFE0) + ((((4 * temp_r5_2) + 0x1F) & 0xFFFFFFE0) + temp_r4_2);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_19;
    }
    var_r27 &= 3;
    if (var_r27 == 0) {
        goto block_23;
    }
block_21:
    var_ctr_2 = var_r27;
loop_22:
    temp_r12 = M2C_FIELD(var_r28, u16 *, 0x64);
    temp_r11 = M2C_FIELD(var_r28, u8 *, 0x67);
    temp_r5_3 = M2C_FIELD(var_r28, u16 *, 0x6C) * M2C_FIELD(var_r28, u8 *, 0x6F);
    var_r28 += 0x80;
    var_r4 = (((temp_r12 * temp_r11 * 4) + 0x1F) & 0xFFFFFFE0) + ((((temp_r5_3 * 4) + 0x1F) & 0xFFFFFFE0) + var_r4);
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_22;
    }
block_23:
    /* add `extern f32 fn_8012E820(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8012E820(lbl_80385790, var_r4);
block_24:
    if (var_r3 == 0) {
        goto block_31;
    }
    var_r8 = temp_r29;
    var_r4_2 = temp_r30;
    if ((s32) temp_r30 <= 0) {
        goto block_31;
    }
    temp_r0_4 = temp_r30 >> 1U;
    var_ctr_3 = temp_r0_4;
    if (temp_r0_4 == 0) {
        goto block_29;
    }
loop_27:
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), s8 *, 9) = var_r31;
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), u32 *, 0x220) = var_r3;
    temp_r3 = var_r3 + (((M2C_FIELD(var_r8, u16 *, 0x64) * M2C_FIELD(var_r8, u8 *, 0x67) * 4) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), s32 *, 0x228) = temp_r3;
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0xA4), s8 *, 9) = var_r31;
    temp_r3_2 = temp_r3 + (((M2C_FIELD(var_r8, u16 *, 0x6C) * M2C_FIELD(var_r8, u8 *, 0x6F) * 4) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0xA4), s32 *, 0x220) = temp_r3_2;
    temp_r3_3 = temp_r3_2 + (((M2C_FIELD(var_r8, u16 *, 0xE4) * M2C_FIELD(var_r8, u8 *, 0xE7) * 4) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0xA4), s32 *, 0x228) = temp_r3_3;
    temp_r5_4 = M2C_FIELD(var_r8, u16 *, 0xEC);
    temp_r0_5 = M2C_FIELD(var_r8, u8 *, 0xEF);
    var_r8 += 0x100;
    var_r3 = temp_r3_3 + (((temp_r5_4 * temp_r0_5 * 4) + 0x1F) & 0xFFFFFFE0);
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_27;
    }
    var_r4_2 &= 1;
    if (var_r4_2 == 0) {
        goto block_31;
    }
block_29:
    var_ctr_4 = var_r4_2;
loop_30:
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), s8 *, 9) = var_r31;
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), u32 *, 0x220) = var_r3;
    temp_r3_4 = var_r3 + (((M2C_FIELD(var_r8, u16 *, 0x64) * M2C_FIELD(var_r8, u8 *, 0x67) * 4) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(M2C_FIELD(var_r8, void **, 0x24), s32 *, 0x228) = temp_r3_4;
    temp_r5_5 = M2C_FIELD(var_r8, u16 *, 0x6C);
    temp_r0_6 = M2C_FIELD(var_r8, u8 *, 0x6F);
    var_r8 += 0x80;
    var_r3 = temp_r3_4 + (((temp_r5_5 * temp_r0_6 * 4) + 0x1F) & 0xFFFFFFE0);
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_30;
    }
block_31:
    return var_r3;
}

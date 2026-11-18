#include "types.h"
extern u32 lbl_8_bss_10;
extern u32 lbl_8_bss_14;
extern u8 *lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern u8 *lbl_8_bss_24;
extern u32 lbl_8_bss_28;
extern u8 *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_rodata_2A0[45];
extern u32 lbl_8_rodata_2D0[13];


void fn_8_40EC8(u8 **arg0, s32 *arg1, u8 ***arg2, s32 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *spC;
    s32 sp8;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 __attribute__((aligned(16))) var_r3;
    s32 var_r6_2;
    u32 *var_r4;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r5;
    u32 temp_r7;
    u32 var_r7;
    u8 **temp_r4;
    u8 **temp_r4_3;
    u8 *temp_r4_2;
    u8 *temp_r5_2;
    u8 *var_r6;

    temp_r0 = 0xBU >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_2;
    }
    var_r3 = 0;
    goto block_4;
block_2:
    var_r3 = 0x1F - CLZ(temp_r0);
    if (var_r3 < (s32) lbl_8_bss_34) {
        goto block_4;
    }
    var_r3 = -1;
block_4:
    if (var_r3 == -1) {
        goto block_10;
    }
    temp_r6 = var_r3 * 4;
    var_r4 = (unsigned int *)(*(s32 *)(lbl_8_bss_24 + temp_r6));
    if (var_r4 == 0) {
        goto block_10;
    }
    if ((u32)(var_r4) < (u32) lbl_8_bss_10) {
        goto block_8;
    }
    if ((u32)(var_r4) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_9;
    }
block_8:
    fn_801F75F0((u32) lbl_8_rodata_2A0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    var_r6 = 0;
    goto block_36;
block_9:
    *(lbl_8_bss_24 + temp_r6) = *var_r4;
    goto block_30;
block_10:
    var_r6_2 = 0x10;
    var_r4 = (unsigned int *)(lbl_8_bss_18);
    if (var_r3 == -1) {
        goto block_12;
    }
    var_r6_2 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
block_12:
    temp_r0_2 = var_r6_2 + 0x10;
    if (temp_r0_2 <= (u32) lbl_8_bss_1C) {
        goto block_28;
    }
    var_r7 = lbl_8_bss_28;
    goto loop_25;
block_14:
  temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_2;
     temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
    if (temp_r5 != 0U) {
        goto block_22;
    }
    temp_r4 = M2C_FIELD(var_r7, u8 ***, 4);
    if (temp_r4 == 0) {
        goto block_17;
    }
    *temp_r4 = M2C_FIELD(var_r7, u8 **, 0);
block_17:
    temp_r4_2 = M2C_FIELD(var_r7, u8 **, 0);
    if (temp_r4_2 == 0) {
        goto block_19;
    }
    M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(var_r7, u8 ***, 4);
block_19:
    if ((u32) lbl_8_bss_28 != var_r7) {
        goto block_21;
    }
    lbl_8_bss_28 = (u32) M2C_FIELD(var_r7, u8 **, 0);
block_21:
    var_r4 = (unsigned int *)(var_r7);
    goto block_26;
block_22:
    if (temp_r5 <= 0x10U) {
        goto block_24;
    }
    var_r4 = (unsigned int *)(var_r7 + temp_r5);
    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r0_2);
    goto block_26;
block_24:
    var_r7 = (u32) M2C_FIELD(var_r7, u8 **, 0);
loop_25:
    if (var_r7 != 0) {
        goto block_14;
    }
block_26:
    if (var_r7 != 0) {
        goto block_30;
    }
    fn_801F75F0((u32) lbl_8_rodata_2D0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    var_r6 = 0;
    goto block_36;
block_28:
    temp_r7 = (unsigned int)(lbl_8_bss_1C - temp_r0_2);
    lbl_8_bss_1C = (unsigned char *)(temp_r7);
    lbl_8_bss_18 += temp_r0_2;
    if (temp_r7 >= (u32) lbl_8_bss_20) {
        goto block_30;
    }
    lbl_8_bss_20 = temp_r7;
block_30:
    if (var_r3 != -1) {
        goto block_32;
    }
    M2C_FIELD(var_r4, s32 *, 8) = 0xC;
    goto block_33;
block_32:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3;
block_33:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((u32) lbl_8_bss_2C == 0) {
        goto block_35;
    }
    M2C_FIELD(lbl_8_bss_2C, s32 **, 4) = (int *)(var_r4);
block_35:
    var_r6 = (unsigned char *)(var_r4 + 0x10);
    M2C_FIELD(var_r4, u32 *, 0) = (unsigned int)(lbl_8_bss_2C);
    lbl_8_bss_2C = (unsigned char *)(var_r4);
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_36:
    sp8 = (int)(arg1 + 4);
    spC = var_r6;
    if ((var_r6 + 8) == 0) {
        goto block_38;
    }
    M2C_FIELD(var_r6, s32 *, 8) = (s32) *arg3;
block_38:
    temp_r4_3 = *arg2;
    temp_r5_2 = spC;
    spC = 0;
    M2C_FIELD(*temp_r4_3, u8 **, 4) = temp_r5_2;
    M2C_FIELD(temp_r5_2, u8 **, 0) = (u8 *) *temp_r4_3;
    *temp_r4_3 = temp_r5_2;
    M2C_FIELD(temp_r5_2, u8 ***, 4) = temp_r4_3;
    *arg1 += 1;
    *arg0 = temp_r5_2;
    return;
}

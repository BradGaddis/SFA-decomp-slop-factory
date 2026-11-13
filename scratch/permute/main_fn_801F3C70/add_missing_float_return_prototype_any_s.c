#include "types.h"

extern const f64 lbl_8038B0D0;

u32 fn_801F3C70(u32 arg0, f32 farg0) {
    u8 sp69;
    volatile u8 sp68;
    s16 sp66;
    s8 sp64;
    f64 sp20;
    f64 sp30;
    f64 sp28;
    M2C_UNK sp38;
    f64 sp18;
    s32 sp10;
    f64 sp8;
    f64 temp_f1;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    s8 var_r0_3;
    u32 temp_r0;
    u32 temp_r26;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r8;
    u32 var_r8_2;
    u8 *var_r4_3;
    u8 temp_r3_5;
    u8 *var_r5_3;
    u8 temp_r7;
    u8 temp_r8;

    u8 *unksp1C;
    u8 *unksp24;
    u8 *unksp2C;
    sp8 = (f64) farg0;
    temp_r0 = (*( u32 *)(void *)&(sp8)) >> 0x1FU;
    if ((f32) lbl_8038B0D0 != farg0) {
        goto block_2;
    }
    M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
    M2C_FIELD(arg0, s16 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 1;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    return 0U;
block_2:
    sp28 = (f64) farg0;
    temp_r4 = (*( s32 *)(void *)&(sp28));
    temp_r3_3 = temp_r4 & 0x7FF00000;
    if (temp_r3_3 == 0x7FF00000) {
        goto block_6;
    }
    if (temp_r3_3 >= 0x7FF00000) {
        goto block_14;
    }
    if (temp_r3_3 == 0) {
        goto block_10;
    }
    goto block_14;
block_6:
    if (temp_r4 & 0xFFFFF) {
        goto block_8;
    }
    if (unksp2C == 0) {
        goto block_9;
    }
block_8:
    var_r0 = 1;
    goto block_15;
block_9:
    var_r0 = 2;
    goto block_15;
block_10:
    if (temp_r4 & 0xFFFFF) {
        goto block_12;
    }
    if (unksp2C == 0) {
        goto block_13;
    }
block_12:
    var_r0 = 5;
    goto block_15;
block_13:
    var_r0 = 3;
    goto block_15;
block_14:
    var_r0 = 4;
block_15:
    if ((var_r0 > 2) != 0) {
        goto block_32;
    }
    M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
    sp20 = sp8;
    temp_r5 = (*( s32 *)(void *)&(sp20));
    M2C_FIELD(arg0, s16 *, 2) = 0;
    temp_r3 = temp_r5 & 0x7FF00000;
    M2C_FIELD(arg0, s8 *, 4) = 1;
    if (temp_r3 == 0x7FF00000) {
        goto block_20;
    }
    if (temp_r3 >= 0x7FF00000) {
        goto block_28;
    }
    if (temp_r3 == 0) {
        goto block_24;
    }
    goto block_28;
block_20:
    if (temp_r5 & 0xFFFFF) {
        goto block_22;
    }
    if (unksp24 == 0) {
        goto block_23;
    }
block_22:
    var_r0_2 = 1;
    goto block_29;
block_23:
    var_r0_2 = 2;
    goto block_29;
block_24:
    if (temp_r5 & 0xFFFFF) {
        goto block_26;
    }
    if (unksp24 == 0) {
        goto block_27;
    }
block_26:
    var_r0_2 = 5;
    goto block_29;
block_27:
    var_r0_2 = 3;
    goto block_29;
block_28:
    var_r0_2 = 4;
block_29:
    var_r0_3 = 0x49;
    if (var_r0_2 != 1) {
        goto block_31;
    }
    var_r0_3 = 0x4E;
block_31:
    M2C_FIELD(arg0, s8 *, 5) = var_r0_3;
    return (u32) temp_r3;
block_32:
    if ((s8) temp_r0 == 0) {
        goto block_34;
    }
    sp8 = -farg0;
block_34:
    temp_f1 = fn_801FF7E4((s32) &sp10, (void *) temp_r4);
    sp18 = temp_f1;
    var_r8 = (unsigned int) (unksp1C);
    if (var_r8 == 0) {
        goto block_45;
    }
    var_r5 = 0x10;
    var_r7 = 0;
    var_r6 = 0x20;
    var_r4 = 0x10;
    var_r3 = 0xFFFF;
    goto loop_43;
block_36:
    if (var_r8 & var_r3) {
        goto block_38;
    }
    var_r7 += var_r4;
    var_r8 = var_r8 >> var_r4;
    var_r6 -= var_r4;
    goto block_39;
block_38:
    if (var_r3 == 1) {
        goto block_55;
    }
block_39:
    if (var_r5 <= 1) {
        goto block_41;
    }
    var_r5 = (s32) (((u32) var_r5 >> 0x1FU) + var_r5) >> 1;
block_41:
    if (var_r3 <= 1U) {
        goto loop_43;
    }
    var_r3 = var_r3 >> var_r5;
    var_r4 -= var_r5;
loop_43:
    if (var_r6 != 0) {
        goto block_36;
    }
    goto block_55;
block_45:
    var_r5_2 = 0x10;
    var_r7_2 = 0;
    var_r4_2 = 0x10;
    var_r8_2 = (*( s32 *)(void *)&(sp18)) | 0x100000;
    var_r3_2 = 0xFFFF;
    var_r6_2 = 0x20;
    goto loop_53;
block_46:
    if (var_r8_2 & var_r3_2) {
        goto block_48;
    }
    var_r7_2 += var_r4_2;
    var_r8_2 = var_r8_2 >> var_r4_2;
    var_r6_2 -= var_r4_2;
    goto block_49;
block_48:
    if (var_r3_2 == 1) {
        goto block_54;
    }
block_49:
    if (var_r5_2 <= 1) {
        goto block_51;
    }
    var_r5_2 = (s32) (((u32) var_r5_2 >> 0x1FU) + var_r5_2) >> 1;
block_51:
    if (var_r3_2 <= 1U) {
        goto loop_53;
    }
    var_r3_2 = var_r3_2 >> var_r5_2;
    var_r4_2 -= var_r5_2;
loop_53:
    if (var_r6_2 != 0) {
        goto block_46;
    }
block_54:
    var_r7 = var_r7_2 + 0x20;
block_55:
    temp_r26 = 0x35 - var_r7;
    fn_801F462C(&sp38, sp10 - temp_r26);
    temp_ret = fn_801FF870(temp_r26, (f32) temp_f1);
    temp_ret_2 = fn_801FFA34((u32) &sp30, (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret)));
    temp_ret_3 = fn_801F01E0(temp_ret_2, (u32) (u64) temp_ret_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), (f32) sp30);
    var_r27 = temp_ret_3;
    var_r26 = (u32) (u64) temp_ret_3;
    sp64 = 0;
    if (((var_r26 ^ 0) | (var_r27 ^ 0)) != 0) {
        goto block_57;
    }
    sp66 = 0;
    sp68 = 1;
    sp69 = 0;
    goto block_64;
block_57:
    sp68 = 0;
    goto loop_59;
block_58:
    temp_r4_2 = (u32) (u64) __mod2u(var_r27, var_r26, 0U, 0xAU, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r8 = sp68;
    temp_r7 = temp_r8 + 1;
    temp_r0_2 = temp_r8 + 5;
    sp68 = temp_r7;
    (&sp64)[temp_r0_2] = (s8) temp_r4_2;
    temp_ret_4 = __div2u(var_r27, var_r26, 0U, 0xAU, (u32) temp_r7, (u32) temp_r8, ((s32)0), ((s32)0));
    temp_r3_4 = temp_ret_4;
    var_r26 = (u32) (u64) temp_ret_4;
    var_r27 = temp_r3_4;
loop_59:
    if (((var_r26 ^ 0) | (var_r27 ^ 0)) != 0) {
        goto block_58;
    }
    var_r5_3 = &sp69;
    var_r4_3 = &M2C_FIELD(&(&sp64)[sp68], u8 *, 5);
    goto loop_62;
block_61:
    temp_r3_5 = *var_r5_3;
    *var_r5_3 = *var_r4_3;
    var_r5_3 += 1;
    *var_r4_3 = temp_r3_5;
loop_62:
    var_r4_3 -= 1;
    if (var_r5_3 < var_r4_3) {
        goto block_61;
    }
    sp66 = sp68 - 1;
block_64:
    /* add `extern f32 fn_801F5DB0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801F5DB0(arg0, (u32) &sp64, (u32) &sp38, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
    return temp_r3_2;
}

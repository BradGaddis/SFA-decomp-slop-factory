#include "types.h"

extern f32 memcpy();                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215C80;
extern u8 lbl_80386940;
extern const f64 lbl_8038AC28;
extern const f32 lbl_8038AC30;
extern f64 lbl_8038AC38;
extern f32 lbl_8038AC40;
extern const f32 lbl_8038AC44;

u32 fn_80160484(u32 arg0, f32 farg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r27_2;
    M2C_UNK *var_r6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r26;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r3;
    s32 var_r5;
    s32 var_r5_2;
    u16 temp_r25;
    u32 temp_r0_2;
    u32 temp_r0_5;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4_3;
    u32 temp_ret;
    u32 var_r24;
    u8 temp_r0_4;
    u8 temp_r0_6;
    u8 *temp_r0_7;
    void *temp_r3_5;
    void *temp_r4;
    u8 *var_r23;
    u8 *var_r27;
    u8 *var_r28;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    var_f1 = farg0;
    var_r24 = 0;
    if ((s32) M2C_FIELD(arg0, u8 *, 8) == 4) {
        goto block_2;
    }
    goto block_91;
block_2:
    temp_r25 = M2C_FIELD(arg0, u16 *, 0xA);
    var_r23 = (unsigned char *) (arg0 + 0x20);
    var_r26 = 0;
    goto loop_89;
block_3:
    var_r3 = 0;
    M2C_FIELD(var_r23, s8 *, 0x18) = 0;
    if ((u8) M2C_FIELD(var_r23, u8 *, 0x1A) == 0) {
        goto block_9;
    }
    var_r5 = 0;
    M2C_FIELD(var_r23, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r23, s32 *, 0x1C) + arg0);
    goto loop_8;
block_5:
    temp_r4 = (void *) (M2C_FIELD(var_r23, s32 *, 0x1C) + var_r3);
    if ((u16) M2C_FIELD(temp_r4, u16 *, 4) == 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r4, s32 *, 0) = (s32) (arg0 + M2C_FIELD(temp_r4, s32 *, 0));
block_7:
    var_r3 += 8;
    var_r5 += 1;
loop_8:
    if (var_r5 < (s32) M2C_FIELD(var_r23, u8 *, 0x1A)) {
        goto block_5;
    }
block_9:
    if ((u8) M2C_FIELD(var_r23, u8 *, 0x1B) == 0) {
        goto block_68;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 9) < 3U) {
        goto block_46;
    }
    var_r29 = 0;
    M2C_FIELD(var_r23, u8 **, 0x20) = (u8 *) (M2C_FIELD(var_r23, u8 **, 0x20) + arg0);
    var_r27 = M2C_FIELD(var_r23, void **, 0x20);
    goto loop_44;
block_12:
    temp_r4_2 = M2C_FIELD(var_r27, s32 *, 0);
    temp_r0 = temp_r4_2 & 0x0FFFFF00;
    if (temp_r0 == 0x300) {
        goto block_35;
    }
    if (temp_r0 >= 0x300) {
        goto block_20;
    }
    if (temp_r0 == 0x100) {
        goto block_35;
    }
    if (temp_r0 >= 0x100) {
        goto block_18;
    }
    if (temp_r0 == 0) {
        goto block_24;
    }
    goto block_35;
block_18:
    if (temp_r0 == 0x200) {
        goto block_35;
    }
    goto block_35;
block_20:
    if (temp_r0 == 0x500) {
        goto block_35;
    }
    if (temp_r0 >= 0x500) {
        goto block_35;
    }
    if (temp_r0 == 0x400) {
        goto block_35;
    }
    goto block_35;
block_24:
    temp_r5 = temp_r4_2 & 0x8000000F;
    if (temp_r5 >= 0x80000004) {
        goto block_28;
    }
    if (temp_r5 == 0x80000001) {
        goto block_30;
    }
    if (temp_r5 >= 0x80000001) {
        goto block_35;
    }
    goto block_32;
block_28:
    if (temp_r5 == 0x80000007) {
        goto block_35;
    }
    goto block_32;
block_30:
    var_r24 = 1;
    if ((s8) lbl_80386940 < 2) {
        goto block_35;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_80215C80, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_35;
block_32:
    if ((s8) lbl_80386940 < 2) {
        goto block_34;
    }
    __m2c_bw2 = (fn_801F75F0((u32) ((u8 *)&lbl_80215C80 + 0x2C), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
block_34:
    var_r24 = 2;
block_35:
    temp_r0_2 = M2C_FIELD(var_r27, u32 *, 0x14);
    if (temp_r0_2 == 0U) {
        goto block_43;
    }
    M2C_FIELD(var_r27, u32 *, 0x14) = (u32) (temp_r0_2 + arg0);
    temp_ret = fn_8016A574((s32) var_r27, 1);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_43;
    }
    temp_f2 = M2C_FIELD(temp_r3, f32 *, 4);
    if (fabs(temp_f2) < (f32) lbl_8038AC28) {
        goto block_39;
    }
    temp_f1 = lbl_8038AC30 / temp_f2;
    temp_f2_2 = fabs(temp_f1);
    M2C_FIELD(temp_r3, f32 *, 4) = temp_f1;
    if (!(temp_f2_2 < (f32) lbl_8038AC38)) {
        goto block_40;
    }
block_39:
    M2C_FIELD(temp_r3, f32 *, 4) = (f32) lbl_8038AC40;
block_40:
    temp_f2_3 = M2C_FIELD(temp_r3, f32 *, 8);
    var_f1 = fabs(temp_f2_3);
    if (var_f1 < (f32) lbl_8038AC28) {
        goto block_42;
    }
    var_f1 = lbl_8038AC30 / temp_f2_3;
    temp_f2_4 = fabs(var_f1);
    M2C_FIELD(temp_r3, f32 *, 8) = var_f1;
    if (!(temp_f2_4 < (f32) lbl_8038AC38)) {
        goto block_43;
    }
block_42:
    M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_8038AC40;
block_43:
    var_r29 += 1;
    var_r27 += 0x20;
loop_44:
    if (var_r29 < (s32) M2C_FIELD(var_r23, u8 *, 0x1B)) {
        goto block_12;
    }
    goto block_68;
block_46:
    M2C_FIELD(var_r23, u8 **, 0x20) = (u8 *) (M2C_FIELD(var_r23, u8 **, 0x20) + arg0);
    var_f1 = memcpy(&sp8, M2C_FIELD(var_r23, void **, 0x20), M2C_FIELD(var_r23, u8 *, 0x1B) * 0x28);
    if ((u8) M2C_FIELD(arg0, u8 *, 9) >= 2U) {
        goto block_53;
    }
    var_r6 = &sp8;
    var_r5_2 = 0;
    goto loop_52;
block_48:
    if ((u32) (M2C_FIELD(var_r6, s32 *, 0) & 0x0FFFFF00) != 0x200) {
        goto block_51;
    }
    if ((u8) M2C_FIELD(var_r6, u8 *, 0x22) < (u8) M2C_FIELD(var_r23, u8 *, 0x1A)) {
        goto block_51;
    }
    M2C_FIELD(var_r6, s32 *, 0) = 0x800001C1;
block_51:
    var_r5_2 += 1;
    var_r6 += 0x28;
loop_52:
    if (var_r5_2 < (s32) M2C_FIELD(var_r23, u8 *, 0x1B)) {
        goto block_48;
    }
block_53:
    var_r28 = M2C_FIELD(var_r23, void **, 0x20);
    var_r27_2 = &sp8;
    var_r29_2 = 0;
    goto loop_67;
block_54:
    M2C_FIELD(var_r28, s32 *, 0x10) = 0;
    M2C_FIELD(var_r28, u32 *, 0x14) = 0U;
    temp_r0_3 = M2C_FIELD(var_r27_2, u8 *, 0x20) & 0xF;
    if (temp_r0_3 == 0xF) {
        goto block_66;
    }
    if (temp_r0_3 == 0) {
        goto block_57;
    }
    goto block_63;
block_57:
    M2C_FIELD(var_r28, s32 *, 0x10) = (s32) (M2C_FIELD(var_r28, s32 *, 0x10) | 2);
    temp_r3_2 = fn_8015FFD4(0x18);
    M2C_FIELD(var_r28, u32 *, 0x14) = temp_r3_2;
    if (temp_r3_2 != 0) {
        goto block_59;
    }
loop_58:
    goto loop_58;
block_59:
    temp_r3_3 = M2C_FIELD(var_r28, u32 *, 0x14);
    M2C_FIELD(temp_r3_3, s32 *, 0) = 1;
    M2C_FIELD(temp_r3_3, f32 *, 4) = (f32) M2C_FIELD(var_r27_2, f32 *, 0x10);
    M2C_FIELD(temp_r3_3, f32 *, 8) = (f32) M2C_FIELD(var_r27_2, f32 *, 0x14);
    temp_f1_2 = lbl_8038AC30 / M2C_FIELD(temp_r3_3, f32 *, 4);
    M2C_FIELD(temp_r3_3, f32 *, 0xC) = temp_f1_2;
    if (!(temp_f1_2 < lbl_8038AC40)) {
        goto block_61;
    }
    M2C_FIELD(temp_r3_3, f32 *, 0xC) = (f32) lbl_8038AC40;
block_61:
    var_f1 = lbl_8038AC30 / M2C_FIELD(temp_r3_3, f32 *, 8);
    M2C_FIELD(temp_r3_3, f32 *, 0x10) = var_f1;
    if (!(var_f1 < lbl_8038AC40)) {
        goto block_66;
    }
    M2C_FIELD(temp_r3_3, f32 *, 0x10) = (f32) lbl_8038AC40;
    goto block_66;
block_63:
    M2C_FIELD(var_r28, s32 *, 0x10) = (s32) (M2C_FIELD(var_r28, s32 *, 0x10) | 1);
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_4 = fn_8015FFD4(0x18);
    M2C_FIELD(var_r28, u32 *, 0x14) = temp_r3_4;
    if (temp_r3_4 != 0) {
        goto block_65;
    }
loop_64:
    goto loop_64;
block_65:
    temp_r4_3 = M2C_FIELD(var_r28, u32 *, 0x14);
    M2C_FIELD(temp_r4_3, s32 *, 0) = 0;
    M2C_FIELD(temp_r4_3, f32 *, 4) = (f32) M2C_FIELD(var_r27_2, f32 *, 0x10);
    var_f1 = M2C_FIELD(var_r27_2, f32 *, 0x14);
    M2C_FIELD(temp_r4_3, f32 *, 8) = var_f1;
    M2C_FIELD(temp_r4_3, f32 *, 0xC) = (f32) lbl_8038AC44;
    M2C_FIELD(temp_r4_3, f32 *, 0x10) = (f32) lbl_8038AC44;
    M2C_FIELD(temp_r4_3, s32 *, 0x14) = (s32) (M2C_FIELD(var_r27_2, u8 *, 0x20) - 1);
block_66:
    var_r29_2 += 1;
    M2C_FIELD(var_r28, s32 *, 0) = (s32) M2C_FIELD(var_r27_2, s32 *, 0);
    M2C_FIELD(var_r28, s32 *, 4) = (s32) M2C_FIELD(var_r27_2, s32 *, 4);
    M2C_FIELD(var_r28, s32 *, 8) = (s32) M2C_FIELD(var_r27_2, s32 *, 8);
    M2C_FIELD(var_r28, s32 *, 0xC) = (s32) M2C_FIELD(var_r27_2, s32 *, 0xC);
    M2C_FIELD(var_r28, u8 *, 0x18) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x21);
    M2C_FIELD(var_r28, u8 *, 0x19) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x22);
    M2C_FIELD(var_r28, u8 *, 0x1A) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x23);
    M2C_FIELD(var_r28, u8 *, 0x1B) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x24);
    M2C_FIELD(var_r28, u8 *, 0x1C) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x25);
    M2C_FIELD(var_r28, u8 *, 0x1D) = (u8) M2C_FIELD(var_r27_2, u8 *, 0x26);
    temp_r0_4 = M2C_FIELD(var_r27_2, u8 *, 0x27);
    var_r27_2 += 0x28;
    M2C_FIELD(var_r28, u8 *, 0x1E) = temp_r0_4;
    var_r28 += 0x20;
loop_67:
    if (var_r29_2 < (s32) M2C_FIELD(var_r23, u8 *, 0x1B)) {
        goto block_54;
    }
block_68:
    temp_r0_5 = M2C_FIELD(var_r23, u32 *, 0x5C);
    if (temp_r0_5 > 0xFFFFFFU) {
        goto block_70;
    }
    if ((u16) temp_r0_5 != 1) {
        goto block_71;
    }
block_70:
    M2C_FIELD(var_r23, u32 *, 0x5C) = (u32) ((u32) M2C_FIELD(var_r23, u32 *, 0x5C) >> 0x10U);
block_71:
    if ((u32) M2C_FIELD(var_r23, u32 *, 0x5C) == 0) {
        goto block_73;
    }
    M2C_FIELD(var_r23, s32 *, 0x58) = (s32) (M2C_FIELD(var_r23, s32 *, 0x58) + arg0);
block_73:
    if ((u16) M2C_FIELD(var_r23, u16 *, 0x64) == 0) {
        goto block_75;
    }
    M2C_FIELD(var_r23, s32 *, 0x60) = (s32) (M2C_FIELD(var_r23, s32 *, 0x60) + arg0);
block_75:
    if ((u16) M2C_FIELD(var_r23, u16 *, 0x6C) == 0) {
        goto block_77;
    }
    M2C_FIELD(var_r23, s32 *, 0x68) = (s32) (M2C_FIELD(var_r23, s32 *, 0x68) + arg0);
block_77:
    if ((u16) M2C_FIELD(var_r23, u16 *, 0x74) == 0) {
        goto block_82;
    }
    M2C_FIELD(var_r23, s32 *, 0x70) = (s32) (M2C_FIELD(var_r23, s32 *, 0x70) + arg0);
    temp_r0_6 = M2C_FIELD(arg0, u8 *, 9);
    if ((s32) temp_r0_6 == 1) {
        goto block_81;
    }
    if ((s32) temp_r0_6 >= 1) {
        goto block_82;
    }
    goto block_82;
block_81:
    M2C_FIELD(var_r23, s32 *, 0x10) = (s32) (M2C_FIELD(var_r23, s32 *, 0x10) | 0x04000000);
block_82:
    M2C_FIELD(var_r23, s32 *, 0x78) = (s32) (M2C_FIELD(var_r23, s32 *, 0x78) + arg0);
    temp_r0_7 = M2C_FIELD(var_r23, void **, 0x24);
    if (temp_r0_7 == NULL) {
        goto block_88;
    }
    temp_r3_5 = temp_r0_7 + arg0;
    M2C_FIELD(var_r23, void **, 0x24) = temp_r3_5;
    if ((u16) M2C_FIELD(temp_r3_5, u16 *, 0x214) == 0) {
        goto block_85;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0x210) = (s32) (M2C_FIELD(temp_r3_5, s32 *, 0x210) + arg0);
block_85:
    if ((u16) M2C_FIELD(temp_r3_5, u16 *, 0x21C) == 0) {
        goto block_87;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0x218) = (s32) (M2C_FIELD(temp_r3_5, s32 *, 0x218) + arg0);
block_87:
    M2C_FIELD(temp_r3_5, s32 *, 0x220) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x228) = 0;
    M2C_FIELD(temp_r3_5, s8 *, 8) = 0;
    M2C_FIELD(temp_r3_5, s8 *, 9) = 0;
block_88:
    var_r26 += 1;
    var_r23 += 0x80;
loop_89:
    if (var_r26 < (s32) temp_r25) {
        goto block_3;
    }
    goto block_94;
block_91:
    if ((s8) lbl_80386940 < 1) {
        goto block_93;
    }
    fn_801F75F0((u32) ((u8 *)&lbl_80215C80 + 0x54), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_93:
    return -1U;
block_94:
    DCFlushRange((void *) arg0, M2C_FIELD(arg0, s32 *, 4));
    return var_r24;
}

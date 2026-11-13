#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern const f32 lbl_8038AC80;
extern const f32 lbl_8038AC8C;

u32 fn_801677F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK sp10;
    M2C_UNK *var_r3;
    s16 *var_r23;
    s16 *var_r6_2;
    s16 *var_r6_3;
    s16 var_r22;
    s16 var_r31;
    s16 var_r3_2;
    s16 var_r6;
    s32 temp_r0_3;
    s32 temp_r3_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r5;
    u32 temp_r0_2;
    u32 temp_r9;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r28;
    u32 var_r6_4;
    u8 *var_r29;
    u8 temp_r0;
    u8 temp_r30;
    u8 temp_r5;
    u8 temp_r5_3;
    u8 temp_r5_4;
    void *temp_r3;
    void *temp_r5_2;
    u8 *temp_r7;

    u8 *spA;
    u8 *sp8;
    var_r6 = 0;
    var_r3 = &sp10;
    temp_r7 = M2C_FIELD(arg0, void **, 0x24);
    var_r28 = M2C_FIELD(arg0, u32 *, 0x60);
    var_r29 = M2C_FIELD(temp_r7, u8 **, 0x210);
    goto loop_5;
block_1:
    temp_r5 = *(temp_r7 + var_r6);
    if ((s8) temp_r5 >= 0) {
        goto block_3;
    }
    M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_8038AC8C;
    M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0xC) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x10) = (f32) lbl_8038AC8C;
    M2C_FIELD(var_r3, f32 *, 0x14) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x18) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x20) = (f32) lbl_8038AC8C;
    M2C_FIELD(var_r3, f32 *, 0x24) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x28) = (f32) lbl_8038AC80;
    M2C_FIELD(var_r3, f32 *, 0x2C) = (f32) lbl_8038AC80;
    goto block_4;
block_3:
    temp_r5_2 = (void *) (arg1 + ((s8) temp_r5 << 6));
    M2C_FIELD(var_r3, f32 *, 0) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0);
    M2C_FIELD(var_r3, f32 *, 4) = (f32) M2C_FIELD(temp_r5_2, f32 *, 4);
    M2C_FIELD(var_r3, f32 *, 8) = (f32) M2C_FIELD(temp_r5_2, f32 *, 8);
    M2C_FIELD(var_r3, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x10);
    M2C_FIELD(var_r3, f32 *, 0x10) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x14);
    M2C_FIELD(var_r3, f32 *, 0x14) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x18);
    M2C_FIELD(var_r3, f32 *, 0x18) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x20);
    M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x24);
    M2C_FIELD(var_r3, f32 *, 0x20) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x28);
    M2C_FIELD(var_r3, f32 *, 0x24) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x30);
    M2C_FIELD(var_r3, f32 *, 0x28) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x34);
    M2C_FIELD(var_r3, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x38);
block_4:
    var_r3 += 0x30;
    var_r6 += 1;
loop_5:
    if (var_r6 < 8) {
        goto block_1;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x24);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 9) != 0) {
        goto block_8;
    }
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8017528C();
    var_r26 = temp_r3_2;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x220) = temp_r3_2;
    fn_80175298(var_r26 + (M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4));
    fn_801818A4();
    goto block_9;
block_8:
    var_r26 = M2C_FIELD(temp_r3, s32 *, 0x220);
block_9:
    var_r27 = var_r26;
    ((s32)0);
    ((s32)0);
    goto loop_36;
block_10:
    temp_r0 = M2C_FIELD(var_r29, u8 *, 0);
    var_r3_2 = 0;
    temp_r30 = M2C_FIELD(var_r29, u8 *, 1);
    var_r29 += 2;
    if (temp_r0 <= 0) {
        goto block_18;
    }
    if ((s16) temp_r0 <= 8) {
        goto block_15;
    }
    var_r6_2 = (short *) (&sp8[0]);
    goto loop_14;
block_13:
    var_r3_2 += 8;
    M2C_FIELD(var_r6_2, s16 *, 0) = (s16) M2C_FIELD(var_r29, u8 *, 0);
    M2C_FIELD(var_r6_2, s16 *, 2) = (s16) M2C_FIELD(var_r29, u8 *, 1);
    M2C_FIELD(var_r6_2, s16 *, 4) = (s16) M2C_FIELD(var_r29, u8 *, 2);
    M2C_FIELD(var_r6_2, s16 *, 6) = (s16) M2C_FIELD(var_r29, u8 *, 3);
    M2C_FIELD(var_r6_2, s16 *, 8) = (s16) M2C_FIELD(var_r29, u8 *, 4);
    M2C_FIELD(var_r6_2, s16 *, 0xA) = (s16) M2C_FIELD(var_r29, u8 *, 5);
    M2C_FIELD(var_r6_2, s16 *, 0xC) = (s16) M2C_FIELD(var_r29, u8 *, 6);
    temp_r5_3 = M2C_FIELD(var_r29, u8 *, 7);
    var_r29 += 8;
    M2C_FIELD(var_r6_2, s16 *, 0xE) = (s16) temp_r5_3;
    var_r6_2 += 0x10;
loop_14:
    if (var_r3_2 < (s16) (temp_r0 - 8)) {
        goto block_13;
    }
block_15:
    var_r6_3 = (short *) (&(&sp8[0])[var_r3_2]);
    goto loop_17;
block_16:
    temp_r5_4 = *var_r29;
    var_r3_2 += 1;
    var_r29 += 1;
    *var_r6_3 = (s16) temp_r5_4;
    var_r6_3 += 2;
loop_17:
    if (var_r3_2 < (s16) temp_r0) {
        goto block_16;
    }
block_18:
    var_r31 = 2;
    if ((s16) temp_r30 <= 1) {
        goto block_20;
    }
    var_r31 = (s16) temp_r30;
block_20:
    if ((s16) temp_r0 == 2) {
        goto block_25;
    }
    if ((s16) temp_r0 >= 2) {
        goto block_26;
    }
    if ((s16) temp_r0 >= 1) {
        goto block_24;
    }
    goto block_26;
block_24:
    fn_8016EE74((u32) (&sp10 + (sp8[0] * 0x30)), var_r28, (u32) var_r27, (u32) var_r31, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_35;
block_25:
    temp_r9 = sp8[0] * 0x30;
    fn_8016EF80((u32) (&sp10 + temp_r9), (u32) (&sp10 + ((u32) spA * 0x30)), (u32) var_r29, var_r28, (u32) var_r27, (u32) var_r31, temp_r9, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r29 += (s16) temp_r30 * 2;
    goto block_35;
block_26:
    var_r5 = var_r27;
    var_r6_4 = (s16) temp_r30 * 3;
    if (var_r6_4 == 0) {
        goto block_32;
    }
    temp_r0_2 = var_r6_4 >> 3U;
    var_ctr = temp_r0_2;
    if (temp_r0_2 == 0) {
        goto block_30;
    }
loop_28:
    M2C_FIELD(var_r5, s32 *, 0) = 0;
    M2C_FIELD(var_r5, s32 *, 4) = 0;
    M2C_FIELD(var_r5, s32 *, 8) = 0;
    M2C_FIELD(var_r5, s32 *, 0xC) = 0;
    M2C_FIELD(var_r5, s32 *, 0x10) = 0;
    M2C_FIELD(var_r5, s32 *, 0x14) = 0;
    M2C_FIELD(var_r5, s32 *, 0x18) = 0;
    M2C_FIELD(var_r5, s32 *, 0x1C) = 0;
    var_r5 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_28;
    }
    var_r6_4 &= 7;
    if (var_r6_4 == 0) {
        goto block_32;
    }
block_30:
    var_ctr_2 = var_r6_4;
loop_31:
    M2C_FIELD(var_r5, M2C_UNK *, 0) = 0;
    var_r5 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_31;
    }
block_32:
    var_r23 = (short *) (&sp8[0]);
    var_r22 = 0;
    goto loop_34;
block_33:
    fn_8016F1AC((u32) (&sp10 + (*var_r23 * 0x30)), (u32) (u16) var_r31, var_r28, (u32) var_r27, (u32) var_r29, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r29 += var_r31;
    var_r23 += 2;
    var_r22 += 1;
loop_34:
    if (var_r22 < (s16) temp_r0) {
        goto block_33;
    }
block_35:
    temp_r0_3 = (s16) temp_r30 * 0xC;
    var_r28 += temp_r0_3;
    var_r27 += temp_r0_3;
loop_36:
    if ((u8) M2C_FIELD(var_r29, u8 *, 0) != 0) {
        goto block_10;
    }
    DCFlushRange((void *) var_r26, M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4);
    ((s32)0);
    ((s32)0);
    return 0x70000U;
}

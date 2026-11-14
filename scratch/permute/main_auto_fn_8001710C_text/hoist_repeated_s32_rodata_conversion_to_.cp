#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK DCFlushRange(void *, void *);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A598(M2C_UNK, void *);
extern "C" M2C_UNK fn_80160A74(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80160D38(M2C_UNK, M2C_UNK, void *);
extern "C" M2C_UNK fn_80160E14(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80221C7C;
__declspec(section ".data") extern M2C_UNK lbl_8029AB30;
extern "C" s32 lbl_80385BD8;
extern "C" s32 lbl_80385BDC;
extern "C" s32 lbl_80385BE4;
extern "C" s32 lbl_80385BE8;
extern "C" s32 lbl_80385BEC;
extern "C" const f32 lbl_80386D38;

extern "C" s32 fn_8001710C(s32 arg0) {
    M2C_UNK sp18;
    f32 sp14;
    M2C_UNK sp8;
    s16 *var_r26;
    s16 temp_r27_2;
    s32 *temp_r8_2;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r9;
    s32 var_ctr_2;
    s32 var_r29;
    s32 var_r3;
    s32 var_r7;
    u32 temp_r0;
    u32 var_ctr;
    void *temp_r27;
    void *temp_r8;
    void *temp_r8_3;
    void *temp_r8_4;
    void *temp_r8_5;
    u8 *var_r25;
    u8 *var_r9;

    u8 *sp2C;
    u8 *sp50;
    if ((s32) lbl_80385BEC > 0) {
        goto block_2;
    }
    return -1;
block_2:
    var_r29 = 0;
    fn_8001A598(arg0,(void *)(&sp18));
    if ((u32) sp50 != 3) {
        goto block_39;
    }
  var_r26 = (short *) (*((u8 *)&lbl_80221C7C + (M2C_FIELD(&lbl_8029AB30, s32 *, 0x4D8) * 4)));
   temp_r27 = (void *) (lbl_80385BDC + lbl_80385BE4);
    DCFlushRange((void *)((void *)(M2C_UNK)(temp_r27)),(void *)((void *)(M2C_UNK)(sp2C)));
    var_r25 = (unsigned char *) (temp_r27);
    goto loop_36;
block_4:
    if (temp_r3 >= 0) {
        goto block_6;
    }
    var_r25 += 0x20;
    goto block_35;
block_6:
    if ((u32) temp_r3 <= 0x20U) {
        goto block_34;
    }
    if (fn_80160A74((s32) (var_r25 + 0x20), (s32) temp_r27_2) >= 0) {
        goto block_9;
    }
    lbl_80385BE8 |= 0x20;
    goto block_33;
block_9:
    if (temp_r27_2 == 0x1570) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x1570) {
        goto block_21;
    }
    if (temp_r27_2 == 0x1563) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x1563) {
        goto block_17;
    }
    if (temp_r27_2 == 0x14CA) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x14CA) {
        goto block_33;
    }
    if (temp_r27_2 == 0x14C7) {
        goto block_31;
    }
    goto block_33;
block_17:
    if (temp_r27_2 == 0x1569) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x1569) {
        goto block_33;
    }
    if (temp_r27_2 == 0x1566) {
        goto block_31;
    }
    goto block_33;
block_21:
    if (temp_r27_2 == 0x157C) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x157C) {
        goto block_27;
    }
    if (temp_r27_2 == 0x1578) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x1578) {
        goto block_33;
    }
    if (temp_r27_2 == 0x1574) {
        goto block_31;
    }
    goto block_33;
block_27:
    if (temp_r27_2 == 0x1599) {
        goto block_31;
    }
    if (temp_r27_2 >= 0x1599) {
        goto block_33;
    }
    if (temp_r27_2 == 0x1581) {
        goto block_31;
    }
    goto block_33;
block_31:
    if (fn_80160E14((u32) temp_r27_2, -1U, (u32) &sp8) == 0) {
        goto block_33;
    }
    sp14 *= lbl_80386D38;
    fn_80160D38((s32) temp_r27_2,-1,(void *)(&sp8));
block_33:
    var_r25 += M2C_FIELD(var_r25, s32 *, 4);
    goto block_35;
block_34:
    var_r25 += temp_r3;
block_35:
    var_r26 += 2;
loop_36:
    temp_r3 = M2C_FIELD(var_r25, s32 *, 4);
    if (temp_r3 == 0) {
        goto block_38;
    }
    temp_r27_2 = *var_r26;
    if (temp_r27_2 >= 0) {
        goto block_4;
    }
block_38:
    temp_r9 = lbl_80385BD8 * 4;
    *((u8 *)&lbl_8029AB30 + 0x260 + temp_r9) = M2C_FIELD(&lbl_8029AB30, s32 *, 0x4D8);
    *((u8 *)&lbl_8029AB30 + 0x39C + temp_r9) = lbl_80385BE4;
    lbl_80385BE4 += (int) sp2C;
    lbl_80385BD8 += 1;
    goto block_40;
block_39:
    var_r29 = -1;
    lbl_80385BE8 |= 0x81;
block_40:
    if (a = (s32) lbl_80385BEC;   /* once, before the first call that uses it */ <= 0) {
        goto block_48;
    }
    temp_r4 = lbl_80385BEC - 1;
    var_r9 = (u8 *)&lbl_8029AB30 + 0x4D8;
    var_r7 = 0;
    var_r3 = temp_r4;
    if (temp_r4 <= 0) {
        goto block_47;
    }
    temp_r0 = (u32) temp_r4 >> 2U;
    *((s32 *) &var_ctr) = temp_r0;
    if (temp_r0 == 0) {
        goto block_45;
    }
loop_43:
    temp_r8 = (u8 *)&lbl_8029AB30 + 0x4D8 + ((var_r7 + 1) * 0x14);
    M2C_FIELD(var_r9, s32 *, 0) = (s32) M2C_FIELD(temp_r8, s32 *, 0);
    M2C_FIELD(var_r9, s32 *, 4) = (s32) M2C_FIELD(temp_r8, s32 *, 4);
    M2C_FIELD(var_r9, s32 *, 8) = (s32) M2C_FIELD(temp_r8, s32 *, 8);
    M2C_FIELD(var_r9, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8, s32 *, 0xC);
    temp_r8_2 = (int *) ((u8 *)&lbl_8029AB30 + 0x4D8 + ((var_r7 + 2) * 0x14));
    M2C_FIELD(var_r9, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8, s32 *, 0x10);
    temp_r5 = (var_r7 + 3) * 0x14;
    temp_r6 = var_r7 + 4;
    temp_r0_2 = M2C_FIELD(temp_r8_2, s32 *, 0);
    var_r7 += 4;
    M2C_FIELD(var_r9, s32 *, 0x14) = temp_r0_2;
    M2C_FIELD(var_r9, s32 *, 0x18) = (s32) M2C_FIELD(temp_r8_2, s32 *, 4);
    M2C_FIELD(var_r9, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r8_2, s32 *, 8);
    M2C_FIELD(var_r9, s32 *, 0x20) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0xC);
    temp_r8_3 = (u8 *)&lbl_8029AB30 + 0x4D8 + temp_r5;
    M2C_FIELD(var_r9, s32 *, 0x24) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0x10);
    M2C_FIELD(var_r9, s32 *, 0x28) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0);
    M2C_FIELD(var_r9, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r8_3, s32 *, 4);
    M2C_FIELD(var_r9, s32 *, 0x30) = (s32) M2C_FIELD(temp_r8_3, s32 *, 8);
    M2C_FIELD(var_r9, s32 *, 0x34) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0xC);
    temp_r8_4 = (u8 *)&lbl_8029AB30 + 0x4D8 + (temp_r6 * 0x14);
    M2C_FIELD(var_r9, s32 *, 0x38) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0x10);
    M2C_FIELD(var_r9, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r8_4, s32 *, 0);
    M2C_FIELD(var_r9, s32 *, 0x40) = (s32) M2C_FIELD(temp_r8_4, s32 *, 4);
    M2C_FIELD(var_r9, s32 *, 0x44) = (s32) M2C_FIELD(temp_r8_4, s32 *, 8);
    M2C_FIELD(var_r9, s32 *, 0x48) = (s32) M2C_FIELD(temp_r8_4, s32 *, 0xC);
    M2C_FIELD(var_r9, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r8_4, s32 *, 0x10);
    var_r9 += 0x50;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_43;
    }
    var_r3 &= 3;
    if (var_r3 == 0) {
        goto block_47;
    }
block_45:
    var_ctr_2 = var_r3;
loop_46:
    temp_r5_2 = (var_r7 + 1) * 0x14;
    var_r7 += 1;
    temp_r8_5 = (u8 *)&lbl_8029AB30 + 0x4D8 + temp_r5_2;
    M2C_FIELD(var_r9, s32 *, 0) = (s32) M2C_FIELD(temp_r8_5, s32 *, 0);
    M2C_FIELD(var_r9, s32 *, 4) = (s32) M2C_FIELD(temp_r8_5, s32 *, 4);
    M2C_FIELD(var_r9, s32 *, 8) = (s32) M2C_FIELD(temp_r8_5, s32 *, 8);
    M2C_FIELD(var_r9, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8_5, s32 *, 0xC);
    M2C_FIELD(var_r9, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8_5, s32 *, 0x10);
    var_r9 += 0x14;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_46;
    }
block_47:
    lbl_80385BEC = temp_r4;
block_48:
    return var_r29;
}

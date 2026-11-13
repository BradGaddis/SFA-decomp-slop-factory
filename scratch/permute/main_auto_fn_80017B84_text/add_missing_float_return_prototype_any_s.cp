#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A050(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001A0C8(M2C_UNK);
extern "C" M2C_UNK fn_80160A74(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80160D38(M2C_UNK, M2C_UNK, void *);
extern "C" M2C_UNK fn_80160E14(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017AF20(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8021D350;
__declspec(section ".data") extern s32 lbl_8029AD90;
__declspec(section ".data") extern M2C_UNK lbl_8029AECC;
extern "C" s32 lbl_80385BD8;
extern "C" s32 lbl_80385BDC;
extern "C" s32 lbl_80385BE0;
extern "C" s32 lbl_80385BE4;
extern "C" s32 lbl_80385BE8;
extern "C" s32 lbl_80385BEC;
extern "C" s32 lbl_80385BF0;
extern "C" const f32 lbl_80386D38;

extern "C" u32 fn_80017B84(u32 arg0) {
    f32 sp14;
    M2C_UNK sp8;
    s16 *var_r29;
    s32 temp_r27_2;
    s16 temp_r27_4;
    s32 *var_r3;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_ctr;
    s32 var_r26;
    u8 *temp_r27_3;
    u8 *temp_r30;

    if ((s32) lbl_80385BEC <= 0) {
        goto block_2;
    }
    return -1U;
block_2:
    if ((s32) arg0 < 0) {
        goto block_4;
    }
    if ((s32) arg0 < 0x4F) {
        goto block_5;
    }
block_4:
    lbl_80385BE8 = 1;
    return -1U;
block_5:
    if ((s32) lbl_80385BD8 < 0x4F) {
        goto block_7;
    }
    lbl_80385BE8 = 2;
    return -1U;
block_7:
    var_r3 = &lbl_8029AD90;
    var_ctr = lbl_80385BD8;
    if ((s32) lbl_80385BD8 <= 0) {
        goto block_11;
    }
loop_8:
    if ((s32) arg0 != (s32) *var_r3) {
        goto block_10;
    }
    return 1U;
block_10:
    var_r3 += 4;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
block_11:
    temp_r31 = arg0 * 4;
    temp_r30 = (u8 *)&lbl_8021D350 + 0x4BA4;
    temp_r26 = lbl_80385BDC + lbl_80385BE4;
    temp_r27 = (fn_8001A0C8(*(temp_r30 + temp_r31)) + 0x1F) & 0xFFFFFFE0;
    if (temp_r27 <= 0) {
        goto block_19;
    }
    if (temp_r27 >= (s32) (lbl_80385BE0 - lbl_80385BE4)) {
        goto block_19;
    }
    if (temp_r27 != (s32) (fn_8001A050(*(temp_r30 + temp_r31), temp_r26, temp_r27) - temp_r26)) {
        goto block_18;
    }
    temp_r27_2 = M2C_FIELD(temp_r26, s16 *, 6);
    if (temp_r27_2 <= 0) {
        goto block_20;
    }
    /* add `extern f32 fn_8017AF20(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8017AF20((u32) temp_r26, 0U, 0U, arg0 + 2);
    if (temp_r3 < 0) {
        goto block_17;
    }
    if (temp_r3 == temp_r27_2) {
        goto block_20;
    }
block_17:
    lbl_80385BE8 = 4;
    return -1U;
block_18:
    lbl_80385BE8 = 8;
    return -1U;
block_19:
    lbl_80385BE8 = 0x10;
    return -1U;
block_20:
    temp_r27_3 = (u8 *)&lbl_8021D350 + 0x4A68;
    var_r29 = (short *) (*((u8 *)&lbl_8021D350 + 0x492C + temp_r31));
    var_r26 = lbl_80385BDC + lbl_80385BE4;
    temp_r30_2 = (fn_8001A0C8(*(temp_r27_3 + temp_r31)) + 0x1F) & 0xFFFFFFE0;
    if (temp_r30_2 <= 0) {
        goto block_60;
    }
    if (temp_r30_2 >= (s32) (lbl_80385BE0 - lbl_80385BE4)) {
        goto block_60;
    }
    if (temp_r30_2 != (s32) (fn_8001A050(*(temp_r27_3 + temp_r31), var_r26, temp_r30_2) - var_r26)) {
        goto block_59;
    }
    goto loop_56;
block_24:
    if (temp_r3_2 >= 0) {
        goto block_26;
    }
    var_r26 += 0x20;
    goto block_55;
block_26:
    if ((u32) temp_r3_2 <= 0x20U) {
        goto block_54;
    }
    if (fn_80160A74(var_r26 + 0x20, (s32) temp_r27_4) >= 0) {
        goto block_29;
    }
    lbl_80385BE8 |= 0x20;
    goto block_53;
block_29:
    if (temp_r27_4 == 0x1570) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x1570) {
        goto block_41;
    }
    if (temp_r27_4 == 0x1563) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x1563) {
        goto block_37;
    }
    if (temp_r27_4 == 0x14CA) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x14CA) {
        goto block_53;
    }
    if (temp_r27_4 == 0x14C7) {
        goto block_51;
    }
    goto block_53;
block_37:
    if (temp_r27_4 == 0x1569) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x1569) {
        goto block_53;
    }
    if (temp_r27_4 == 0x1566) {
        goto block_51;
    }
    goto block_53;
block_41:
    if (temp_r27_4 == 0x157C) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x157C) {
        goto block_47;
    }
    if (temp_r27_4 == 0x1578) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x1578) {
        goto block_53;
    }
    if (temp_r27_4 == 0x1574) {
        goto block_51;
    }
    goto block_53;
block_47:
    if (temp_r27_4 == 0x1599) {
        goto block_51;
    }
    if (temp_r27_4 >= 0x1599) {
        goto block_53;
    }
    if (temp_r27_4 == 0x1581) {
        goto block_51;
    }
    goto block_53;
block_51:
    if (fn_80160E14((u32) temp_r27_4, -1U, (u32) &sp8) == 0) {
        goto block_53;
    }
    sp14 *= lbl_80386D38;
    fn_80160D38((s32) temp_r27_4,-1,(void *)(&sp8));
block_53:
    var_r26 += M2C_FIELD(var_r26, s32 *, 4);
    goto block_55;
block_54:
    var_r26 += temp_r3_2;
block_55:
    var_r29 += 2;
loop_56:
    temp_r3_2 = M2C_FIELD(var_r26, s32 *, 4);
    if (temp_r3_2 == 0) {
        goto block_58;
    }
    temp_r27_4 = *var_r29;
    if (temp_r27_4 >= 0) {
        goto block_24;
    }
block_58:
    temp_r3_3 = lbl_80385BE4 + temp_r30_2;
    (&lbl_8029AD90)[lbl_80385BD8] = (s32) arg0;
    *((u8 *)&lbl_8029AECC + (lbl_80385BD8 * 4)) = lbl_80385BE4;
    *((s32 *) &lbl_80385BE4) = temp_r3_3;
    lbl_80385BF0 = temp_r3_3;
    lbl_80385BD8 += 1;
    goto block_61;
block_59:
    lbl_80385BE8 |= 0x40;
    return -1U;
block_60:
    lbl_80385BE8 |= 0x7F;
    return -1U;
block_61:
    return 0U;
}

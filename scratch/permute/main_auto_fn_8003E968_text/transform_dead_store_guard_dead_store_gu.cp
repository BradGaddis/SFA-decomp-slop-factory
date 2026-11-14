#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CE38(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003DB74(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern u32 lbl_802B2B00;
extern "C" s32 lbl_80385B10;
extern "C" s32 lbl_80385B14;
extern "C" s32 lbl_80385D38;
extern "C" s32 lbl_80385D3C;
extern "C" f32 lbl_80385D40;
extern "C" u32 lbl_80385D44;
extern "C" s32 lbl_80385D48;
extern "C" const f32 lbl_80387540;
extern "C" const f32 lbl_80387544;
extern "C" const f32 lbl_80387548;

    extern M2C_UNK fn_8003ED20;
    extern M2C_UNK fn_8003ED3C;
    extern M2C_UNK fn_8003F1D4;
    extern M2C_UNK fn_8003F224;
    extern M2C_UNK fn_8003FB88;
    extern M2C_UNK fn_8003FB94;
    extern M2C_UNK fn_8003ECE4;
    extern M2C_UNK fn_8003ECF8;
extern "C" u32 fn_8003E968(u32 arg0, u32 arg1) {
    s32 var_r28;
    u32 *var_r30;
    u32 temp_r25;
    u32 temp_r25_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;

    lbl_80385D38 = 0;
    lbl_80385D40 = lbl_80387544;
    lbl_80385B10 = 0;
    lbl_80385B14 = 0;
    M2C_FIELD(&lbl_802B2B00, u32 *, 0) = 0;
    M2C_FIELD(&lbl_802B2B00, s32 *, 4) = 0;
    M2C_FIELD(&lbl_802B2B00, s32 *, 8) = 0;
    M2C_FIELD(&lbl_802B2B00, s32 *, 0xC) = 0;
    if (M2C_FIELD(&lbl_802B2B00, s32 *, 0xC)) M2C_FIELD(&lbl_802B2B00, s32 *, 0x10) = 0;
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x38);
    if (temp_r3_2 == 0) {
        goto block_16;
    }
    var_r28 = 0;
    M2C_FIELD(temp_r3_2, u32 *, 0x24) = (u32) fn_8003ECF8;
    var_r30 = &lbl_802B2B00;
    M2C_FIELD(temp_r3_2, u32 *, 0x28) = (u32) fn_8003ECE4;
loop_2:
    if (var_r28 >= 4) {
        goto block_9;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r28))) {
        goto block_14;
    }
    if (var_r28 >= 5) {
        goto block_14;
    }
    temp_r25 = *var_r30;
    if (temp_r25 == 0) {
        goto block_7;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r25);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r25);
block_7:
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_2, -1, 0x270);
    if (temp_r3_3 == 0) {
        goto block_14;
    }
    *var_r30 = temp_r3_3;
    fn_8003DB74(temp_r3_3 + 0x40);
    M2C_FIELD(temp_r3_3, s32 *, 0x110) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x114) = var_r28;
    M2C_FIELD(temp_r3_3, u32 *, 0x118) = arg1;
    M2C_FIELD(temp_r3_3, f32 *, 0x128) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, f32 *, 0x124) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, f32 *, 0x120) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, s32 *, 0x138) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x134) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x130) = 0;
    M2C_FIELD(temp_r3_3, f32 *, 0x13C) = (f32) lbl_80387548;
    M2C_FIELD(temp_r3_3, f32 *, 0x140) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_3, f32 *, 0x15C) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_3, f32 *, 0x160) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, s32 *, 0x164) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x170) = 0;
    M2C_FIELD(temp_r3_3, f32 *, 0x218) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, f32 *, 0x214) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, f32 *, 0x210) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, s32 *, 0x228) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x224) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x220) = 0;
    M2C_FIELD(temp_r3_3, f32 *, 0x22C) = (f32) lbl_80387548;
    M2C_FIELD(temp_r3_3, f32 *, 0x230) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_3, f32 *, 0x244) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, f32 *, 0x240) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_3, s32 *, 0x24C) = -1;
    M2C_FIELD(temp_r3_3, s32 *, 0x264) = 0;
    M2C_FIELD(temp_r3_3, u32 *, 0x20) = (u32) fn_8003F224;
    M2C_FIELD(temp_r3_3, u32 *, 0x24) = (u32) fn_8003F1D4;
    M2C_FIELD(temp_r3_3, u32 *, 0x2C) = (u32) fn_8003ED3C;
    M2C_FIELD(temp_r3_3, u32 *, 0x28) = (u32) fn_8003ED20;
    fn_8003CE38((void *)((void *) temp_r3_3),1,1);
    goto block_14;
block_9:
    if (var_r28 >= 5) {
        goto block_14;
    }
    temp_r25_2 = *var_r30;
    if (temp_r25_2 == 0) {
        goto block_12;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r25_2);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r25_2);
block_12:
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_2, -1, 0x270);
    if (temp_r3_4 == 0) {
        goto block_14;
    }
    *var_r30 = temp_r3_4;
    fn_8003DB74(temp_r3_4 + 0x40);
    M2C_FIELD(temp_r3_4, s32 *, 0x110) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x114) = var_r28;
    M2C_FIELD(temp_r3_4, u32 *, 0x118) = arg1;
    M2C_FIELD(temp_r3_4, f32 *, 0x128) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, f32 *, 0x124) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, f32 *, 0x120) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, s32 *, 0x138) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x134) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x130) = 0;
    M2C_FIELD(temp_r3_4, f32 *, 0x13C) = (f32) lbl_80387548;
    M2C_FIELD(temp_r3_4, f32 *, 0x140) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_4, f32 *, 0x15C) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_4, f32 *, 0x160) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, s32 *, 0x164) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x170) = 0;
    M2C_FIELD(temp_r3_4, f32 *, 0x218) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, f32 *, 0x214) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, f32 *, 0x210) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, s32 *, 0x228) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x224) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x220) = 0;
    M2C_FIELD(temp_r3_4, f32 *, 0x22C) = (f32) lbl_80387548;
    M2C_FIELD(temp_r3_4, f32 *, 0x230) = (f32) lbl_80387540;
    M2C_FIELD(temp_r3_4, f32 *, 0x244) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, f32 *, 0x240) = (f32) lbl_80387544;
    M2C_FIELD(temp_r3_4, s32 *, 0x24C) = -1;
    M2C_FIELD(temp_r3_4, s32 *, 0x264) = 0;
    M2C_FIELD(temp_r3_4, u32 *, 0x20) = (u32) fn_8003F224;
    M2C_FIELD(temp_r3_4, u32 *, 0x24) = (u32) fn_8003F1D4;
    M2C_FIELD(temp_r3_4, u32 *, 0x2C) = (u32) fn_8003ED3C;
    M2C_FIELD(temp_r3_4, u32 *, 0x28) = (u32) fn_8003ED20;
    fn_8003CE38((void *)((void *) temp_r3_4),1,1);
block_14:
    var_r28 += 1;
    var_r30 += 4;
    if (var_r28 < 5) {
        goto loop_2;
    }
    lbl_80385D3C = (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
block_16:
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x178);
    if (temp_r3 == 0) {
        goto block_18;
    }
    M2C_FIELD(temp_r3, u32 *, 0x24) = (u32) fn_8003FB94;
    M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_8003FB88;
    lbl_80385D44 = temp_r3;
    lbl_80385D48 = 0;
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x178) = temp_r3;
block_18:
    return temp_r3;
}

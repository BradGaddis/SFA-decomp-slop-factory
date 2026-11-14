#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800F511C(M2C_UNK);
extern "C" M2C_UNK fn_800F587C(M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

extern "C" u32 memcpy(M2C_UNK, M2C_UNK, M2C_UNK);                        /* extern */
__declspec(section ".data") extern s32 lbl_802D3FE0;
__declspec(section ".data") extern s32 lbl_802D4820;
extern "C" s32 lbl_803862A8;
extern "C" s32 lbl_803862AC;
extern "C" s32 lbl_803862B0;
extern "C" s32 lbl_803862B4;
extern "C" s32 lbl_803862B8;
extern "C" s32 lbl_803862BC;
extern "C" s32 lbl_803862C0;
extern "C" s32 lbl_803862C4;
extern "C" s32 lbl_803862CC;

extern "C" u32 fn_800F562C(u32 arg0) {
    s32 spC;
    s32 sp8;
    s32 *temp_r29;
    s32 *var_r29;
    s32 temp_r30;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r28_4;
    s32 var_r28_5;
    s32 var_r29_2;
    s32 var_r29_3;
    u32 var_r31;
    u32 var_r31_2;
    u32 var_r31_3;
    u32 var_r31_4;
    u32 var_r3;

    memcpy( (M2C_UNK)(&lbl_803862C4) , arg0, 4);
    var_r28 = 0;
    var_r29 = &lbl_802D4820;
    var_r31 = arg0 + 4;
    goto loop_2;
block_1:
    memcpy( (M2C_UNK)((void *)(M2C_UNK)(var_r29)) , var_r31, 0xA0);
    var_r31 += 0xA0;
    var_r29 += 0xA0;
    var_r28 += 1;
loop_2:
    if (var_r28 < (s32) lbl_803862C4) {
        goto block_1;
    }
    memcpy( (M2C_UNK)(&lbl_803862B0) , var_r31, 4);
    var_r31_2 = var_r31 + 4;
    fn_80160030( (M2C_UNK)(lbl_803862B8) );
    lbl_803862B8 = fn_8015FFD4( (M2C_UNK)(lbl_803862B0 * 0x4C) );
    var_r28_2 = 0;
    var_r29_2 = 0;
    goto loop_5;
block_4:
    memcpy( (M2C_UNK)(lbl_803862B8 + var_r29_2) , var_r31_2, 0x4C);
    var_r31_2 += 0x4C;
    var_r29_2 += 0x4C;
    var_r28_2 += 1;
loop_5:
    if (var_r28_2 < (s32) lbl_803862B0) {
        goto block_4;
    }
    memcpy( (M2C_UNK)(&lbl_803862AC) , var_r31_2, 4);
    var_r31_3 = var_r31_2 + 4;
    lbl_803862A8 = lbl_803862AC + 9;
    fn_80160030( (M2C_UNK)(lbl_803862B4) );
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    lbl_803862B4 = fn_8015FFD4( (M2C_UNK)(lbl_803862A8 * 4) );
    var_r28_3 = 0;
    var_r29_3 = 0;
    goto loop_8;
block_7:
    *((s32 *) &temp_r30) = lbl_803862B4;
    memcpy( (M2C_UNK)(&sp8) , var_r31_3, 4);
    var_r28_3 += 1;
    var_r31_3 += (var_r31_3 + 4) - var_r31_3;
    M2C_FIELD(temp_r30 + var_r29_3, M2C_UNK *, 0) = lbl_803862B8 + (sp8 * 0x4C);
    var_r29_3 += 4;
loop_8:
    if (var_r28_3 < (s32) lbl_803862AC) {
        goto block_7;
    }
    memcpy( (M2C_UNK)(&lbl_803862BC) , var_r31_3, 4);
    var_r31_4 = var_r31_3 + 4;
    fn_80160030( (M2C_UNK)(lbl_803862C0) );
    lbl_803862C0 = fn_8015FFD4( (M2C_UNK)(lbl_803862BC * 0xF0) );
    var_r27 = 0;
    var_r28_4 = 0;
    goto loop_11;
block_10:
    temp_r29 = (int *) (lbl_803862C0 + var_r28_4);
    memcpy( (M2C_UNK)((void *)(M2C_UNK)(temp_r29)) , var_r31_4, 0xF0);
    var_r28_4 += 0xF0;
    var_r27 += 1;
    var_r31_4 += (var_r31_4 + 0xF0) - var_r31_4;
    M2C_FIELD(temp_r29, s32 *, 0x64) = (s32) ((u8 *)&lbl_802D4820 + (M2C_FIELD(temp_r29, s32 *, 0x64) * 0xA0));
loop_11:
    if (var_r27 < (s32) lbl_803862BC) {
        goto block_10;
    }
    var_r28_5 = 0;
    var_r27_2 = 0;
    lbl_803862CC = 0;
    goto loop_14;
block_13:
    fn_800F587C( (M2C_UNK)(lbl_803862C0 + var_r28_5) );
    var_r28_5 += 0xF0;
    var_r27_2 += 1;
loop_14:
    if (var_r27_2 < (s32) lbl_803862BC) {
        goto block_13;
    }
    var_r3 = memcpy( (M2C_UNK)(&spC) , var_r31_4, 4);
    if (spC != 0x2A6) {
        goto block_17;
    }
    var_r3 = fn_800F511C(memcpy( (M2C_UNK)(&lbl_802D3FE0) , var_r31_4 + 4, spC * 2));
block_17:
    return var_r3;
}

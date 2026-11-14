#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80158130(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern s16 lbl_80248AA0;
__declspec(section ".data") extern s16 lbl_80248AB4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802CFF30;
extern "C" f32 lbl_8038600C;
extern "C" f32 lbl_80386010;
extern "C" const f32 lbl_80388B34;
extern "C" const f32 lbl_80388BB0;
extern "C" const f32 lbl_80388BB4;
extern "C" const f32 lbl_80388BB8;

extern "C" void fn_800A1E78(void) {
    s16 *var_r28;
    f32 *var_r23;
    f32 temp_f3;
    f32 *var_r26;
    f32 __attribute__((aligned(16))) temp_f2;
    f32 __attribute__((aligned(16))) temp_f31;
    f32 *var_r25;
    u32 sp8;
    s16 *var_r29;
    s16 temp_r5;
    s16 temp_r6;
    s32 *var_r24;
    s32 *var_r27;
    s32 var_r20;
    s32 var_r22;
    u32 var_r19;
    s32 var_r21;

    var_r22 = 0;
    var_r27 = (int *) ((u8 *)&lbl_802CFF30 + 0x167C);
    var_r26 = (float *) ((u8 *)&lbl_802CFF30 + 0x166C);
    var_r25 = (float *) ((u8 *)&lbl_802CFF30 + 0x169C);
    var_r24 = (int *) ((u8 *)&lbl_802CFF30 + 0x168C);
    var_r23 = (float *) ((u8 *)&lbl_802CFF30 + 0x16AC);
loop_1:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r22))) {
        goto block_19;
    }
    if ((s32) *var_r27 >= 0) {
        goto block_4;
    }
    *var_r26 = lbl_80388B34;
    goto block_19;
block_4:
    var_r20 = 0;
    *((s32 *) &temp_f31) = lbl_80388BB0;
    var_r29 = &lbl_80248AA0;
    var_r19 = 0U;
    var_r28 = &lbl_80248AB4;
    var_r21 = 0;
    goto loop_16;
block_5:
    temp_f2 = *var_r25;
    temp_r5 = (s16) ((f32) *var_r27 + ((lbl_8038600C * (f32) *var_r29) / temp_f31));
    if ((f32) temp_r5 < temp_f2) {
        goto block_15;
    }
    ((s32)0);
    if ((f32) temp_r5 == (temp_f2 + lbl_8038600C)) {
        goto block_15;
    }
    temp_f3 = *var_r23;
    temp_r6 = (s16) ((f32) *var_r24 + ((lbl_80386010 * (f32) *var_r28) / lbl_80388BB4));
    if ((f32) temp_r6 < temp_f3) {
        goto block_15;
    }
    ((s32)0);
    if ((f32) temp_r6 == (temp_f3 + lbl_80386010)) {
        goto block_15;
    }
    fn_80158130((u32) (u16) temp_r5, (u32) (u16) temp_r6);
    if ((u32) (sp8 + 0xFF010000) != 0xFFFF) {
        goto block_11;
    }
    var_r19 = 1U;
    goto block_17;
block_11:
    if ((sp8 <= 0xFFFD00U) != 0) {
        goto block_13;
    }
    var_r20 += 1;
block_13:
    if (sp8 <= 0xFFE000U) {
        goto block_15;
    }
    var_r20 += 1;
block_15:
    var_r29 += 2;
    var_r28 += 2;
    var_r21 += 1;
loop_16:
    if (var_r21 < 9) {
        goto block_5;
    }
block_17:
    if (var_r19 != 0U) {
        goto block_19;
    }
    *var_r26 = (f32) var_r20 / lbl_80388BB8;
block_19:
    var_r22 += 1;
    var_r26 += 4;
    var_r25 += 4;
    var_r24 += 4;
    var_r23 += 4;
    var_r27 += 4;
    if (var_r22 < 4) {
        goto loop_1;
    }
    return;
}

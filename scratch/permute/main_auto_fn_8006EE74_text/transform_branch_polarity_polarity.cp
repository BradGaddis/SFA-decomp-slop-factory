#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_80070908(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern "C" void *lbl_80385190;
extern "C" void *lbl_80385DD0;
extern "C" const f32 lbl_80387DEC;

extern "C" u32 fn_8006EE74(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    s16 temp_r6;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r0;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 var_r4;
    void *temp_r30;
    void *temp_r31;
    void *temp_r3_2;
    void *temp_r3_4;

    var_r4 = arg1;
    if ((void *) lbl_80385DD0 != NULL) {
        goto block_2;
    }
    return -1U;
block_2:
    if ((s32) arg0 < 0) {
        goto block_4;
    }
    temp_r6 = M2C_FIELD(lbl_80385DD0, s16 *, 0x28);
    if ((s32) arg0 < temp_r6) {
        goto block_5;
    }
block_4:
    return -1U;
block_5:
    temp_r31 = (void *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg0 * 0x30));
    if ((void *) lbl_80385DD0 != NULL) {
        goto block_7;
    }
    var_r0 = -1;
    goto block_20;
block_7:
    if ((s32) arg0 < 0) {
        goto block_9;
    }
    if ((s32) arg0 < temp_r6) {
        goto block_10;
    }
block_9:
    var_r0 = -1;
    goto block_20;
block_10:
    if ((s32) var_r4 < (s16) M2C_FIELD(temp_r31, s16 *, 0x12)) {
        goto block_12;
    }
    var_r0 = -1;
    goto block_20;
block_12:
    if ((s32) var_r4 >= 0) {
        goto block_14;
    }
    var_r4 = (u32) ((s32) (M2C_FIELD(temp_r31, s16 *, 0x12) * fn_80015AB8(2)) >> 0x10);
block_14:
    temp_r3 = M2C_FIELD(temp_r31, u32 *, 0x14);
    if (!(temp_r3 != 0U)) {
        return 0U;
    }
        goto block_16;
        }
        var_r0 = -1;
        goto block_20;
        block_16:
        temp_r0 = var_r4 * 0xC;
        temp_r3_2 = (void *) (temp_r3 + temp_r0);
        sp10 = M2C_FIELD(temp_r3 + temp_r0, M2C_UNK *, 0);
        sp14 = M2C_FIELD(temp_r3_2, f32 *, 4);
        sp18 = M2C_FIELD(temp_r3_2, f32 *, 8);
        temp_r3_3 = M2C_FIELD(temp_r31, u32 *, 0x18);
        if (temp_r3_3 != 0U) {
        goto block_18;
        }
        sp8 = 0;
        spA = 0;
        spC = 0;
        goto block_19;
        block_18:
        temp_r4 = var_r4 * 6;
        temp_r3_4 = (void *) (temp_r3_3 + temp_r4);
        sp8 = M2C_FIELD(temp_r3_3 + temp_r4, M2C_UNK *, 0);
        spA = M2C_FIELD(temp_r3_4, s16 *, 2);
        spC = M2C_FIELD(temp_r3_4, s16 *, 4);
        block_19:
        var_r0 = 0;
        block_20:
        if (var_r0 != 0) {
        goto block_24;
        }
        temp_r30 = lbl_80385190;
        lbl_80385190 = (u8 *)&lbl_8029B2F0 + (arg3 * 0xBC);
        fn_800139B8((s32) arg2, (s32) &sp8, 2, (s32) &sp10);
        temp_f1 = fn_80070908((s32) M2C_FIELD(temp_r31, s16 *, 0), (s32) arg2, ((s32)0));
        lbl_80385190 = temp_r30;
        ((s32)0);
        if (temp_f1 != lbl_80387DEC) {
        goto block_23;
block_23:
    return -1U;
block_24:
    return -1U;
}

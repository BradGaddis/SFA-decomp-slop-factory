#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);

extern "C" u32 saved_reg_lr;

extern "C" void *lbl_80385DD0;

extern "C" u32 fn_8006F028(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    void *temp_r30;
    s32 temp_r5;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r4;
    s32 temp_r4;

    var_r4 = arg1;
    if ((void *) lbl_80385DD0 == NULL) {
        return -1U;
    }
    if (((s32) arg0 < 0) || ((s32) arg0 >= (s16) M2C_FIELD(lbl_80385DD0, s16 *, 0x28))) {
        return -1U;
    }
    temp_r30 = (void *)(M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg0 * 0x30));
    if ((s32) var_r4 >= (s16) M2C_FIELD(temp_r30, s16 *, 0x12)) {
        return -1U;
    }
    if ((s32) var_r4 < 0) {
        var_r4 = (u32) ((s32) (M2C_FIELD(temp_r30, s16 *, 0x12) * fn_80015AB8(2U)) >> 0x10);
    }
    temp_r3 = M2C_FIELD(temp_r30, u32 *, 0x14);
    if (!(temp_r3 == 0U)) {
        return 0U;
    }
        return -1U;
        }
        temp_r5 = var_r4 * 0xC;
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(temp_r3 + temp_r5, M2C_UNK *, 0);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD((M2C_FIELD(temp_r30, u32 *, 0x14) + temp_r5), f32 *, 4);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD((M2C_FIELD(temp_r30, u32 *, 0x14) + temp_r5), f32 *, 8);
        temp_r3_2 = M2C_FIELD(temp_r30, u32 *, 0x18);
        if (temp_r3_2 == 0U) {
        M2C_FIELD(arg3, s16 *, 0) = 0;
        M2C_FIELD(arg3, s16 *, 2) = 0;
        M2C_FIELD(arg3, s16 *, 4) = 0;
        } else {
        temp_r4 = var_r4 * 6;
        M2C_FIELD(arg3, s16 *, 0) = (s16) M2C_FIELD(temp_r3_2 + temp_r4, M2C_UNK *, 0);
        M2C_FIELD(arg3, s16 *, 2) = (s16) M2C_FIELD((M2C_FIELD(temp_r30, u32 *, 0x18) + temp_r4), s16 *, 2);
        M2C_FIELD(arg3, s16 *, 4) = (s16) M2C_FIELD((M2C_FIELD(temp_r30, u32 *, 0x18) + temp_r4), s16 *, 4);
}

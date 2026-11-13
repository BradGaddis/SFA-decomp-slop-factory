#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern void *lbl_80301848;
extern const f32 lbl_8038AFC8;
extern const f32 lbl_8038AFCC;

u32 fn_8018B7D8(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp50;
    f32 sp8;
    M2C_UNK *var_r30;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r27;
    s32 var_r29;
    s32 var_r4;
    void **var_r31;

    u8 *sp10;
    u8 *sp30;
    u8 *spE;
    var_r31 = &lbl_80301848;
    var_r29 = 0;
    var_r30 = &lbl_802FD048;
loop_1:
    temp_r28 = OSDisableInterrupts();
    if ((void *) *var_r31 == NULL) {
        goto block_15;
    }
    if ((u32) M2C_FIELD(var_r30, u32 *, 0x2C) == 0U) {
        goto block_15;
    }
    temp_r3 = fn_8018A130((s32) (s8) M2C_FIELD(var_r30, u8 *, 0x34), (s32) &sp50);
    if (temp_r3 >= 0) {
        goto block_5;
    }
    return (u32) temp_r3;
block_5:
    M2C_FIELD(var_r30, s32 *, 0x40) = (s32) (M2C_FIELD(var_r30, s32 *, 0x40) + 1);
    M2C_FIELD(var_r30, f32 *, 0x3C) = (f32) ((sp50 * M2C_FIELD(var_r30, f32 *, 0x24) * ((M2C_FIELD(var_r30, f32 *, 0x28) * (f32) M2C_FIELD(var_r30, s16 *, 0x36)) + (f32) M2C_FIELD(var_r30, s16 *, 0x38))) / lbl_8038AFC8);
    temp_r3_2 = fn_8018A130((s32) (s8) M2C_FIELD(var_r30, u8 *, 0x3A), (s32) &sp8);
    if (temp_r3_2 >= 0) {
        goto block_7;
    }
    return (u32) temp_r3_2;
block_7:
    if ((u32) spE != 1) {
        goto block_13;
    }
    if (fn_80189F9C((s32) (s8) sp30) == 0) {
        goto block_10;
    }
    fn_80191224((u32) sp10);
block_10:
    if ((s32) sp30 != 1) {
        goto block_12;
    }
    var_r27 = -0x388;
    var_r4 = (s32) (lbl_8038AFCC * ((sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
    goto block_14;
block_12:
    var_r4 = -0x388;
    var_r27 = (s32) (lbl_8038AFCC * ((sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
    goto block_14;
block_13:
    var_r4 = -0x388;
    var_r27 = -0x388;
block_14:
    fn_80192C18(*var_r31, var_r4);
    fn_80192C40(*var_r31, var_r27);
block_15:
    OSRestoreInterrupts(temp_r28);
    var_r29 += 1;
    var_r30 += 0x48;
    var_r31 += 4;
    if (var_r29 < 0x100) {
        goto loop_1;
    }
    return 0U;
}

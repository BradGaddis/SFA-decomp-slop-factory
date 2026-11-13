#include "types.h"
extern u32 sp10;
extern u32 sp30;
extern u32 spE;

M2C_UNK fn_80192C18(void *, s32);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern void *__restrict lbl_80301848;
extern f32 lbl_8038AFC8;
extern f32 lbl_8038AFCC;

u32 fn_8018B7D8(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp50;
    u32 temp_r28;
    M2C_UNK *var_r30;
    M2C_UNK *var_r3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r27;
    s32 var_r29;
    s32 var_r4;
    void **var_r31;
    f32 sp8;

    var_r3 = &lbl_802FD048;
    var_r31 = &lbl_80301848;
    var_r29 = 0;
    var_r30 = &lbl_802FD048;
loop_1:
    temp_r28 = OSDisableInterrupts((u32) var_r3);
    if (((void *) *var_r31 != NULL) && ((u32) M2C_FIELD(var_r30, u32 *, 0x2C) != 0U)) {
        /* add `extern f32 fn_8018A130(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8018A130((u32) (s8) M2C_FIELD(var_r30, u8 *, 0x34), (u32) &sp50);
        if (temp_r3_2 < 0) {
            return (u32) temp_r3_2;
        }
        M2C_FIELD(var_r30, s32 *, 0x40) = (s32) (M2C_FIELD(var_r30, s32 *, 0x40) + 1);
        M2C_FIELD(var_r30, f32 *, 0x3C) = (f32) ((sp50 * M2C_FIELD(var_r30, f32 *, 0x24) * ((M2C_FIELD(var_r30, f32 *, 0x28) * (f32) M2C_FIELD(var_r30, s16 *, 0x36)) + (f32) M2C_FIELD(var_r30, s16 *, 0x38))) / lbl_8038AFC8);
        temp_r3 = (int)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(fn_8018A130((u32) (s8) M2C_FIELD(var_r30, u8 *, 0x3A), (u32) &sp8)))))))));
        if (temp_r3 < 0) {
            return (u32) temp_r3;
        }
        if (spE == 1) {
            if (fn_80189F9C((s32) (s8) sp30) != 0) {
                fn_80191224((u32) sp10);
            }
            if ((s32) sp30 == 1) {
                var_r27 = -0x388;
                var_r4 = (s32) (lbl_8038AFCC * ((sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
            } else {
                var_r4 = -0x388;
                var_r27 = (s32) (lbl_8038AFCC * ((sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
            }
        } else {
            var_r4 = -0x388;
            var_r27 = -0x388;
        }
        fn_80192C18(*var_r31, var_r4);
        fn_80192C40(*var_r31, var_r27);
        goto block_15;
    }
block_15:
    var_r3 = (int *)(OSRestoreInterrupts(temp_r28, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */)));
    var_r29 += 1;
    var_r30 += 0x48;
    var_r31 += 4;
    if (var_r29 >= 0x100) {
        return 0U;
    }
    goto loop_1;
}

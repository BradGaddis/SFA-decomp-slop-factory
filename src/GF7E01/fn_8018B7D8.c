#pragma opt_loop_invariants off
#pragma optimization_level 1
#pragma peephole off
#include "types.h"
typedef struct {
    f32 sp8;
    u8 pad1[0x2];
    u16 spE;
    u8 sp10;
    u8 pad2[0x1F];
    u8 sp30;
    u8 pad3[0x1F];
    f32 sp50;
    u8 pad4[48];
} Frame;

M2C_UNK fn_80192C18(void *, s32);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern void *__restrict lbl_80301848;
extern volatile f32 lbl_8038AFC8;
extern f32 lbl_8038AFCC;

u32 fn_8018B7D8(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    volatile Frame fr;
    u8 *var_r31;
    u8 *var_r30;
    M2C_UNK *var_r3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r27;
    s32 var_r29;
    s32 var_r4;
    u32 temp_r28;
    u8 pad_nv[4];

    var_r3 = &lbl_802FD048;
    var_r31 = (u8 *)&lbl_80301848;
    var_r29 = 0;
    var_r30 = (u8 *)&lbl_802FD048;
loop_1:
    temp_r28 = OSDisableInterrupts();
    if ((*(void **)var_r31 != NULL) && ((u32) M2C_FIELD(var_r30, u32 *, 0x2C) != 0U)) {
        temp_r3_2 = fn_8018A130((u32) (s8) M2C_FIELD(var_r30, u8 *, 0x34), (u32) &fr.sp50);
        if (temp_r3_2 < 0) {
            return (u32) temp_r3_2;
        }
        M2C_FIELD(var_r30, s32 *, 0x40) = (s32) (M2C_FIELD(var_r30, s32 *, 0x40) + 1);
        M2C_FIELD(var_r30, f32 *, 0x3C) = (f32) ((fr.sp50 * M2C_FIELD(var_r30, f32 *, 0x24) * ((M2C_FIELD(var_r30, f32 *, 0x28) * (f32) M2C_FIELD(var_r30, s16 *, 0x36)) + (f32) M2C_FIELD(var_r30, s16 *, 0x38))) / lbl_8038AFC8);
        temp_r3 = (int)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(fn_8018A130((u32) (s8) M2C_FIELD(var_r30, u8 *, 0x3A), (u32) &fr.sp8)))))))));
        if (!(temp_r3 >= 0)) {
            return (u32) temp_r3;
        }
        if (fr.spE == 1) {
            if (fn_80189F9C((s32) (s8) fr.sp30) != 0) {
                fn_80191224((u32) fr.sp10);
            }
            if ((s32) fr.sp30 == 1) {
                var_r27 = -0x388;
                var_r4 = (s32) (lbl_8038AFCC * ((fr.sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
            } else {
  var_r27 = (s32) (lbl_8038AFCC * ((fr.sp8 * (f32) (s8) M2C_FIELD(var_r30, u8 *, 0x3B)) / lbl_8038AFC8)) - 0x388;
                 var_r4 = -0x388;
            }
        } else {
            var_r4 = -0x388;
            var_r27 = -0x388;
        }
        fn_80192C18(*(void **)var_r31, var_r4);
        fn_80192C40(*(void **)var_r31, var_r27);
        goto block_15;
    }
block_15:
    var_r3 = (int *)(OSRestoreInterrupts(temp_r28));
    var_r29 += 1;
    var_r30 += 0x48;
    var_r31 += 4;
    if (!(var_r29 < 0x100)) {
        return 0U;
    }
    goto loop_1;
}

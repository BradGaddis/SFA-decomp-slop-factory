#include "types.h"

extern void *lbl_80386068;
extern u8 *lbl_80386118;
extern s32 lbl_80386124;
extern const f32 lbl_80388FE8;

u32 fn_800B44B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 var_r7;
    s32 var_r8;
    u32 var_r3;
    u32 var_r6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_2;
    u8 var_r3_2;
    void **var_r9;
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *var_r5;

    var_r3 = arg0;
    temp_r31 = lbl_80386118;
    if (temp_r31 == NULL) {
        goto block_29;
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x4C);
    if (temp_r3 == NULL) {
        goto block_11;
    }
    temp_r0 = M2C_FIELD(temp_r3, u8 *, 0xD);
    if (temp_r0 == 5) {
        goto block_11;
    }
    if (temp_r0 == 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r31, f32 *, 0x6C) = (f32) lbl_80388FE8;
    if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) != 0U) {
        goto block_6;
    }
    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
block_6:
    temp_r4 = M2C_FIELD(temp_r31, void **, 0x4C);
    temp_r0_2 = M2C_FIELD(temp_r4, u8 *, 0xD);
    if (temp_r0_2 == 5) {
        goto block_10;
    }
    if (temp_r0_2 == 0) {
        goto block_10;
    }
    temp_r3_2 = M2C_FIELD(temp_r4, u8 *, 0xE);
    if (temp_r3_2 >= 0xFFU) {
        goto block_10;
    }
    M2C_FIELD(temp_r4, u8 *, 0xE) = (u8) (temp_r3_2 + 1);
block_10:
    temp_r4_2 = M2C_FIELD(temp_r31, void **, 0x4C);
    M2C_FIELD(temp_r4_2, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_2, u8 *, 0xC);
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x4C), u8 *, 0xD) = 4U;
block_11:
    temp_r4_3 = M2C_FIELD(temp_r31, void **, 0x4C);
    if (temp_r4_3 == NULL) {
        goto block_15;
    }
    var_r3_2 = 0;
    if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0xC) != -1) {
        goto block_14;
    }
    var_r3_2 = 5;
block_14:
    M2C_FIELD(temp_r4_3, u8 *, 0xD) = var_r3_2;
    M2C_FIELD(temp_r31, void **, 0x4C) = NULL;
block_15:
    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80388FE8;
    M2C_FIELD(temp_r31, s16 *, 0x38) = 0;
    if ((s32) lbl_80386124 == 0) {
        goto block_27;
    }
    if ((void *) lbl_80386118 == NULL) {
        goto block_27;
    }
    var_r9 = (void **) ((u8 *) lbl_80386118 + 0x40);
    if (var_r9 == NULL) {
        goto block_27;
    }
    lbl_80386124 = 0;
    var_r7 = 0;
    var_r8 = 0;
    for (; var_r7 < *(u8 *) ((u8 *) lbl_80386118 + 0x68); var_r7++) {
        var_r5 = *var_r9;
        for (var_r6 = 0U; var_r6 < *(u32 *) (var_r8 + ((u8 *) lbl_80386118 + 0x58)); var_r6++) {
            if ((s32) M2C_FIELD(var_r5, u8 *, 0xD) == 1) {
                M2C_FIELD(var_r5, u8 *, 0xD) = 0U;
            }
            var_r5 += 0x20;
        }
        var_r8 += 4;
        var_r9 += 1;
    }
block_27:
    var_r3 = (u32) lbl_80386118;
    if (var_r3 == 0) {
        goto block_29;
    }
    M2C_FIELD(var_r3, s32 *, 0x388) = 1;
block_29:
    return var_r3;
}

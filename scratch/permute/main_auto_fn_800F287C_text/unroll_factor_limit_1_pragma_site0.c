#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32, s32); /* extern */
M2C_UNK fn_800D1CF0(s32 *, u8, s32);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D3D40;
extern f32 lbl_803899B4;
extern f32 lbl_803899DC;

void fn_800F287C(u32 *arg0) {
    s32 sp18;
    s32 sp28;
    s32 sp24;
    M2C_UNK sp10;
    s32 sp1C;
    s32 sp2C;
    s32 sp20;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r30;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r29;
    void *temp_r3;
    u32 b0;

    var_r30 = &lbl_802D3D40;
    var_r29 = 0;
    do {
        spC = *arg0;
        if ((var_r29 >= 0) && (var_r29 < 5)) {
            temp_r3 = (void *)(fn_8003E944(var_r29));
            if (temp_r3 != NULL) {
                fn_800D31D8((u32) var_r30, 1U, lbl_803899B4, M2C_ERROR(/* Read from unset register $f2 */));
                fn_800D335C((u32) &sp10, (u32) var_r30, (u32) temp_r3, 0x29FU, 0U, 0U, 0U, 1U, lbl_803899DC);
                temp_r5 = M2C_FIELD(var_r30, s32 *, 4);
                sp18 = M2C_FIELD(var_r30, s32 *, 0);
                sp1C = temp_r5;
                fn_800D1CF0(&sp18, (u8) (1 << var_r29), temp_r5);
                temp_r6 = M2C_FIELD(var_r30, s32 *, 0);
                *((s32 *) &sp8) = spC;
                sp20 = temp_r6;
                sp24 = M2C_FIELD(var_r30, s32 *, 4);
                fn_800D1834(&sp20, &sp8, -1, temp_r6, spC);
                sp28 = M2C_FIELD(var_r30, s32 *, 0);
                sp2C = M2C_FIELD(var_r30, s32 *, 4);
                fn_800D214C(&sp28, 0);
            }
        }
        var_r29 += 1;
        var_r30 += 8;
    } while (var_r29 < 5);
}

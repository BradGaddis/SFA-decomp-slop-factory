#include "types.h"
extern u32 sp18;
extern u32 sp1C;
extern u32 sp14;

s32 fn_801B48A8();                         /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, s32);                /* extern */

u32 fn_801D1914(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp10;
    M2C_UNK sp8;
    u32 var_r0;
    u32 var_r4;
    s32 var_r31_2;
    s32 var_r29;
    M2C_UNK *var_r28;
    s32 var_r7;
    s32 var_r8;
    s32 var_r31_3;
    u32 var_r27;
    u32 var_r31;
    u32 var_r3;
    s32 temp_r3;

    if (fn_801CD020(arg0, M2C_FIELD(arg0, u32 *, 0x1FC0), (u32) &sp10) != 0) {
        return 0U;
    }
    if (sp14 == 0) {
        return 0U;
    }
    var_r27 = fn_801B46BC(sp10, (u32) sp14, arg2);
    if (var_r27 != 0) {
        fn_801B48A8();
    } else if (sp1C == 0) {
        var_r27 = 0;
    } else {
        var_r29 = sp14;
        if (var_r29 < 3) {

        } else {
            var_r29 = 3;
        }
        if (sp1C < 3) {
            *((s32 *) &var_r31_2) = sp1C;
        } else {
            var_r31_2 = 3;
        }
        memcpy(&sp8, (sp14 + sp10) - var_r29, var_r29);
        memcpy(&sp8 + var_r29, sp18, var_r31_2);
        var_r28 = &sp8;
        var_r31_3 = 0;
loop_18:
        if (var_r31_3 >= (s32) (var_r29 + (var_r31_2 - 3))) {
            /* add `extern f32 fn_801B46BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r27 = fn_801B46BC(sp18, (u32) sp1C, arg2);
            if (var_r27 != 0) {
                fn_801B48A8();
            } else {
                var_r27 = 0;
            }
        } else if (fn_801B48A8(var_r28) & arg2) {
            var_r27 = ((sp10 + sp14) - var_r29) + var_r31_3;
        } else {
            var_r28 += 1;
            var_r31_3 += 1;
            goto loop_18;
        }
    }
    if (var_r27 == 0) {
        temp_r3 = sp14 + (sp1C - 3);
        var_r31 = temp_r3 & ((s32) (-temp_r3 & ~temp_r3) >> 0x1F);
    } else if ((sp10 <= var_r27) && (var_r27 < (u32) (sp10 + sp14))) {
        var_r31 = var_r27 - sp10;
    } else if ((sp18 <= var_r27) && (var_r27 < (u32) (sp18 + sp1C))) {
        var_r31 = sp14 + (var_r27 - sp18);
    } else {
        var_r31 = 0;
    }
    fn_801CCCC0(arg0, M2C_FIELD(arg0, u32 *, 0x1FC0), var_r31);
    var_r4 = sp10;
    var_r7 = 0;
    var_r8 = 0;
loop_38:
    var_r0 = 3;
    if ((s32) var_r31 < 3) {
        var_r0 = var_r31;
    }
    if (var_r8 < (s32) var_r0) {
        if (var_r8 < sp14) {
            var_r3 = var_r4;
        } else {
            var_r3 = sp18 + (var_r8 - sp14);
        }
        if ((s8) M2C_FIELD(var_r3, M2C_UNK *, 0) != 0) {
            var_r7 = 1;
        } else {
            var_r4 += 1;
            var_r8 += 1;
            goto loop_38;
        }
    }
    if (var_r7 != 0) {
        M2C_FIELD(arg0, s32 *, 0x9AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x9AC) + var_r31);
        M2C_FIELD(arg0, s32 *, 0x9A8) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A8) + ((s32) var_r31 >> 0x1F) + M2C_CARRY);
    }
    M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + var_r31);
    M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + ((s32) var_r31 >> 0x1F) + M2C_CARRY);
    return var_r31;
}

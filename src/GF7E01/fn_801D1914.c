#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 extra1;
    u32 extra2;
    u32 extra3;
    u32 extra4;
    u32 extra5;
    u32 extra6;
} Work;

s32 fn_801B48A8();                         /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, s32);                /* extern */

u32 fn_801D1914(u32 arg0, u32 arg1, u32 arg2) {
    Work w;
    u8 sp8[8];
    u32 var_r0;
    u32 var_r4;
    s32 var_r29;
    s32 var_r31_2;
    u8 *var_r28;
    s32 var_r7;
    s32 var_r8;
    s32 var_r31_3;
    u32 var_r27;
    u32 var_r31;
    u32 var_r3;
    s32 temp_r3;
    u32 b0;

    if (fn_801CD020(arg0, M2C_FIELD(arg0, u32 *, 0x1FC0), (u32) &w) != 0) {
        return 0U;
    }
    if (!w.f4) {
        return 0U;
    }
    var_r27 = fn_801B46BC(w.f0, w.f4, arg2);
    if (var_r27 != 0) {
        fn_801B48A8();
    } else if (w.fC == 0) {
        var_r27 = 0;
    } else {
        if (3 > w.f4) {
            var_r29 = w.f4;
        } else {
            var_r29 = 3;
        }
        if (w.fC < 3) {
            var_r31_2 = w.fC;
        } else {
            var_r31_2 = 3;
        }
        memcpy((M2C_UNK *) sp8, (w.f0 + w.f4) - var_r29, var_r29);
        memcpy((M2C_UNK *) (sp8 + var_r29), w.f8, var_r31_2);
        var_r27 = var_r29 + (var_r31_2 - 3);
        var_r28 = sp8;
        var_r31_3 = 0;
        while (1) {
            if (var_r31_3 >= (s32) var_r27) {
                var_r27 = fn_801B46BC(w.f8, w.fC, arg2);
                if (var_r27 != 0) {
                    fn_801B48A8();
                } else {
                    var_r27 = 0;
                }
                break;
            } else if (fn_801B48A8(var_r28) & arg2) {
                var_r27 = ((w.f0 + w.f4) - var_r29) + var_r31_3;
                break;
            } else {
                var_r28 += 1;
                var_r31_3 += 1;
            }
        }
    }
    if (var_r27 == 0) {
        temp_r3 = w.f4 + (w.fC - 3);
        var_r31 = temp_r3 & ((s32) (-temp_r3 & ~temp_r3) >> 0x1F);
    } else if ((w.f0 <= var_r27) && (var_r27 < (w.f0 + w.f4))) {
        var_r31 = var_r27 - w.f0;
    } else if ((w.f8 <= var_r27) && (var_r27 < (w.f8 + w.fC))) {
        var_r31 = w.f4 + (var_r27 - w.f8);
    } else {
        var_r31 = 0;
    }
    fn_801CCCC0(arg0, M2C_FIELD(arg0, u32 *, 0x1FC0), var_r31);
    var_r4 = w.f0;
    var_r7 = 0;
    var_r8 = 0;
    while (var_r8 < ((s32) var_r31 < 3 ? (s32) var_r31 : 3)) {
        if (var_r8 < (s32) w.f4) {
            var_r3 = var_r4;
        } else {
            var_r3 = w.f8 + (var_r8 - w.f4);
        }
        if (*(s8 *)var_r3 != 0) {
            var_r7 = 1;
            break;
        } else {
            var_r4 += 1;
            var_r8 += 1;
        }
    }
    if (var_r7 != 0) {
        M2C_FIELD(arg0, M2C_UNK64 *, 0x9A8) += (s64)(s32)var_r31;
    }
    M2C_FIELD(arg0, M2C_UNK64 *, 0x9A0) += (s64)(s32)var_r31;
    return var_r31;
}
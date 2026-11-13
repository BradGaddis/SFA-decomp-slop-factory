#include "types.h"
extern u32 sp14;

s32 fn_801B48A8(s32);                               /* extern */
M2C_UNK memcpy(u32, u32, s32);                      /* extern */

extern M2C_UNK fn_801B5BAC(...);
u32 fn_801B5D38(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 sp10;
    u32 sp8;
    u32 spC;
    M2C_UNK (*temp_r12)(s32, s32);
    s32 temp_r25;
    s32 temp_r29;
    s32 var_r0;
    s32 var_r24;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    void **temp_r24;
    void *temp_r3;
    void *temp_r6;
    void *temp_r6_2;

    var_r30 = 0;
    var_r31 = 0;
    var_r24 = 4;
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x1334);
loop_3:
    if (var_r24 < (s32) (arg2 - 3)) {
        if (fn_801B48A8(arg1 + var_r24) == 0) {
            var_r24 += 1;
            goto loop_3;
        }
    }
    if (var_r24 == (s32) (arg2 - 3)) {
        var_r31 = -1U;
    }
    if (!(temp_r29 == 1)) {
        return var_r3;
    }
        var_r30 = fn_801B5BAC(arg0, arg1, (u32) var_r24);
        }
        temp_r25 = temp_r29 * 0xC;
        temp_r24 = M2C_FIELD((temp_r25 + arg0), void ***, 0x1338);
        if (temp_r24 != NULL) {
        M2C_FIELD(*temp_r24, M2C_UNK (**)(void **, M2C_UNK, s32, u32 *), 0x18)(temp_r24, 0, var_r24, &sp10);
        memcpy(sp10, arg1, sp14);
        temp_r6 = *temp_r24;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, u32 *, void *), 0x20)(temp_r24, 1, &sp10, temp_r6);
        if (sp14 < var_r24) {
        M2C_FIELD(*temp_r24, M2C_UNK (**)(void **, M2C_UNK, s32, u32 *), 0x18)(temp_r24, 0, var_r24 - sp14, &sp8);
        memcpy(sp8, arg1 + sp14, spC);
        temp_r6_2 = *temp_r24;
        M2C_FIELD((void *) temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, u32 *, void *), 0x20)(temp_r24, 1, &sp8, temp_r6_2);
        }
        temp_r3 = (void *) (arg0 + temp_r25);
        temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(s32, s32), 0x133C);
        if (temp_r12 != NULL) {
        temp_r12(M2C_FIELD(temp_r3, s32 *, 0x1340), temp_r29);
        }
        }
        if ((temp_r29 == 3) && ((u32) M2C_FIELD(arg0, u32 *, 0x1368) != 0U)) {
        var_r0 = M2C_FIELD(arg0, s32 *, 0x136C);
        if (var_r24 < var_r0) {
        var_r0 = var_r24;
        }
        M2C_FIELD(arg0, s32 *, 0x1370) = var_r0;
        memcpy(M2C_FIELD(arg0, u32 *, 0x1368), arg1, M2C_FIELD(arg0, s32 *, 0x1370));
        }
        var_r3 = var_r31;
        if ((s32) var_r30 != 0) {
        var_r3 = var_r30;
}

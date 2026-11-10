#include "types.h"

extern void fn_801CE680(void *);
extern s32 fn_801B1D80(s32, void *, s32, void *, void *);
extern s32 fn_801CEB3C(void *, s32);

u32 fn_801CEF54(u8 *arg0) {
    u8 *temp_r27;
    u8 *var_r30;
    u8 *temp_r29;
    u32 temp_r4;
    s32 spC;
    s32 sp8;
    s32 temp_r28;
    s32 temp_r31;
    s32 var_r3;

    temp_r4 = *(u32 *) (arg0 + 0x34C8);
    if (temp_r4 == 0) {
        var_r30 = NULL;
    } else if (*(s32 *) (*(u8 **) (arg0 + 0x1F74) + 0x20) > 0) {
        var_r30 = NULL;
    } else {
        var_r30 = (u8 *) (temp_r4 + 0x8A0);
    }
    if (var_r30 == NULL) {
        return 0;
    }
    if (*(s32 *) var_r30 == 0) {
        return 0;
    }
    temp_r27 = *(u8 **) (arg0 + 0x1F74);
    fn_801CE680(arg0);
    temp_r29 = var_r30 + 0x30;
    temp_r28 = *(s32 *) temp_r27;
    temp_r31 = fn_801B1D80(temp_r28, temp_r29, *(s32 *) (var_r30 + 0x190), &spC, &sp8);
    var_r3 = fn_801B1D80(temp_r28, temp_r29 + 0xB0, *(s32 *) (temp_r29 + 0x164), &spC, &sp8);
    if (temp_r31 != 0 || var_r3 != 0) {
        var_r3 = fn_801CEB3C(arg0, 0xFF000D0D);
    } else {
        var_r3 = 0;
    }
    if (var_r3 != 0) {
        return var_r3;
    }
    *(s32 *) (temp_r27 + 0x2C) = *(s32 *) (var_r30 + 0x28);
    *(s32 *) (temp_r27 + 0x30) = *(s32 *) (var_r30 + 0x2C);
    *(s32 *) (arg0 + 0xE7C) = *(s32 *) (var_r30 + 0x1C);
    *(s32 *) (arg0 + 0xE78) = *(s32 *) (var_r30 + 0x18);
    *(s32 *) (temp_r27 + 0x14) = *(s32 *) (var_r30 + 0x24);
    *(s32 *) (temp_r27 + 0x10) = *(s32 *) (var_r30 + 0x20);
    return 0;
}

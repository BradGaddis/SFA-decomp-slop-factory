#include "types.h"

u32 fn_801CEF54(u32 arg0) {
    u16 s0;
    M2C_UNK spC;
    M2C_UNK sp8;
    u32 temp_r28;
    u32 temp_r31;
    u32 temp_r3;
    u32 temp_r4;
    u32 var_r3;
    void *__restrict temp_r27;
    u8 *temp_r29;
    u8 *var_r30;

    temp_r4 = M2C_FIELD(arg0, u32 *, 0x34C8);
    if (temp_r4 == 0) {
        var_r30 = NULL;
    } else if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1F74), s32 *, 0x20) > 0) {
        var_r30 = NULL;
    } else {
        var_r30 = (unsigned char *)(temp_r4 + 0x8A0);
    }
    if (var_r30 == NULL) {
        return 0U;
    }
    if ((s32) M2C_FIELD(var_r30, s32 *, 0) == 0) {
        return 0U;
    }
    temp_r27 = M2C_FIELD(arg0, void **, 0x1F74);
    fn_801CE680(arg0, temp_r4);
    temp_r29 = var_r30 + 0x30;
    temp_r28 = M2C_FIELD(temp_r27, u32 *, 0);
    temp_r31 = fn_801B1D80(temp_r28, (u32) temp_r29, M2C_FIELD(var_r30, u32 *, 0x190), (u32) &spC, (u32) &sp8);
    temp_r3 = fn_801B1D80(temp_r28, (u32) (temp_r29 + 0xB0), M2C_FIELD(temp_r29, u32 *, 0x164), (u32) &spC, (u32) &sp8);
    if (((s32) temp_r31 != 0) || ((s32) temp_r3 != 0)) {
        var_r3 = fn_801CEB3C((s32) arg0, -0xFFF2F3);
    } else {
        var_r3 = 0;
    }
    if ((s32) var_r3 != 0) {
        }
    M2C_FIELD(temp_r27, s32 *, 0x2C) = (s32) M2C_FIELD(var_r30, s32 *, 0x28);
    M2C_FIELD(temp_r27, s32 *, 0x30) = (s32) M2C_FIELD(var_r30, s32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0xE7C) = (s32) M2C_FIELD(var_r30, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0xE78) = (s32) M2C_FIELD(var_r30, s32 *, 0x18);
    M2C_FIELD(temp_r27, s32 *, 0x14) = (s32) M2C_FIELD(var_r30, s32 *, 0x24);
    M2C_FIELD(temp_r27, s32 *, 0x10) = (s32) M2C_FIELD(var_r30, s32 *, 0x20);
    return 0U;
}

#include "types.h"

extern M2C_UNK memcpy();               /* extern */

u32 fn_8019DCD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r28;
    u8 *temp_r4;
    void *temp_r4_2;
    s32 phi_r9;
    u8 phi_r8;
    s32 phi_r7;
    s32 phi_r28;
    s32 phi_r28_2;
    u32 b0;

    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    phi_r9 = 0;
    phi_r8 = (u8) arg5;
    if ((s32) arg1 < 0x14) {
        phi_r9 = -1;
    } else if ((u16) M2C_FIELD(arg0, u16 *, 0) != -0x8000U) {
        phi_r9 = -2;
    } else if ((s16) M2C_FIELD(arg0, s16 *, 2) < 0x10) {
        phi_r9 = -1;
    } else {
        phi_r8 = M2C_FIELD(arg0, u8 *, 0x12);
    }
    if (phi_r9 != 0) {
        return (u32) phi_r9;
    }
    phi_r7 = 0x3C;
    if (phi_r8 == 4) {
        phi_r7 = 0x48;
    }
    if ((s32) arg1 < phi_r7) {
        return -1U;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0) != -0x8000U) {
        return -2U;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 2) < (s32) (phi_r7 - 4)) {
        return -1U;
    }
    phi_r28 = 0x14;
    if (phi_r8 == 4) {
        phi_r28 = 0x20;
    }
    temp_r28 = phi_r28 + 4;
    *((s32 *) &phi_r28_2) = temp_r28;
    if ((s16) M2C_FIELD((phi_r28 + arg0), s16 *, 2) != 0) {
        phi_r28_2 = temp_r28 + 0x14;
    }
    temp_r4 = (unsigned char *) (arg0 + phi_r28_2);
    if ((u32) ((M2C_FIELD(temp_r4, u8 *, 3) | (((((M2C_FIELD(temp_r4, u8 *, 1) << 0x10) & ~0xFF000000) | (M2C_FIELD(temp_r4, u8 *, 0) << 0x18)) & ~0xFF00) | ((M2C_FIELD(temp_r4, u8 *, 2) << 8) & 0xFF00))) + 0xBEB70000) != 0x4E46U) {
        return -2U;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(temp_r4, u8 ***, 4);
    memcpy(arg3, temp_r4 + 8, 0x10);
    temp_r4_2 = (void *) (phi_r28_2 + arg0);
    M2C_FIELD(arg4, M2C_UNK *, 0) = (s16) M2C_FIELD(temp_r4_2, u8 ***, 0x18);
    M2C_FIELD(arg5, s16 *, 0) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x1C);
    M2C_FIELD(arg5, s16 *, 2) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x1E);
    return 0U;
}

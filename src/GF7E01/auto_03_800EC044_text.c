#include "types.h"

extern s32 lbl_80386234;

void *fn_800EC044(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4D);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

void *fn_800EC064(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4C);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

void *fn_800EC084(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4B);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

void *fn_800EC0A4(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4A);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

void *fn_800EC0C4(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x49);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

void *fn_800EC0E4(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0 != 0) {
        return arg0 + ((temp_r0 * 4) & 0x3FC);
    }
    return NULL;
}

u32 fn_800EC104(u8 *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    return (u32) ((3 - temp_r4) | (temp_r4 - 3)) >> 0x1FU;
}

s32 fn_800EC11C(void) {
    return lbl_80386234;
}

void fn_800EC124(u8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = 3;
}

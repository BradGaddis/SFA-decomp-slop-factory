#include "types.h"

void fn_800D5B0C(void *arg0, u32 arg1) {
    if (arg1 != 0U) {
        M2C_FIELD(arg0, u8 *, 0x46) = (u8) (M2C_FIELD(arg0, u8 *, 0x46) | 4);
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x46) = (u8) (M2C_FIELD(arg0, u8 *, 0x46) & 0xFFFFFFFB);
}

void fn_800D5B34(void *arg0, u32 arg1) {
    if (arg1 == 0U) {
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) | 0x2000);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFDFFF);
}

void fn_800D5B5C(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x64) = farg0;
}

void fn_800D5B64(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x60) = farg0;
}

void fn_800D5B6C(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) | 4);
    M2C_FIELD(arg0, f32 *, 0x5C) = farg0;
}

void fn_800D5B80(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) -farg0;
}

void fn_800D5B8C(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x134) = farg0;
}

void fn_800D5B94(void *arg0, void *__restrict arg1, void *__restrict arg2) {
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(arg2, f32 *, 8);
}

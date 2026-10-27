#include "types.h"

void fn_800885A4(void *arg0, void *arg1, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x7C) = farg0;
}

void fn_800885C4(void *arg0, void *arg1) {
    if (arg1 != NULL) {
        M2C_FIELD(arg0, s16 *, 0x11E) = (s16) M2C_FIELD(arg1, s16 *, 0x56);
        M2C_FIELD(arg0, s16 *, 0x124) = (s16) M2C_FIELD(arg1, s16 *, 0x58);
        M2C_FIELD(arg0, s16 *, 0x120) = (s16) M2C_FIELD(arg1, s16 *, 0x5A);
        M2C_FIELD(arg0, s16 *, 0x122) = (s16) M2C_FIELD(arg1, s16 *, 0x5C);
        M2C_FIELD(arg0, s8 *, 0x115) = 0;
        M2C_FIELD(arg0, s8 *, 0x118) = 0;
        M2C_FIELD(arg0, s8 *, 0x119) = 0;
        M2C_FIELD(arg0, s8 *, 0x114) = 0;
        M2C_FIELD(arg0, u8 *, 0x10C) = (u8) M2C_FIELD(arg1, u8 *, 0x5E);
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) M2C_FIELD(arg1, u8 *, 0x5F);
        M2C_FIELD(arg0, s8 *, 0x111) = (s8) ((s8) M2C_FIELD(arg1, u8 *, 0x60) > 0);
        M2C_FIELD(arg0, u8 *, 0x112) = (u8) M2C_FIELD(arg1, u8 *, 0x61);
    }
}

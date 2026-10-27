#include "types.h"

M2C_UNK fn_8007E8BC(void *, void *);                /* extern */

void fn_8007E9D8(void *arg0, void *arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    M2C_FIELD(arg0, s8 *, 0x128) = 0;
    M2C_FIELD(arg0, s8 *, 0x115) = 0;
    M2C_FIELD(arg0, s16 *, 0x11E) = 0;
    M2C_FIELD(arg0, s16 *, 0x124) = 0;
    M2C_FIELD(arg0, s16 *, 0x122) = (s16) M2C_FIELD(arg1, s16 *, 0x58);
    M2C_FIELD(arg0, s16 *, 0x120) = (s16) -M2C_FIELD(arg1, s16 *, 0x56);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x138) != 0) {
        M2C_FIELD(arg0, s16 *, 0x122) = (s16) -M2C_FIELD(arg0, s16 *, 0x122);
    }
    M2C_FIELD(arg0, s8 *, 0x111) = 0;
    M2C_FIELD(arg0, s8 *, 0x112) = 0;
    if (M2C_FIELD(arg1, s32 *, 8) & 0x800) {
        M2C_FIELD(arg0, s8 *, 0x111) = 1;
        if (M2C_FIELD(arg1, s32 *, 0x10) & 0x800) {
            M2C_FIELD(arg0, s8 *, 0x112) = 1;
        }
    }
    M2C_FIELD(arg0, s8 *, 0x114) = 0;
    fn_8007E8BC(arg0, arg1);
    M2C_FIELD(arg0, s8 *, 0x116) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x400) {
        M2C_FIELD(arg0, s8 *, 0x116) = 1;
    }
    M2C_FIELD(arg0, s8 *, 0x113) = 0;
    M2C_FIELD(arg0, s8 *, 0x11A) = 0;
    M2C_FIELD(arg0, s8 *, 0x11B) = 0;
    M2C_FIELD(arg0, s8 *, 0x11C) = 0;
    temp_r3 = M2C_FIELD(arg1, s32 *, 8);
    if (!(temp_r3 & 0xC) || !(temp_r3 & 3)) {
        temp_r3_2 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_2 & 2) {
            M2C_FIELD(arg0, s8 *, 0x11B) = 1;
        } else if (temp_r3_2 & 1) {
            M2C_FIELD(arg0, s8 *, 0x11B) = -1;
        }
        temp_r3_3 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_3 & 4) {
            M2C_FIELD(arg0, s8 *, 0x11C) = -1;
        } else if (temp_r3_3 & 8) {
            M2C_FIELD(arg0, s8 *, 0x11C) = 1;
        }
    }
    M2C_FIELD(arg0, s8 *, 0x11C) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x100) {
        M2C_FIELD(arg0, s8 *, 0x11C) = -1;
    }
    M2C_FIELD(arg0, s8 *, 0x117) = 0;
    if (M2C_FIELD(arg1, s32 *, 8) & 0x01000000) {
        M2C_FIELD(arg0, s16 *, 0x120) = 0;
        M2C_FIELD(arg0, s16 *, 0x122) = 0;
        M2C_FIELD(arg0, s8 *, 0x117) = 1;
    }
    M2C_FIELD(arg0, s16 *, 0x126) = 0;
}

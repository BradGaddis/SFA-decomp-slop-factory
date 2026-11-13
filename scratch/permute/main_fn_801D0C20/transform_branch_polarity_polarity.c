#include "types.h"


u32 fn_801D0C20(u32 arg0) {
    s32 sp10;
    void *spC;
    M2C_UNK sp8;
    u32 temp_r3;
    void *temp_r31;
    u8 *phi_r8;
    s32 phi_r3;
    s32 phi_r30;

    temp_r3 = M2C_FIELD(arg0, u32 *, 0x34C8);
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FB8);
    phi_r30 = 0;
    if (!(temp_r3 == 0U)) {
        return 0U;
    }
        phi_r8 = NULL;
        } else if ((s32) M2C_FIELD(temp_r31, s32 *, 0x88) > 0) {
        phi_r8 = NULL;
        } else {
        phi_r8 = (unsigned char *) (temp_r3 + 0xAD0);
        }
        if (phi_r8 == NULL) {
        phi_r3 = 0;
        } else if ((s32) M2C_FIELD(phi_r8, s32 *, 0) == 0) {
        phi_r3 = 0;
        } else {
        M2C_FIELD(arg0, s32 *, 0xD64) = (s32) M2C_FIELD(phi_r8, s32 *, 0xC);
        M2C_FIELD(arg0, s32 *, 0xD68) = (s32) M2C_FIELD(phi_r8, s32 *, 0x10);
        M2C_FIELD(arg0, s32 *, 0xD6C) = (s32) M2C_FIELD(phi_r8, s32 *, 0x14);
        M2C_FIELD(arg0, s32 *, 0xD70) = (s32) M2C_FIELD(phi_r8, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0xD74) = (s32) M2C_FIELD(phi_r8, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0xD78) = (s32) M2C_FIELD(phi_r8, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0xD7C) = (s32) M2C_FIELD(phi_r8, s32 *, 0x24);
        M2C_FIELD(arg0, s32 *, 0xD80) = (s32) M2C_FIELD(phi_r8, s32 *, 0x28);
        M2C_FIELD(arg0, s32 *, 0xD84) = (s32) M2C_FIELD(phi_r8, s32 *, 0x2C);
        M2C_FIELD(arg0, s32 *, 0xD88) = (s32) M2C_FIELD(phi_r8, s32 *, 0x30);
        M2C_FIELD(arg0, s32 *, 0xD8C) = (s32) M2C_FIELD(phi_r8, s32 *, 0x34);
        spC = phi_r8 + 0x38;
        sp10 = M2C_FIELD(phi_r8, s32 *, 0x238);
        if (fn_801B6A94(M2C_FIELD(temp_r31, s32 *, 0), &spC, &sp8) != 0) {
        phi_r3 = fn_801CEB3C((s32) arg0, -0xFFF0E5);
        } else {
        phi_r3 = 0;
        phi_r30 = 1;
        }
        }
        if (phi_r3 != 0) {
        return (u32) phi_r3;
        }
        M2C_FIELD(temp_r31, s32 *, 0x74) = 2;
        if ((phi_r30 == 0) || (fn_801D946C((void *) arg0, 0x30) == 0)) {
        M2C_FIELD(temp_r31, s32 *, 0x78) = 0xC0;
        } else {
        M2C_FIELD(temp_r31, s32 *, 0x78) = 0xC8;
}

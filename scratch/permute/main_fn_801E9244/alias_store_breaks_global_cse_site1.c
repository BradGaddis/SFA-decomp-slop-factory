#include "types.h"

extern M2C_UNK fn_80003488();           /* extern */
__declspec(section ".data") extern s32 gTRKBigEndian;

u32 fn_801E9244(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp8;
    s32 temp_r3;
    u32 temp_r0;
    s32 phi_r3;
    s32 phi_r30;
    M2C_UNK *phi_r25;
    u32 phi_r24;
    s32 phi_r26;
    M2C_UNK *phi_r31;

    phi_r3 = 0;
    phi_r30 = 0;
    phi_r31 = (M2C_UNK *) arg1;
loop_10:
    if ((phi_r3 == 0) && (phi_r30 < (s32) arg2)) {
        if ((s32) gTRKBigEndian != 0) {
            phi_r25 = phi_r31;
        } else {
            phi_r25 = &sp8;
        }
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        temp_r0 = M2C_FIELD(arg0, s32 *, 8) - temp_r3;
        phi_r24 = 4U;
        phi_r26 = 0;
        if (temp_r0 < 4U) {
            *((s32 *) &phi_r24) = temp_r0;
            phi_r26 = 0x302;
        }
        fn_80003488(phi_r25, arg0 + (temp_r3 + 0x10), phi_r24);
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + phi_r24);
        if (((s32) gTRKBigEndian == 0) && (phi_r26 == 0)) {
            M2C_FIELD(phi_r31, u8 *, 0) = (u8) M2C_FIELD(phi_r25, u8 *, 3);
            M2C_FIELD(phi_r31, u8 *, 1) = (u8) M2C_FIELD(phi_r25, u8 *, 2);
            M2C_FIELD(phi_r31, u8 *, 2) = (u8) M2C_FIELD(phi_r25, u8 *, 1);
            M2C_FIELD(phi_r31, u8 *, 3) = (u8) M2C_FIELD(phi_r25, u8 *, 0);
        }
        phi_r3 = phi_r26;
        phi_r30 += 1;
        phi_r31 += 4;
        goto loop_10;
    }
    return (u32) phi_r3;
}

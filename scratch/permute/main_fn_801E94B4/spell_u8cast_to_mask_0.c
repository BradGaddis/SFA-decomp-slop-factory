#include "types.h"

extern M2C_UNK fn_80003488();                      /* extern */
__declspec(section ".data") extern s32 gTRKBigEndian;

u32 fn_801E94B4(u32 arg0, u32 arg1, u32 arg2) {
    u8 spF;
    u8 spE;
    u8 spD;
    u8 spC;
    s32 sp8;
    s32 temp_r5;
    u32 temp_r0;
    s32 phi_r3;
    s32 phi_r29;
    s32 *phi_r30;
    u32 phi_r25;
    u8 *phi_r4;
    s32 phi_r26;

    u8 *unksp9;
    u8 *unkspA;
    u8 *unkspB;
    phi_r3 = 0;
    phi_r29 = 0;
    phi_r30 = (s32 *) arg1;
    goto loop_10;
block_1:
    sp8 = *phi_r30;
    if ((s32) gTRKBigEndian == 0) {
        goto block_3;
    }
    phi_r4 = (u8 *) &sp8;
    goto block_4;
block_3:
    spC = (unsigned char) (unkspB);
    spD = (unsigned char) (unkspA);
    spE = (unsigned char) (unksp9);
    spF = (sp8 & 0xFF);
    phi_r4 = &spC;
block_4:
    temp_r5 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_r0 = 0x880 - temp_r5;
    phi_r25 = 4U;
    phi_r26 = 0;
    if (temp_r0 >= 4U) {
        goto block_6;
    }
    phi_r25 = temp_r0;
    phi_r26 = 0x301;
block_6:
    if (phi_r25 != 1U) {
        goto block_8;
    }
    M2C_FIELD(arg0 + (temp_r5 + 0x10), M2C_UNK *, 0) = (int) (M2C_FIELD(phi_r4, u8 ***, 0));
    goto block_9;
block_8:
    fn_80003488(arg0 + (temp_r5 + 0x10), phi_r25);
block_9:
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + phi_r25);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    phi_r3 = phi_r26;
    phi_r29 += 1;
    phi_r30 += 4;
loop_10:
    if (phi_r3 != 0) {
        goto block_12;
    }
    if (phi_r29 < (s32) arg2) {
        goto block_1;
    }
block_12:
    return (u32) phi_r3;
}

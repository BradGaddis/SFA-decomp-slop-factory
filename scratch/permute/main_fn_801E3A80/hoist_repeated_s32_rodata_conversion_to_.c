#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021B56C;
__declspec(section ".data") extern s32 lbl_8037F040;

s32 fn_801E3A80(void * __restrict arg0) {
    void *self = arg0;
    s32 temp_r0;
    s32 __attribute__((aligned(16))) temp_r0_4;
    s32 __attribute__((aligned(16))) temp_r0_5;
    s32 __attribute__((aligned(16))) temp_r23;
    s32 __attribute__((aligned(16))) temp_r24;
    s32 __attribute__((aligned(16))) temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    u32 temp_r0_2;
    u32 temp_r0_3;
    s32 phi_r28;
    s32 phi_r27;
    s32 phi_r30;
    s32 phi_r4;
    s32 phi_r5;
    s32 phi_r26;
    s32 phi_r25;
    s32 phi_r5_2;
    u32 b0;

    temp_r5 = M2C_FIELD(self, s32 *, 0x14);
    temp_r4 = M2C_FIELD(self, s32 *, 0);
  phi_r5_2 = temp_r5;
     temp_r0 = M2C_FIELD(self, s32 *, 4);
    if (temp_r5 <= 0) {
        phi_r5_2 = 1;
    }
    if (temp_r4 == 2) {
  phi_r27 = 0;
         phi_r28 = 0;
        phi_r30 = phi_r5_2 * (((temp_r0 / 8) / 2048) << 0xB);
        phi_r26 = 0;
        phi_r25 = 0;
    } else if (temp_r4 == 3) {
        temp_r0_2 = (temp_r0 / 8) / 2048;
        temp_r4_2 = temp_r0_2 << 0xB;
        phi_r28 = ((s32) (((temp_r0_2 >> 0x14U) & 1) + temp_r4_2) >> 1) + 0x800;
        phi_r27 = 0;
        phi_r30 = phi_r5_2 * temp_r4_2;
        phi_r26 = 0;
        phi_r25 = 0;
    } else {
        temp_r0_3 = (temp_r0 / 8) / 2048;
        temp_r4_3 = temp_r0_3 << 0xB;
        phi_r28 = ((s32) (((temp_r0_3 >> 0x14U) & 1) + temp_r4_3) >> 1) + 0x800;
        phi_r27 = 0x5DCC;
        phi_r30 = phi_r5_2 * temp_r4_3;
        phi_r26 = 0x5F0C;
        phi_r25 = 0xC1C0;
    }
    if (a = (s32) lbl_8037F040;   /* once, before the first call that uses it */ != 0) {
        phi_r4 = 0;
        phi_r5 = 0;
    } else {
        temp_r0_4 = M2C_FIELD(self, s32 *, 0x24);
        temp_r31 = M2C_FIELD(self, s32 *, 0x10);
        temp_r23 = M2C_FIELD(self, s32 *, 8);
        temp_r24 = M2C_FIELD(self, s32 *, 0xC);
        if ((temp_r0_4 >= 4) || (temp_r0_4 < 0)) {
            fn_801E0538((s32) &lbl_8021B56C, (s32) &lbl_8037F040);
        }
        temp_r3 = temp_r23 + 0xF;
        temp_r0_5 = temp_r24 + 0xF;
        temp_r6 = (temp_r3 / 16) * 0x10;
        temp_r7 = (temp_r0_5 / 16) * 0x10;
        temp_r3_2 = (temp_r7 * (((s32) (temp_r6 + 0x1F) / 32) << 5)) + ((((s32) (((temp_r0_5 / 2147483648) & 1) + temp_r7) >> 1) * (((s32) (((s32) (((temp_r3 / 2147483648) & 1) + temp_r6) >> 1) + 0x1F) / 32) << 5) * 2) + 0x20);
        phi_r4 = 2 * temp_r3_2;
        phi_r5 = temp_r31 * temp_r3_2;
    }
    return 0 + (phi_r27 + phi_r28 + 0x20 + phi_r30 + 0x840 + phi_r5 + phi_r4 + phi_r25 + phi_r26 + 0x4800);
}

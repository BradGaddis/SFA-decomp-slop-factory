#include "types.h"

extern M2C_UNK fn_8_3B7DC();        /* extern */
void *fn_8_47CCC(s32, u32 *);                       /* extern */
extern M2C_UNK fn_8_47F5C();                 /* extern */
extern M2C_UNK fn_8_4A1C4();          /* extern */
extern s32 fn_8_4DA48(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_A40;

void fn_8_48020(s32 arg0, void * __restrict arg1, void * __restrict arg2) {
    void *self = arg1;
    s32 sp20;
    void *sp1C;
    s32 sp18;
    void *sp14;
    u32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r28;
    M2C_UNK *temp_r5;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u8 *temp_r27;
    void *temp_r3;
    M2C_UNK *phi_r3;
    M2C_UNK *phi_r4;
    M2C_UNK *phi_r4_2;
    M2C_UNK *phi_r5;
    M2C_UNK *phi_r3_2;
    M2C_UNK *phi_r3_3;
    s32 phi_r30;
    s32 phi_r29;
    M2C_UNK *phi_r3_4;
    M2C_UNK *phi_r7;
    M2C_UNK *phi_r4_3;
    M2C_UNK phi_r5_2;
    M2C_UNK phi_r6;
    void *phi_r3_5;
    M2C_UNK *phi_r3_6;
    M2C_UNK *phi_r4_4;
    M2C_UNK *phi_r28;
    M2C_UNK phi_r5_3;
    M2C_UNK phi_r6_2;
    void *phi_r3_7;

  sp10 = temp_r6;
   temp_r6 = M2C_FIELD(self, u32 *, 0x14);
    if ((temp_r6 != 0U) && (temp_r6 == (u32) M2C_FIELD(arg2, u32 *, 0x14))) {
        temp_r3 = (void *) (fn_801EF850(M2C_FIELD(fn_8_47CCC(arg0 + 0x150, &sp10), u32 *, 0x10), 0U, (u32) ((u8 *)&lbl_8_data_A40 + 0x964), (u32) ((u8 *)&lbl_8_data_A40 + 0x5B0), 0U));
        temp_r27 = temp_r3;
        temp_r5 = M2C_FIELD(temp_r3, M2C_UNK **, 0x30);
        temp_r28 = (int *) (temp_r27 + 0x30);
        phi_r3 = temp_r5;
        phi_r4 = temp_r28;
        phi_r4_2 = temp_r28;
        phi_r5 = temp_r5;
        phi_r28 = temp_r28;
loop_6:
        if (phi_r3 != NULL) {
            if ((u32) M2C_FIELD((u32) phi_r3, u32 *, 0xC) >= (u32) self) {
                phi_r3 = M2C_FIELD(phi_r3, M2C_UNK **, 0);
                phi_r4 = phi_r3;
                phi_r4_2 = phi_r3;
            } else {
                phi_r3 = M2C_FIELD(phi_r3, M2C_UNK **, 4);
            }
            goto loop_6;
        }
        if (((u32) phi_r4 == (u32) temp_r28) || ((unsigned int) self < (u32) M2C_FIELD(phi_r4, u32 *, 0xC))) {
            phi_r4_2 = temp_r28;
        }
        if (phi_r4_2 != temp_r28) {
            phi_r30 = M2C_FIELD(phi_r4_2, s32 *, 0x10);
        } else {
            phi_r30 = -1;
        }
        phi_r3_2 = temp_r28;
        phi_r3_3 = temp_r28;
loop_17:
        if (phi_r5 != NULL) {
            if ((u32) M2C_FIELD((u32) phi_r5, u32 *, 0xC) >= (u32) arg2) {
                phi_r5 = M2C_FIELD(phi_r5, M2C_UNK **, 0);
                phi_r3_2 = phi_r5;
                phi_r3_3 = phi_r5;
            } else {
                phi_r5 = M2C_FIELD(phi_r5, M2C_UNK **, 4);
            }
            goto loop_17;
        }
        if (((u32) phi_r3_2 == (u32) temp_r28) || ((unsigned int) arg2 < (u32) M2C_FIELD(phi_r3_2, u32 *, 0xC))) {
            phi_r3_3 = temp_r28;
        }
        if (phi_r3_3 != temp_r28) {
            phi_r29 = M2C_FIELD(phi_r3_3, s32 *, 0x10);
        } else {
            phi_r29 = -1;
        }
        keep the source, add -opt nocse so 0 is reloaded per chain {
            if (phi_r29 < 0) {
                return;
            }
            fn_8_47F5C(temp_r27, self);
            fn_8_47F5C(temp_r27, arg2);
            if ((u32) phi_r29 >= (u32) M2C_FIELD(temp_r27, u32 *, 0x24)) {
                temp_r5_2 = phi_r29 + 1;
                spC = 0;
                temp_r6_2 = M2C_FIELD(temp_r27, u32 *, 0x24);
                if (temp_r5_2 > temp_r6_2) {
                    fn_8_3B7DC(temp_r27 + 0x20, M2C_FIELD(temp_r27, s32 *, 0x28) + (temp_r6_2 * 4), temp_r5_2 - temp_r6_2, &spC);
                } else if (temp_r5_2 < temp_r6_2) {
                    temp_r7 = M2C_FIELD(temp_r27, s32 *, 0x28);
                    fn_8_4A1C4(temp_r27 + 0x20, temp_r7 + (temp_r5_2 * 4), temp_r7 + (temp_r6_2 * 4), temp_r7);
                }
            }
            *(M2C_FIELD(temp_r27, u8 ***, 0x28) + (phi_r29 * 4)) = self;
            phi_r3_4 = (int *) (*temp_r28);
            phi_r7 = NULL;
            phi_r4_3 = temp_r28;
            phi_r5_2 = 1;
            phi_r6 = 1;
loop_36:
            if (phi_r3_4 != NULL) {
                phi_r4_3 = phi_r3_4;
                if ((unsigned int) (u32) self < (u32) M2C_FIELD(phi_r3_4, u32 *, 0xC)) {
                    phi_r3_4 = M2C_FIELD(phi_r3_4, M2C_UNK **, 0);
                    phi_r5_2 = 1;
                } else {
                    phi_r3_4 = M2C_FIELD(phi_r3_4, M2C_UNK **, 4);
                    phi_r7 = phi_r3_4;
                    phi_r5_2 = 0;
                    phi_r6 = 0;
                }
                goto loop_36;
            }
            if (((u32) phi_r7 == 0) || ((u32) M2C_FIELD((u32) phi_r7, u32 *, 0xC) < (u32) self)) {
                sp1C = self;
                sp20 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1BEC);
                phi_r3_5 = (void *) (fn_8_4DA48(temp_r27 + 0x2C, phi_r4_3, phi_r5_2, phi_r6, &sp1C) + 0xC);
            } else {
                phi_r3_5 = phi_r7 + 0xC;
            }
            M2C_FIELD(phi_r3_5, s32 *, 4) = phi_r29;
            if ((u32) phi_r30 >= (u32) M2C_FIELD(temp_r27, u32 *, 0x24)) {
                temp_r5_3 = phi_r30 + 1;
                sp8 = 0;
                temp_r6_3 = M2C_FIELD(temp_r27, u32 *, 0x24);
                if (temp_r5_3 > temp_r6_3) {
                    fn_8_3B7DC(temp_r27 + 0x20, M2C_FIELD(temp_r27, s32 *, 0x28) + (temp_r6_3 * 4), temp_r5_3 - temp_r6_3, &sp8);
                } else if (temp_r5_3 < temp_r6_3) {
                    temp_r7_2 = M2C_FIELD(temp_r27, s32 *, 0x28);
                    fn_8_4A1C4(temp_r27 + 0x20, temp_r7_2 + (temp_r5_3 * 4), temp_r7_2 + (temp_r6_3 * 4), temp_r7_2);
                }
            }
            *(M2C_FIELD(temp_r27, u8 ***, 0x28) + (phi_r30 * 4)) = arg2;
            phi_r3_6 = (int *) (*temp_r28);
            phi_r4_4 = NULL;
            phi_r5_3 = 1;
            phi_r6_2 = 1;
loop_50:
            if (phi_r3_6 != NULL) {
                phi_r28 = phi_r3_6;
                if ((unsigned int) (u32) arg2 < (u32) M2C_FIELD(phi_r3_6, u32 *, 0xC)) {
                    phi_r3_6 = M2C_FIELD(phi_r3_6, M2C_UNK **, 0);
                    phi_r5_3 = 1;
                } else {
                    phi_r3_6 = M2C_FIELD(phi_r3_6, M2C_UNK **, 4);
                    phi_r4_4 = phi_r3_6;
                    phi_r5_3 = 0;
                    phi_r6_2 = 0;
                }
                goto loop_50;
            }
            if (((u32) phi_r4_4 == 0) || ((u32) M2C_FIELD((u32) phi_r4_4, u32 *, 0xC) < (u32) arg2)) {
                sp14 = arg2;
                sp18 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1BEC);
                phi_r3_7 = (void *) (fn_8_4DA48(temp_r27 + 0x2C, phi_r28, phi_r5_3, phi_r6_2, &sp14) + 0xC);
            } else {
                phi_r3_7 = phi_r4_4 + 0xC;
            }
            M2C_FIELD(phi_r3_7, s32 *, 4) = phi_r30;
        }
    }
}

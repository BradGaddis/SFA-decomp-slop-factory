#include "types.h"

extern M2C_UNK fn_8_2648();                     /* extern */
extern M2C_UNK fn_8_2734();        /* extern */
extern M2C_UNK fn_8_3CBB0(); /* extern */
extern M2C_UNK fn_8_3D864();                    /* extern */
extern M2C_UNK fn_8_3DE78(); /* extern */
extern M2C_UNK fn_8_3E9E0();           /* extern */
extern M2C_UNK fn_8_3FC8(); /* extern */
extern M2C_UNK fn_8_409F4();                         /* extern */
extern M2C_UNK fn_8_40A6C();                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_994;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9A0;

void fn_8_9C20(u8 *arg0, s32 arg1, void *arg2) {
    u32 sp50;
    M2C_UNK *sp48;
    M2C_UNK sp40;
    u32 sp14;
    M2C_UNK sp8;
    s32 temp_r5;
    s32 temp_r6_2;
    u32 temp_r25_2;
    u32 temp_r31;
    void *temp_r25;
    void *temp_r29;
    void *temp_r6;
    s32 *phi_r29;
    u32 phi_r3;
    u32 phi_r30;
    u32 phi_r3_2;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, void **, 8) = arg2;
    temp_r25 = M2C_FIELD(arg0, void **, 8);
    fn_8_409F4(arg0 + 0xC);
    fn_8_3D864(arg0 + 0xC, (s32) (M2C_FIELD(temp_r25, u32 *, 0x3C) - M2C_FIELD(temp_r25, s32 **, 0x38)) / 4);
    temp_r31 = M2C_FIELD(temp_r25, u32 *, 0x3C);
    phi_r29 = M2C_FIELD(temp_r25, s32 **, 0x38);
loop_6:
    if (phi_r29 != temp_r31) {
        temp_r6 = M2C_FIELD(arg0, void **, 8);
        temp_r5 = M2C_FIELD(temp_r6, s32 *, 0x20);
        temp_r6_2 = M2C_FIELD(temp_r6, s32 *, 0);
        fn_8_2734(&sp40, temp_r6_2 + *(temp_r5 + ((*phi_r29 * 8) + 4)), temp_r5, temp_r6_2);
        fn_8_3CBB0(arg0 + 0xC, M2C_FIELD(arg0, s32 *, 0x14) + (M2C_FIELD(arg0, s32 *, 0x10) * 0x30), 1, &sp40);
        sp48 = &lbl_8_data_994;
        if (&sp50 != NULL) {
            phi_r3 = sp50;
loop_4:
            if (phi_r3 != sp54) {
                phi_r3 += 8;
                goto loop_4;
            }
        }
        sp48 = &lbl_8_data_9A0;
        phi_r29 += 4;
        goto loop_6;
    }
    temp_r29 = M2C_FIELD(arg0, void **, 8);
    fn_8_40A6C(arg0 + 0x18);
    fn_8_3E9E0(arg0 + 0x18, (M2C_FIELD(temp_r29, u32 *, 0x30) - M2C_FIELD(temp_r29, u32 *, 0x2C)) / 12, 0x2AAAAAAB);
    temp_r25_2 = M2C_FIELD(temp_r29, u32 *, 0x30);
    phi_r30 = M2C_FIELD(temp_r29, u32 *, 0x2C);
loop_13:
    if (phi_r30 != temp_r25_2) {
        fn_8_3FC8(&sp8, arg0, M2C_FIELD(arg0, void **, 8), M2C_FIELD(arg0, s32 *, 0x1C), phi_r30);
        fn_8_3DE78(arg0 + 0x18, M2C_FIELD(arg0, s32 *, 0x20) + (M2C_FIELD(arg0, s32 *, 0x1C) * 0x38), 1, &sp8);
        if (&sp14 != NULL) {
            phi_r3_2 = sp14;
loop_11:
            if (phi_r3_2 != sp18) {
                phi_r3_2 += 0x24;
                goto loop_11;
            }
        }
        phi_r30 += 0xC;
        goto loop_13;
    }
    fn_8_2648(arg0 + 0x30, arg1);
}
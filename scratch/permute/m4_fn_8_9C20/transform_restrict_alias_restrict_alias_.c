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

void fn_8_9C20(u8 * __restrict arg0, s32 arg1, void * __restrict arg2) {
    u8 *self = arg0;
    u32 sp50;
    M2C_UNK *sp48;
    M2C_UNK sp40;
    u32 sp14;
    M2C_UNK sp8;
    s32 *var_r29;
    s32 temp_r5;
    s32 temp_r6_2;
    u32 temp_r25_2;
    u32 temp_r31;
    u32 var_r30;
    u32 var_r3;
    u32 var_r3_2;
    void *temp_r25;
    void *temp_r29;
    void *temp_r6;

    u8 *sp18;
    u8 *sp54;
    M2C_FIELD(self, s32 *, 4) = arg1;
    M2C_FIELD(self, void **, 8) = arg2;
    temp_r25 = M2C_FIELD(self, void **, 8);
    fn_8_409F4(self + 0xC);
    fn_8_3D864((u32) self + 0xC, (s32) ((u32) M2C_FIELD(temp_r25, u32 *, 0x3C) - (u32) M2C_FIELD(temp_r25, s32 **, 0x38)) / 4);
    var_r29 = M2C_FIELD(temp_r25, s32 **, 0x38);
    temp_r31 = M2C_FIELD(temp_r25, u32 *, 0x3C);
    goto loop_6;
block_1:
    temp_r6 = M2C_FIELD(self, void **, 8);
    temp_r5 = M2C_FIELD(temp_r6, s32 *, 0x20);
    temp_r6_2 = M2C_FIELD(temp_r6, s32 *, 0);
    fn_8_2734((u32) &sp40, temp_r6_2 + M2C_FIELD(temp_r5 + ((M2C_FIELD((u32) var_r29, u32 *, 0) * 8) + 4), M2C_UNK *, 0), temp_r5, temp_r6_2);
    fn_8_3CBB0(self + 0xC, M2C_FIELD(self, s32 *, 0x14) + (M2C_FIELD(self, s32 *, 0x10) * 0x30), 1, &sp40);
    sp48 = &lbl_8_data_994;
    if (&sp50 == NULL) {
        goto block_5;
    }
    var_r3 = sp50;
    goto loop_4;
block_3:
    var_r3 += 8;
loop_4:
    if (var_r3 != (u32) sp54) {
        goto block_3;
    }
block_5:
    sp48 = &lbl_8_data_9A0;
    var_r29 += 4;
loop_6:
    if ((u32) var_r29 != temp_r31) {
        goto block_1;
    }
    temp_r29 = M2C_FIELD(self, void **, 8);
    fn_8_40A6C(self + 0x18);
    fn_8_3E9E0(self + 0x18, (M2C_FIELD(temp_r29, u32 *, 0x30) - M2C_FIELD(temp_r29, u32 *, 0x2C)) / 12, 0x2AAAAAAB);
    var_r30 = M2C_FIELD(temp_r29, u32 *, 0x2C);
    temp_r25_2 = M2C_FIELD(temp_r29, u32 *, 0x30);
    goto loop_13;
block_8:
    fn_8_3FC8(&sp8, self, M2C_FIELD(self, void **, 8), M2C_FIELD(self, s32 *, 0x1C), var_r30);
    fn_8_3DE78(self + 0x18, M2C_FIELD(self, s32 *, 0x20) + (M2C_FIELD(self, s32 *, 0x1C) * 0x38), 1, &sp8);
    if (&sp14 == NULL) {
        goto block_12;
    }
    var_r3_2 = sp14;
    goto loop_11;
block_10:
    var_r3_2 += 0x24;
loop_11:
    if (var_r3_2 != (u32) sp18) {
        goto block_10;
    }
block_12:
    var_r30 += 0xC;
loop_13:
    if (var_r30 != temp_r25_2) {
        goto block_8;
    }
    fn_8_2648(self + 0x30, arg1);
    return;
}

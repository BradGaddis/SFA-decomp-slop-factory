#include "types.h"

extern s32 fn_11_33EB8();                      /* extern */
extern u32 fn_11_341F0();                               /* extern */
extern M2C_UNK fn_11_34440();
extern M2C_UNK fn_11_3AB7C();              /* extern */
extern M2C_UNK fn_11_3E684();  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1530;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_3901C(u8 *arg0) {
    s16 temp_r0;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r29;
    s32 var_r29_2;
    u8 temp_r30;
    u8 temp_r3;
    void *temp_r28;
    void *temp_r3_3;
    void *temp_r3_5;

    temp_r28 = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x38) > lbl_11_rodata_1530) {
        goto block_20;
    }
    temp_r0 = M2C_FIELD(temp_r28, s16 *, 2);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x50);
    if (temp_r0 == 2) {
        goto block_12;
    }
    if (temp_r0 >= 2) {
        goto block_6;
    }
    if (temp_r0 == 0) {
        goto block_9;
    }
    if (temp_r0 >= 0) {
        goto block_10;
    }
    goto block_19;
block_6:
    if (temp_r0 == 4) {
        goto block_16;
    }
    if (temp_r0 >= 4) {
        goto block_19;
    }
    goto block_15;
block_9:
    fn_11_34440(M2C_FIELD(M2C_FIELD(arg0, void **, 0x54), s16 *, 0xA));
    fn_11_3E684(arg0 + 0x40, M2C_FIELD(temp_r28, s16 *, 4), M2C_FIELD(arg0, void **, 0x54), -1);
    goto block_19;
block_10:
    temp_r30 = temp_r3;
    if (fn_11_341F0(M2C_FIELD(temp_r28, s16 *, 4)) == 0U) {
        goto block_19;
    }
    fn_11_3AB7C(0, temp_r30, M2C_FIELD(temp_r28, s16 *, 4));
    goto block_19;
block_12:
    var_r29 = 0;
loop_13:
    temp_r3_2 = fn_11_33EB8(temp_r3, M2C_FIELD(temp_r28, s16 *, 4), var_r29);
    if (temp_r3_2 < 0) {
        goto block_19;
    }
    fn_11_3AB7C(0, temp_r3, (s16) temp_r3_2);
    var_r29 += 1;
    goto loop_13;
block_15:
    temp_r3_3 = (void *) (fn_11_34440(M2C_FIELD(temp_r28, s16 *, 4)));
    M2C_FIELD(temp_r3_3, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 4) | 4);
    goto block_19;
block_16:
    var_r29_2 = 0;
loop_17:
    temp_r3_4 = fn_11_33EB8(temp_r3, M2C_FIELD(temp_r28, s16 *, 4), var_r29_2);
    if (temp_r3_4 < 0) {
        goto block_19;
    }
    temp_r3_5 = (void *) (fn_11_34440((s16) temp_r3, temp_r3_4));
    var_r29_2 += 1;
    M2C_FIELD(temp_r3_5, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 4) | 4);
    goto loop_17;
block_19:
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_20:
    return;
}

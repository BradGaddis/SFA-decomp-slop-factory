#include "types.h"

s32 fn_11_33EB8(u8, s16, s32);                      /* extern */
u32 fn_11_341F0(s16);                               /* extern */
extern M2C_UNK fn_11_34440();
M2C_UNK fn_11_3AB7C(M2C_UNK, u8, s16);              /* extern */
M2C_UNK fn_11_3E684(void *, s16, void *, M2C_UNK);  /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_1530;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_3901C(u8 *arg0) {
    s16 temp_r0;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 var_r29;
    s32 var_r29_2;
    u8 temp_r30;
    u8 temp_r3;
    void *temp_r28;
    void *temp_r3_4;
    void *temp_r3_2;

    temp_r28 = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x38) > lbl_11_rodata_1530)) {
        temp_r0 = M2C_FIELD(temp_r28, s16 *, 2);
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x50);
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                if (temp_r0) {
                    if ((0 > temp_r0) != 0) {

                    } else {
                        temp_r30 = temp_r3;
                        if (fn_11_341F0(M2C_FIELD(temp_r28, s16 *, 4)) != 0U) {
                            fn_11_3AB7C(0, temp_r30, M2C_FIELD(temp_r28, s16 *, 4));
                        }
                    }
                } else {
                    fn_11_34440(M2C_FIELD(M2C_FIELD(arg0, void **, 0x54), s16 *, 0xA));
                    fn_11_3E684(arg0 + 0x40, M2C_FIELD(temp_r28, s16 *, 4), M2C_FIELD(arg0, void **, 0x54), -1);
                }
            } else if (temp_r0 != 4) {
                if (temp_r0 < 4) {
                    temp_r3_2 = (void *) (fn_11_34440(M2C_FIELD(temp_r28, s16 *, 4)));
                    M2C_FIELD(temp_r3_2, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 4) | 4);
                }
            } else {
                var_r29 = 0;
loop_17:
                temp_r3_3 = fn_11_33EB8(temp_r3, M2C_FIELD(temp_r28, s16 *, 4), var_r29);
                if (temp_r3_3 >= 0) {
                    temp_r3_4 = (void *) (fn_11_34440((s16) temp_r3, temp_r3_3));
                    var_r29 += 1;
                    M2C_FIELD(temp_r3_4, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 4) | 4);
                    goto loop_17;
                }
            }
        } else {
            var_r29_2 = 0;
loop_13:
            temp_r3_5 = fn_11_33EB8(temp_r3, M2C_FIELD(temp_r28, s16 *, 4), var_r29_2);
            if (0 <= temp_r3_5) {
                fn_11_3AB7C(0, temp_r3, (s16) temp_r3_5);
                var_r29_2 += 1;
                goto loop_13;
            }
        }
        fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}

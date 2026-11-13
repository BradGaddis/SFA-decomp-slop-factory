#include "types.h"

extern s32 fn_11_33EB8(u8, s32, s32);
extern u8 *fn_11_34440(s32);
extern u32 fn_11_341F0(u8, s16);
extern void fn_11_3AB7C(s32, s32, s32);
extern void fn_11_3E684(void *, s32, void *, s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
__declspec(section ".data") extern const f32 lbl_11_rodata_1530;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_3901C(u8 *arg0) {
    s16 temp_r0;
    u8 temp_r3;
    void *temp_r28;
    u8 *temp_r3_3;
    s32 i;

    temp_r28 = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x38) > lbl_11_rodata_1530) {
        return;
    }
    temp_r0 = M2C_FIELD(temp_r28, s16 *, 2);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x50);
    switch (temp_r0) {
    case 0:
        fn_11_34440(M2C_FIELD(M2C_FIELD(arg0, void **, 0x54), s16 *, 0xA));
        fn_11_3E684(arg0 + 0x40, M2C_FIELD(temp_r28, s16 *, 4), M2C_FIELD(arg0, void **, 0x54), -1);
        break;
    case 1: {
        u8 u = temp_r3;
        if (fn_11_341F0(u, M2C_FIELD(temp_r28, s16 *, 4)) != 0) {
            fn_11_3AB7C(0, u, M2C_FIELD(temp_r28, s16 *, 4));
        }
        break;
    }
    case 2: {
        u8 u = temp_r3;
        for (i = 0;; i++) {
            s32 r = fn_11_33EB8(u, M2C_FIELD(temp_r28, s16 *, 4), i);
            if (r < 0) {
                break;
            }
            fn_11_3AB7C(0, u, r);
        }
        break;
    }
    case 3:
        /* add `extern f32 fn_11_34440(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_3 = fn_11_34440(M2C_FIELD(temp_r28, s16 *, 4));
        M2C_FIELD(temp_r3_3, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 4) | 4);
        break;
    case 4: {
        u8 u = temp_r3;
        for (i = 0;; i++) {
            s32 r = fn_11_33EB8(u, M2C_FIELD(temp_r28, s16 *, 4), i);
            if (r < 0) {
                break;
            }
            temp_r3_3 = fn_11_34440(u);
            M2C_FIELD(temp_r3_3, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 4) | 4);
        }
        break;
    }
    }
    fn_8003CE84(&lbl_802B2900, arg0);
    fn_8003CFD0(&lbl_802B2900, arg0);
}

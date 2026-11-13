#include "types.h"


extern "C" {
extern M2C_UNK fn_8007323C(...);
extern M2C_UNK fn_80072A0C;
extern M2C_UNK fn_80072060;
extern M2C_UNK fn_8007211C;
extern M2C_UNK fn_8003D1D4(...);
extern M2C_UNK fn_8003CFD0(...);
extern M2C_UNK fn_8003CE84(...);
__declspec(section ".data") extern M2C_UNK lbl_8020B2A0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803853A0;

void fn_80072F98(void * __restrict arg0, void const * __restrict arg1) {
    void *self = arg0;
    u32 temp_ret;
    u32 temp_r3;

    if ((u32) M2C_FIELD(&lbl_803853A0, u32 *, 4) != 0) {
        fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_803853A0, u32 *, 4));
        fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(&lbl_803853A0, u32 *, 4));
    }
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, (u32) self, -1U, 0x400U);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x24C;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B2A0;
        M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x3A) = 1;
        M2C_FIELD(temp_r3, void (**)(s32), 0x24) = (void (*)(int))(fn_8007211C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_80072060);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)())(fn_80072A0C);
        M2C_FIELD(temp_r3, s8 *, 0x23C) = 1;
        M2C_FIELD(&lbl_803853A0, u32 *, 4) = temp_r3;
        fn_8007323C(1U, M2C_BITWISE(f32, temp_ret));
    }
}
}

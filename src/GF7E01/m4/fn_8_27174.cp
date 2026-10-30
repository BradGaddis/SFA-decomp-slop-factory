#include "types.h"
extern "C" M2C_UNK fn_8_39BB0(M2C_UNK *, M2C_UNK);
extern "C" s32 fn_8_3B57C(M2C_UNK *, s32, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8_3B644(M2C_UNK *, M2C_UNK, M2C_UNK *);
extern "C" M2C_UNK fn_8_3B768(s32, s32);

extern "C" void fn_8_27174(s32 a, s32 b, s32 c) {
    u8 spC[0xc];
    u8 sp8[4];

    fn_8_3B644((M2C_UNK *)spC, b, (M2C_UNK *)sp8);
    fn_8_3B768(a, fn_8_3B57C((M2C_UNK *)spC, c, 0, -1));
    fn_8_39BB0((M2C_UNK *)spC, -1);
}

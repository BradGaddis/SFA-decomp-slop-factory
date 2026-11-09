#include "types.h"

typedef struct S_e {
    u8 pad_000[0x2A0];
    s16 f_2A0;
    u8 pad_2A2[0x96];
    s32 f_338;
} S_e;

extern s32 fn_801BCD74(s32, s32, s32, s32, s32, s32, s32, s32);

void fn_801BCEF0(S_e *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 s1;
    s16 c1;
    s32 s2;
    s16 c2;
    s32 r8;
    s32 r9;
    s32 r72;
    s32 r62;

    s1 = arg0->f_338;
    c1 = M2C_FIELD(arg0, s16 *, 0x2A0);
    s2 = M2C_FIELD(arg0, s32 *, 0x33C);
    c2 = M2C_FIELD(arg0, s16 *, 0x2A2);

    r8 = s2 * 0x10;
    r9 = (s2 * 8) + (s1 * 8 * c1);

    M2C_FIELD(arg0, u8 **, 0x124) = M2C_FIELD(arg0, u8 **, 0x294) + r9;
    M2C_FIELD(arg0, u8 **, 0x12C) = M2C_FIELD(arg0, u8 **, 0x298) + r9;

    r72 = r8 + (s1 * 0x10 * c2);
    M2C_FIELD(arg0, u8 **, 0x134) = M2C_FIELD(arg0, u8 **, 0x29C) + r72;
    M2C_FIELD(arg0, s32 *, 0x13C) = M2C_FIELD(arg0, s32 *, 0x134) + 8;
    M2C_FIELD(arg0, s32 *, 0x144) = M2C_FIELD(arg0, s32 *, 0x134) + (c2 * 8);
    r62 = M2C_FIELD(arg0, s32 *, 0x144);
    M2C_FIELD(arg0, s32 *, 0x14C) = r62 + 8;

    fn_801BCD74((s32) &arg0->pad_000[0x380], (s32) &arg0->pad_000[0x120],
                M2C_FIELD(arg0, s32 *, 0x40), r62, r72, r8, r9, (s32) c2);
}

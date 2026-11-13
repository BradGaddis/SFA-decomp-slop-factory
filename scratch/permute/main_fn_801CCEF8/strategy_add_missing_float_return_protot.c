#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 lo;
    s32 hi;
} Pair;

typedef void (*Fn18)(void *self, u32 a, s32 b, Pair *out);
typedef void (*Fn20)(void *self, u32 a, Pair *out);

s32 fn_801CEB3C(u32 arg0, s32 arg1);

s32 fn_801CCEF8(u32 arg0, u32 arg1, s32 arg2) {
    u8 *p = (u8 *) (arg0 + (arg1 * 0x74));
    s32 result = 0;
    u8 *p2 = p + 0x1318;
    u8 *vt = M2C_FIELD(p, u8 **, 0x131C);
    Pair sp10;
    Pair sp8;
    s32 x;
    u32 b0;

    if (arg2 == 0) {
        result = 0;
    } else if ((M2C_FIELD(p, s32 *, 0x130C) == 0) || (vt == NULL)) {
        result = 0;
    } else {
        ((Fn18) M2C_FIELD(M2C_FIELD(vt, u8 **, 0), Fn18 *, 0x18))(vt, 0, arg2, &sp10);
        ((Fn20) M2C_FIELD(M2C_FIELD(vt, u8 **, 0), Fn20 *, 0x20))(vt, 1, &sp10);
        if (sp10.hi < arg2) {
            x = arg2 - sp10.hi;
            ((Fn18) M2C_FIELD(M2C_FIELD(vt, u8 **, 0), Fn18 *, 0x18))(vt, 0, x, &sp8);
            ((Fn20) M2C_FIELD(M2C_FIELD(vt, u8 **, 0), Fn20 *, 0x20))(vt, 1, &sp8);
            if (sp8.hi < x) {
                /* add `extern f32 fn_801CEB3C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                /* add `extern f32 fn_801CEB3C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                result = fn_801CEB3C(arg0, -0xFFFBF5);
            }
        }
        if (M2C_FIELD(p2, s32 *, 0x20) >= 0) {
            M2C_FIELD(p2, s32 *, 0x20) = M2C_FIELD(p2, s32 *, 0x20) + arg2;
        }
        M2C_FIELD(arg0, s32 *, 0x44) = 1;
    }
    return result;
}

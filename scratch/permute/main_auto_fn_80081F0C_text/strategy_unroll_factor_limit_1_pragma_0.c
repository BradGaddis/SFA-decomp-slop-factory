#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_8022C1E0[];
extern const f32 lbl_803882D4;
extern const f32 lbl_80388338;

extern void fn_80094B80(void *p, s32 n, f32 f);

u32 fn_80081F0C(u32 arg0) {
    u8 *p2;
    u8 *p;
    u32 ret;
    s32 t;
    u8 *q;
    u8 b;

    p = (u8 *)arg0;
    ret = arg0;
    p2 = p + 0x330;
    if (*(f32 *)((u8 *)arg0 + 0x260) <= lbl_803882D4) {
        *(s8 *)(p + 0x216) = 0;
        *(s32 *)(p + 0x100) = 0;
        *(s32 *)(p + 0x2D4) = 0;
        *(s32 *)(p + 0x2D4) = 0;
        *(s8 *)(p + 0x3A4) = 0;
        *(f32 *)(p + 0x148) = *(f32 *)(p + 0x148) + *(f32 *)(p + 0x318);
        *(f32 *)(p + 0x14C) = *(f32 *)(p + 0x14C) + *(f32 *)(p + 0x31C);
        *(f32 *)(p + 0x150) = *(f32 *)(p + 0x150) + *(f32 *)(p + 0x320);
        b = *(u8 *)(p + 0x200);
        q = *(u8 **)(p + 0x32C);
        t = *(s16 *)(lbl_8022C1E0 + (s8)(*(u8 *)(p + 0x1FE)) * 12 + 8);
        if (t != 1) {
            if (*(s16 *)(q + 6) != (s8)b + 0x21) {
                fn_80094B80(q, (s8)b + 0x21, __fres(lbl_80388338));
                if (t == 0) {
                    fn_80094B80(p2, (s8)b + 0x21, __fres(lbl_80388338));
                }
            }
        }
        ret = 1;
        *(s8 *)(p + 0x1FE) = (s8)ret;
        *(s8 *)(p + 0x1FF) = 2;
    }
    return ret;
}

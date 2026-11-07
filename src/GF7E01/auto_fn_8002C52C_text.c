#include "types.h"

extern f64 __fabs(f64);
extern f32 lbl_80385B08;
extern f32 lbl_80387200;
extern void fn_800CC4C0(void *a, s32 b, void *c, f32 d, f32 e, s32 f, s32 g, s32 h, s32 i);

void fn_8002C52C(s32 arg0, u8 *arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 v72 = *(s16 *)(arg1 + i * 2 + 72);
        s32 v64 = *(s16 *)(arg1 + i * 2 + 64);
        u8 *p31 = (u8 *)arg0 + i * 4;
        u8 *p30 = arg1 + i * 4;

        *(f32 *)(p31 + 620) = *(f32 *)(p31 + 620) - lbl_80385B08;
        fn_800CC4C0((u8 *)((u8 *)arg0 + i * 12) + 376, arg0, arg1 + i * 12,
                    (f32)__fabs(*(f32 *)(p30 + 48)), lbl_80387200, v64,
                    (u8)(v72 == 0), (u8)(v64 == 5), 1);
    }
}

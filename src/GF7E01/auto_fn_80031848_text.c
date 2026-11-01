#include "types.h"

extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038734C;
extern s32 fn_801F6038(s32);

u32 fn_80031848(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sign;
    s32 diff;
    s32 n;
    s32 v;
    s32 r;

    n = (s32) ((f32) (s32) arg3 * lbl_80385B08);
    if (n <= 0) {
        n = 1;
    }
    diff = (s32) (arg1 - arg0);
    sign = (s32) ((u32) diff >> 0x1F);
    r = fn_801F6038(diff);
    if (r <= n) {
        return arg1;
    }
    v = (s32) (((f32) (s32) (diff * arg2) / lbl_80385AF8) / lbl_8038734C);
    if (fn_801F6038(v) <= n) {
        v = n;
        if (sign != 0) {
            v = -n;
        }
    }
    return arg0 + v;
}

#include "types.h"
extern u8 lbl_803857A8[];
extern void fn_80134600(u32* a, u32* b);
extern void fn_801F7320(...);
extern u32* fn_8012EE04(u32 size, s32 flag);
extern void fn_801307B4(s32 a, u32 b, u32 c, u32 d, s32 e, s32 f, u32* g);
void fn_80130C38(u32 arg0, u32 arg1, u32* arg2) {
    char buf[24]; u32 a; u32 b; s32 n; u32* p; u32* dst; s32 i;
    fn_80134600(&a, &b);
    fn_801F7320(buf, lbl_803857A8, arg0);
    n = 0;
    if (arg2 != 0) {
        for (p = arg2; *p != 0; p++) { n++; }
    }
    /* add `extern f32 fn_8012EE04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    dst = fn_8012EE04((n + 2) * 4, 1);
    dst[0] = (u32) buf;
    for (i = 1; i < n + 1; i++) { dst[i] = arg2[i - 1]; }
    fn_801307B4(-1, arg1, a, b, 0, n + 1, dst);
}

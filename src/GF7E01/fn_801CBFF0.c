#include "types.h"

extern f32 lbl_8021A374;
extern f32 lbl_8021A378;
extern f32 lbl_8021A37C;
extern f64 fn_801FFD20(f32 x);
extern void fn_801A2404(void *obj, s32 a, s32 b);

void fn_801CBFF0(u8 *arg0, s32 arg1) {
    u8 *p;
    void *obj;
    s32 x;
    s32 y;
    f32 b;
    f32 l;

    p = *(u8 **)(arg0 + 0x1FFC);
    obj = *(void **)p;
    if (obj == 0) {
        return;
    }
    if (arg1 == 1000) {
        y = 0;
        x = 0;
    } else {
        l = (f32)fn_801FFD20((f32)arg1);
        b = lbl_8021A374 * (l - lbl_8021A378);
        l = lbl_8021A37C * b;
        x = (s32)b;
        y = (s32)l;
        x = x - y * 100;
    }
    fn_801A2404(obj, y, x);
}

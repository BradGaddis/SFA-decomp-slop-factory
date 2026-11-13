#include "types.h"

extern const f32 lbl_11_rodata_15D8;
extern const f32 lbl_11_rodata_162C;
extern const f32 lbl_11_rodata_1630;
extern const f32 lbl_802A2B50[];

extern void fn_8015E904(void *);
extern void fn_8015E8DC(void *, void *, f32);

s32 fn_11_3C504(f32 * __restrict self, f32 * __restrict out, f32 a, f32 b) {
    f32 *self_ = self;
    f32 buf[4] __attribute__((aligned(16)));

    if (*self_ != lbl_11_rodata_15D8) {
        return -1;
    }
    out[1] = lbl_11_rodata_15D8;
    fn_8015E904(buf);
    fn_8015E8DC(self_ + 4, buf, a);
    if (lbl_11_rodata_15D8 == b) {
        f32 k = lbl_802A2B50[0];
        f32 t = k * a;
        fn_8015E8DC(self_ + 8, buf, t);
        self_[12] = k;
        *self_ = lbl_11_rodata_1630 * a / t;
        self_[13] = lbl_802A2B50[1];
        self_[14] = lbl_802A2B50[2];
    } else {
        *self_ = b;
        fn_8015E8DC(self_ + 8, buf, lbl_11_rodata_1630 * a / b);
        self_[12] = lbl_802A2B50[0];
        self_[13] = lbl_802A2B50[1];
        self_[14] = lbl_802A2B50[2];
    }
    return 0;
}

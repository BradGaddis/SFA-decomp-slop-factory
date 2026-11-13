#include "types.h"

extern const f32 lbl_11_rodata_15D8;
extern const f32 lbl_11_rodata_162C;
extern const f32 lbl_11_rodata_1630;
extern const f32 lbl_802A2B50[];

extern void fn_8015E904(void *);
extern void fn_8015E8DC(void *, void *, f32);

s32 fn_11_3C504(f32 *self, f32 *out, f32 a, f32 b) {
    f32 buf[4] __attribute__((aligned(16)));

    if (!(*self != lbl_11_rodata_15D8)) {
        return 0;
    }
        return -1;
        }
        out[1] = lbl_11_rodata_15D8;
        fn_8015E904(buf);
        fn_8015E8DC(self + 4, buf, a);
        if (lbl_11_rodata_15D8 == b) {
        f32 k = lbl_802A2B50[0];
        f32 t = k * a;
        fn_8015E8DC(self + 8, buf, t);
        self[12] = k;
        *self = lbl_11_rodata_1630 * a / t;
        self[13] = lbl_802A2B50[1];
        self[14] = lbl_802A2B50[2];
        } else {
        *self = b;
        fn_8015E8DC(self + 8, buf, lbl_11_rodata_1630 * a / b);
        self[12] = lbl_802A2B50[0];
        self[13] = lbl_802A2B50[1];
        self[14] = lbl_802A2B50[2];
}

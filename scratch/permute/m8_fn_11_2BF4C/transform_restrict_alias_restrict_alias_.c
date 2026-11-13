#include "types.h"

extern const f32 lbl_11_rodata_1378;

extern void fn_8015D214(void *);
extern void fn_801621B0(s32, f32);

void fn_11_2BF4C(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *p;
    s32 i;
    s32 j;

    p = self_;
    for (i = 0; i < 4; i++) {
        fn_8015D214(p + 0x1e0);
        fn_801621B0(1770, lbl_11_rodata_1378);
        p += 0x40;
    }
    p = self_;
    for (j = 0; j < 4; j++) {
        fn_8015D214(p + 0xe0);
        fn_801621B0(1770, lbl_11_rodata_1378);
        p += 0x40;
    }
}

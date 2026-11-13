#include "types.h"

extern void fn_8015D214(void *);
extern void fn_801621B0(s32, f32);
extern f32 lbl_11_rodata_1378[];

void fn_11_2BF4C(u8 *a) {
    s32 i;
    u8 *p;
    /DECL[0]*/

    p = a;
    for (i = 0; i < 4; i++) {
        fn_8015D214(p + 0x1E0);
        fn_801621B0(0x6EA, lbl_11_rodata_1378[0]);
        p += 0x40;
    }
    p = a;
    for (i = 0; i < 4; i++) {
        fn_8015D214(p + 0xE0);
        fn_801621B0(0x6EA, lbl_11_rodata_1378[0]);
        p += 0x40;
    }
}

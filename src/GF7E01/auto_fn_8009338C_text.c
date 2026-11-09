#include "types.h"

extern u8 lbl_802CAFF0[];
extern u8 lbl_802CD490[];

extern void fn_80014538(void *out, void *d, void *c);
extern void fn_80011CCC(void *dst, void *src);
extern void fn_8015D214(void *p);
extern void fn_80162418(u32 a, void *p, f32 f);

s32 fn_8009338C(u32 arg0, u8 *arg1, s32 arg2, u8 *arg3, u8 *arg4, f32 farg0) {
    u8 sp8[0x28];
    s32 i;
    for (i = 0; i < arg2; i++) {
        fn_80014538(sp8, arg4, arg3);
        fn_80011CCC(lbl_802CAFF0 + i * 0x40, sp8);
        arg3 += 0x30;
        arg4 += 0x30;
    }
    fn_80011CCC(lbl_802CD490, arg1);
    fn_8015D214(lbl_802CD490);
    fn_80162418(arg0, lbl_802CAFF0, farg0);
    return 0;
}

#define fn_800932F4__FPvPviPUcPUc fn_800932F4
#include "types.h"

extern "C" {
extern "C" u8 lbl_802CAFF0[];
void fn_80014538(void *, void *, void *);
void fn_80011CCC(void *, void *);
void fn_8015D214(void *);
void fn_801623D4(void *, void *);
}

s32 fn_800932F4(void *a0, void *a1, s32 a2, u8 *a3, u8 *a4) {
    u8 buf[0x2C];
    s32 i;

    for (i = 0; i < a2; i++) {
        fn_80014538(buf, a4 + i * 0x30, a3 + i * 0x30);
        fn_80011CCC(lbl_802CAFF0 + i * 0x40, buf);
    }
    fn_8015D214(a1);
    fn_801623D4(a0, lbl_802CAFF0);
    return 0;
}

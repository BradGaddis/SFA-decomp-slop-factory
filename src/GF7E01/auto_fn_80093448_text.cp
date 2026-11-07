#define fn_80093448__FPvPviPUcPUc fn_80093448
#include "types.h"

extern "C" {
extern "C" u8 lbl_802CAFF0[];
extern "C" u8 lbl_802CD450[];
void fn_80014538(void *, void *, void *);
void fn_80011CCC(void *, void *);
void fn_8015D214(void *);
void fn_801623D4(void *, void *);
}

s32 fn_80093448(void *a0, void *a1, s32 count, u8 *a3, u8 *a4) {
    u8 buf[0x2C];
    s32 i;

    for (i = 0; i < count; i++) {
        fn_80014538(buf, (u8 *)a4 + i * 0x30, (u8 *)a3 + i * 0x30);
        fn_80011CCC(lbl_802CAFF0 + i * 0x40, buf);
    }
    fn_80011CCC(lbl_802CD450, a1);
    fn_8015D214(lbl_802CD450);
    fn_801623D4(a0, lbl_802CAFF0);
    return 0;
}

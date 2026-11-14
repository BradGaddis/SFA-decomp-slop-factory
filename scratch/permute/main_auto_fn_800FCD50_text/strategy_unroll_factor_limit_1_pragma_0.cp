#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 pad00[0x18];
    s32 type;
    u8 pad1C[8];
    s32 x24;
} Ent;

extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802D80D0[];
extern "C" s32 lbl_80385B04;
extern "C" f32 lbl_80389D40;
extern "C" u8 *lbl_80386328;
extern "C" u8 *lbl_80386338;
extern "C" void fn_800FEFBC(s32, s32);
extern "C" void fn_800FD76C(s32, s32);

extern "C" void fn_800FCD50(void) {
    Ent *p;
    s32 i;

    if ((*(u16 *)(lbl_802A2B60 + 0x148) & 0x100) != 0) {
        return;
    }
    *(s32 *)(lbl_80386328 + 0x15C) -= (s32)((f32)lbl_80385B04 * lbl_80389D40);
    p = (Ent *)lbl_802D80D0;
    for (i = 0; i < 0x80; i++) {
        if (p[i].type == 6 || p[i].type == 4 || p[i].type == 5) {
            p[i].x24 = 0x4000;
        }
    }
    if (lbl_80386328 != 0) {
        fn_800FEFBC(0, 1);
    }
    if (lbl_80386338 != 0) {
        fn_800FD76C(0, 1);
    }
}

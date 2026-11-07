#include "types.h"

extern "C" {
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;
extern f32 lbl_80386F78;
extern u32 fn_8003CFD0(void *arg0, u32 arg1);

u32 fn_80020F44(u32 arg0) {
    u32 *p;

    p = *(u32 **)(arg0 + 0xE8);
    if ((p != 0) && (*p == *(u32 *)(arg0 + 0xEC))) {
        p = *(u32 **)(arg0 + 0xE8);
    } else {
        p = 0;
    }
    if (p == 0) {
        return fn_8003CFD0(lbl_802B2900, arg0);
    }
    *(f32 *)(arg0 + 0xE4) = *(f32 *)(arg0 + 0xE4) - lbl_80385B08;
    if (*(f32 *)(arg0 + 0xE4) <= lbl_80386F78) {
        arg0 = fn_8003CFD0(lbl_802B2900, arg0);
    }
    return arg0;
}
}

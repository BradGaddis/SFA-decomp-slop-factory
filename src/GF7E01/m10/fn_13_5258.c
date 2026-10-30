#include "types.h"

extern f32 lbl_80385B08;
extern void fn_800D31D8(void *, s32, f32);
extern void fn_8003CFD0(void *, void *);
extern u8 lbl_802B2900[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6A4;

void fn_13_5258(u8 *p) {
    *(f32 *)(p + 0xD0) -= lbl_80385B08;
    if (*(f32 *)(p + 0xD0) <= lbl_13_rodata_6A0) {
        u8 *q = *(u8 **)(p + 0xC0);
        u8 ok = 0;
        if (q != 0 && *(u32 *)q == *(u32 *)(p + 0xC4)) {
            ok = 1;
        }
        if (ok) {
            fn_800D31D8(p + 0xC0, 1, lbl_13_rodata_6A4);
        }
        fn_8003CFD0(lbl_802B2900, p);
    }
}

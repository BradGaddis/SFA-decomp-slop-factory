#include "types.h"

extern const f32 lbl_80385B00;

u32 fn_801EFB1C(f32 f);

u32 fn_7_81F8(u8 *obj) {
    s32 r = 0;
    u32 v = *(u32 *) (obj + 0x318);
    u32 n;

    v = fn_801EFB1C((f32) v + lbl_80385B00);
    *(u32 *) (obj + 0x318) = v;
    if (v >= *(u16 *) (*(u8 **) (obj + 0x300) + 4)) {
        n = *(u16 *) (*(u8 **) (obj + 0x300) + 4);
        v = *(u32 *) (obj + 0x318);
        *(u32 *) (obj + 0x318) = fn_801EFB1C((f32) v + lbl_80385B00 - (f32) n);
        r = 1;
    }
    return r;
}

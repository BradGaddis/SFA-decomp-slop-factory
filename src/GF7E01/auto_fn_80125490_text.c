#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_8038A894;

extern void fn_80106FBC(void *);
extern void fn_8003CFD0(void *, void *);

void fn_80125490(u8 *arg0) {
    u8 buf[0x80] __attribute__((aligned(16)));
    u16 *p;
    u32 *q;
    s16 t;
    s32 d;

    if (*(u32 *) (*(u32 **) (arg0 + 0x100)) != *(u32 *) (arg0 + 0x104)) {
        if (*(s16 *) (arg0 + 0x108) == 0x1A) {
            p = *(u16 **) (arg0 + 0x114);
            *p &= 0x7FFF;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(buf);
    t = *(s16 *) (arg0 + 0x10A);
    d = *(s32 *) (buf + 0x6C) - t;
    if (d > 4) {
        q = *(u32 **) (arg0 + 0x100);
        if ((q != 0) && (*(u32 *) q == *(u32 *) (arg0 + 0x104))) {
            *(f32 *) ((u8 *) q + 0x15C) = lbl_8038A894;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

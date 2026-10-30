#include "types.h"

extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_80121A08(void *, s32);
extern u8 lbl_802B2900[];

void fn_12_19DCC(u8 *arg0) {
    u16 f;

    fn_8008C92C(arg0 + 0x80, arg0 + 0x1BC, arg0 + 0x1D4, arg0 + 0x1E0, 0, 6, 0);
    f = *(u16 *) (arg0 + 8);
    if (f != 0 && *(u32 *) (*(u8 **) (arg0 + 0x18) + 0x158) == 1) {
        if (f != 0) {
            fn_8003CE84(lbl_802B2900, arg0);
        }
        if (*(u8 *) (arg0 + 0x1F1) == 0xF) {
            fn_80121A08(arg0 + 0x80, 0x18);
        }
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

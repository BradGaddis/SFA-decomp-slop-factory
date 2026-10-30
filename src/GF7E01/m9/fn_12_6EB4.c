#include "types.h"

extern void fn_8003CFD0(void *, void *);
extern u8 lbl_802B2900[];

void fn_12_6EB4(u8 *arg0) {
    u32 *p = *(u32 **) (arg0 + 0x294);

    if (p != NULL && *(u32 *) (arg0 + 0x298) != *p) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

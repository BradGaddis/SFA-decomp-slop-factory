#include "types.h"

extern u32 lbl_80386780;
extern void* lbl_802DE9C0[32];
extern void* lbl_802DE940[32];

void fn_80146030(void) {
    u32 i;

    lbl_80386780 = 0;
    for (i = 0; i < 32; i++) {
        lbl_802DE940[i] = lbl_802DE9C0[i] = 0;
    }
}

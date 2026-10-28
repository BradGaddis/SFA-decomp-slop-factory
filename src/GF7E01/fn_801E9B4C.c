#include "types.h"

extern u32 lbl_803839C0[6];
void fn_801E8E64(void *, u32);
void fn_801E8E7C(void *);

void fn_801E9B4C(u32 arg0) {
    u32 sp[4];

    fn_801E8E64(sp, 2);
    sp[2] = arg0;
    lbl_803839C0[0] = -1;
    fn_801E8E7C(sp);
}

#pragma ppc_unroll_factor_limit 1
#include "types.h"
typedef struct { s32 used; s32 unk4; s32 unk8; } Slot;
extern Slot lbl_8036560C[0x20];
extern u8 lbl_80219BE8;
extern void fn_801AB68C(void *);
s32 *fn_801ACFAC(void)
{
    s32 i;
    Slot *p;
    for (i = 0; i < 0x20; i++) {
        if (lbl_8036560C[i].used == 0) goto found;
    }
    i = 0x20;
found:;
    if (i == 0x20) {
        fn_801AB68C(&lbl_80219BE8);
        return NULL;
    }
    p = &lbl_8036560C[i];
    p->used = 1;
    return (s32 *) p;
}

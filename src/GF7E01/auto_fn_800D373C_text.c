#include "types.h"

extern s16 lbl_802D3FE0[];
void fn_800F54D4(void);

void fn_800D373C(void) {
    s32 i;

    for (i = 0; i < 0x29D; i++) {
        lbl_802D3FE0[i] = (s16) i;
    }
    fn_800F54D4();
}

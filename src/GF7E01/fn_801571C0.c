#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_801571C0(void) {
    CHECK_GXBEGIN(543, "fn_801571C0");
    __GXData->vcdLo = 0;
    SET_REG_FIELD(0, __GXData->vcdLo, 2, 9, 1);
    __GXData->vcdHi = 0;
    __GXData->hasNrms = 0;
    __GXData->hasBiNrms = 0;
    __GXData->dirtyState |= 8;
}

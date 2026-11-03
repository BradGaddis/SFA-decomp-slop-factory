#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80157A30(u8 nTexGens) {
    CHECK_GXBEGIN(1172, "fn_80157A30");
    SET_REG_FIELD(1174, __GXData->genMode, 4, 0, nTexGens);
    GX_WRITE_XF_REG(0x3F, nTexGens);
    __GXData->dirtyState |= 4;
}

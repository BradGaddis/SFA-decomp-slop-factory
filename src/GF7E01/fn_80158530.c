#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158530(u8 width, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(440, "fn_80158530");
    SET_REG_FIELD(441, __GXData->lpSize, 8, 0, width);
    SET_REG_FIELD(442, __GXData->lpSize, 3, 16, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}

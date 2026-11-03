#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158570(u8 pointSize, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(484, "fn_80158570");
    SET_REG_FIELD(485, __GXData->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(486, __GXData->lpSize, 3, 19, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}

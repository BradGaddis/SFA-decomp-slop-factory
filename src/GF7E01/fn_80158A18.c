#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158A18(GXCopyMode mode) {
    CHECK_GXBEGIN(1410, "fn_80158A18");
    SET_REG_FIELD(1411, __GXData->cpDisp, 2, 12, mode);
    SET_REG_FIELD(1411, __GXData->cpTex, 2, 12, 0);
}

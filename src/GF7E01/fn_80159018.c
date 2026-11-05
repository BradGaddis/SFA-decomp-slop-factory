#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80159018(GXGamma gamma) {
    CHECK_GXBEGIN(1741, "fn_80159018");
    SET_REG_FIELD(1742, __GXData->cpDisp, 2, 7, gamma);
}

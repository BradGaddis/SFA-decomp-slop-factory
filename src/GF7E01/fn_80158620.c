#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158620(GXBool enable) {
    u32 reg;

    CHECK_GXBEGIN(613, "fn_80158620");

    SET_REG_FIELD(615, __GXData->genMode, 1, 19, enable);
    reg = 0xFE080000;
    GX_WRITE_RAS_REG(reg);
    GX_WRITE_RAS_REG(__GXData->genMode);
}

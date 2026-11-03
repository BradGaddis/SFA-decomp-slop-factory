#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80159320(void) {
    u32 reg;

    CHECK_GXBEGIN(2003, "fn_80159320");
    reg = 0x550003FF;
    GX_WRITE_RAS_REG(reg);
    reg = 0x560003FF;
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
}

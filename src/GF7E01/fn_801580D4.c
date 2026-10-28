#include <dolphin.h>
#include "__gx.h"

void fn_801580D4(GXBool dither) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(758, reg, 1, 2, dither);
    GX_SET_PE_REG(1, reg);
}

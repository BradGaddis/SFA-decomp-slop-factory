#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158D98(GXColor clear_clr, u32 clear_z) {
    u32 reg;

    CHECK_GXBEGIN(1596, "fn_80158D98");
    ASSERTMSGLINE(1598, clear_z <= 0xFFFFFF, "fn_80158D98: Z clear value is out of range");

    reg = 0;
    SET_REG_FIELD(1601, reg, 8, 0, clear_clr.r);
    SET_REG_FIELD(1602, reg, 8, 8, clear_clr.a);
    SET_REG_FIELD(1602, reg, 8, 24, 0x4F);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    SET_REG_FIELD(1607, reg, 8, 0, clear_clr.b);
    SET_REG_FIELD(1608, reg, 8, 8, clear_clr.g);
    SET_REG_FIELD(1608, reg, 8, 24, 0x50);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    SET_REG_FIELD(1613, reg, 24, 0, clear_z);
    SET_REG_FIELD(1613, reg, 8, 24, 0x51);
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
}

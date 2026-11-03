#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158A3C(GXFBClamp clamp) {
    u8 clmpB;
    u8 clmpT;

    CHECK_GXBEGIN(1431, "fn_80158A3C");

    clmpT = (clamp & GX_CLAMP_TOP) == 1;
    clmpB = (clamp & GX_CLAMP_BOTTOM) == 2;

    SET_REG_FIELD(1435, __GXData->cpDisp, 1, 0, clmpT);
    SET_REG_FIELD(1436, __GXData->cpDisp, 1, 1, clmpB);

    SET_REG_FIELD(1438, __GXData->cpTex, 1, 0, clmpT);
    SET_REG_FIELD(1439, __GXData->cpTex, 1, 1, clmpB);
}

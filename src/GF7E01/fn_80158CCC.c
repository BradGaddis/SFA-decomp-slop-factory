#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale);

static inline u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale);

static inline u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale) {
    u32 count;
    u32 realHt;
    u32 iScaleD;

    count = (efbHt - 1) * 0x100;
    realHt = (count / iScale) + 1;

    iScaleD = iScale;

    if (iScaleD > 0x80 && iScaleD < 0x100) {
        while (iScaleD % 2 == 0) {
            iScaleD /= 2;
        }

        if (efbHt % iScaleD == 0) {
            realHt++;
        }
    }

    if (realHt > 0x400) {
        realHt = 0x400;
    }

    return realHt;
}

u32 fn_80158CCC(f32 vscale) {
    u8 enable;
    u32 iScale;
    u32 ht;
    u32 reg;

    CHECK_GXBEGIN(1557, "fn_80158CCC");

    ASSERTMSGLINE(1559, vscale >= 1.0f, "fn_80158CCC: Vertical scale must be >= 1.0");

    iScale = (u32) (256.0f / vscale) & 0x1FF;
    enable = (iScale != 256);

    reg = 0;
    SET_REG_FIELD(1566, reg, 9, 0, iScale);
    SET_REG_FIELD(1566, reg, 8, 24, 0x4E);
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
    SET_REG_FIELD(1571, __GXData->cpDisp, 1, 10, enable);
    ht = (u32)GET_REG_FIELD(__GXData->cpDispSize, 10, 10) + 1;
    return __GXGetNumXfbLines(ht, iScale);
}

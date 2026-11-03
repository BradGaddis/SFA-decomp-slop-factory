#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158838(u16 left, u16 top, u16 wd, u16 ht) {
    CHECK_GXBEGIN(1263, "fn_80158838");

    __GXData->cpTexSrc = 0;
    SET_REG_FIELD(1266, __GXData->cpTexSrc, 10,  0, left);
    SET_REG_FIELD(1267, __GXData->cpTexSrc, 10, 10, top);
    SET_REG_FIELD(1267, __GXData->cpTexSrc,  8, 24, 0x49);

    __GXData->cpTexSize = 0;
    SET_REG_FIELD(1271, __GXData->cpTexSize, 10,  0, wd - 1);
    SET_REG_FIELD(1272, __GXData->cpTexSize, 10, 10, ht - 1);
    SET_REG_FIELD(1272, __GXData->cpTexSize,  8, 24, 0x4A);
}

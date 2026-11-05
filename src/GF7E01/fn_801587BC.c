#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_801587BC(u16 left, u16 top, u16 wd, u16 ht) {
    CHECK_GXBEGIN(1235, "fn_801587BC");

    __GXData->cpDispSrc = 0;
    SET_REG_FIELD(1238, __GXData->cpDispSrc, 10,  0, left);
    SET_REG_FIELD(1239, __GXData->cpDispSrc, 10, 10, top);
    SET_REG_FIELD(1239, __GXData->cpDispSrc,  8, 24, 0x49);

    __GXData->cpDispSize = 0;
    SET_REG_FIELD(1243, __GXData->cpDispSize, 10,  0, wd - 1);
    SET_REG_FIELD(1244, __GXData->cpDispSize, 10, 10, ht - 1);
    SET_REG_FIELD(1244, __GXData->cpDispSize,  8, 24, 0x4A);
}

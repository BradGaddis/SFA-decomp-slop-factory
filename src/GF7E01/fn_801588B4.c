#include <dolphin.h>
#include "__gx.h"

void fn_801588B4(u16 wd, u16 ht) {
    u16 stride;

    stride = (int)wd * 2;
    __GXData->cpDispStride = 0;
    SET_REG_FIELD(1300, __GXData->cpDispStride, 10, 0, (stride >> 5));
    SET_REG_FIELD(1300, __GXData->cpDispStride, 8, 24, 0x4D);
}

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_801588B4(u16 wd, u16 ht) {
    u16 stride;

    ASSERTMSGLINE(1293, (wd & 0xF) == 0, "fn_801588B4: Width must be a multiple of 16");
    CHECK_GXBEGIN(1294, "fn_801588B4");

    stride = (int)wd * 2;
    __GXData->cpDispStride = 0;
    SET_REG_FIELD(1300, __GXData->cpDispStride, 10,  0, (stride >> 5) );
    SET_REG_FIELD(1300, __GXData->cpDispStride,  8, 24, 0x4D);
}

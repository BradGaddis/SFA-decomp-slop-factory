#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_8015ACEC(u8 nIndStages) {
    CHECK_GXBEGIN(353, "fn_8015ACEC");
    ASSERTMSGLINE(355, nIndStages <= 4, "fn_8015ACEC: Exceeds max. number of indirect texture stages");
    SET_REG_FIELD(356, __GXData->genMode, 3, 16, nIndStages);
    __GXData->dirtyState |= 6;
}

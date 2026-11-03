#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_801585B0(GXTexCoordID coord, u8 line_enable, u8 point_enable) {
    CHECK_GXBEGIN(529, "fn_801585B0");

    ASSERTMSGLINE(531, coord < GX_MAX_TEXCOORD, "fn_801585B0: Invalid coordinate Id");

    SET_REG_FIELD(533, __GXData->suTs0[coord], 1, 18, line_enable);
    SET_REG_FIELD(534, __GXData->suTs0[coord], 1, 19, point_enable);
    GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
    __GXData->bpSentNot = 0;
}

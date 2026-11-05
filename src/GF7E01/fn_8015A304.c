#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_8015A304(GXTexCoordID coord, u8 s_enable, u8 t_enable) {
    CHECK_GXBEGIN(2054, "fn_8015A304");
    ASSERTMSGLINEV(2056, coord < GX_MAX_TEXCOORD, "%s: bad texcoord specified", "fn_8015A304");
    SET_REG_FIELD(2058, __GXData->suTs0[coord], 1, 16, s_enable);
    SET_REG_FIELD(2059, __GXData->suTs1[coord], 1, 16, t_enable);

    if (__GXData->tcsManEnab & (1 << coord)) {
        GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
        GX_WRITE_RAS_REG(__GXData->suTs1[coord]);
        __GXData->bpSentNot = 0;
    }
}

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void fn_8015A288(GXTexCoordID coord, GXBool enable, u16 ss, u16 ts) {
    CHECK_GXBEGIN(1989, "fn_8015A288");
    ASSERTMSGLINEV(1991, coord < GX_MAX_TEXCOORD, "%s: bad texcoord specified", "fn_8015A288");
    __GXData->tcsManEnab = (__GXData->tcsManEnab & ~(1 << coord)) | (enable << coord);

    if (enable) {
        SET_REG_FIELD(1997, __GXData->suTs0[coord], 16, 0, (u16)(ss - 1));
        SET_REG_FIELD(1998, __GXData->suTs1[coord], 16, 0, (u16)(ts - 1));
        GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
        GX_WRITE_RAS_REG(__GXData->suTs1[coord]);
        __GXData->bpSentNot = 0;
    }
}

#define GXSetFogRangeAdj GXSetFogRangeAdj
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

void GXSetFogRangeAdj(GXBool enable, u16 center, const GXFogAdjTable *table) {
    u32 i;
    u32 range_adj;
    u32 range_c;

    CHECK_GXBEGIN(331, "GXSetFogRangeAdj");

    if (enable) {
        ASSERTMSGLINE(334, table != NULL, "GXSetFogRangeAdj: table pointer is null");
        for (i = 0; i < 10; i += 2) {
            range_adj = 0;
            SET_REG_FIELD(338, range_adj, 12, 0, table->r[i]);
            SET_REG_FIELD(339, range_adj, 12, 12, table->r[i + 1]);
            SET_REG_FIELD(340, range_adj, 8, 24, (i >> 1) + 0xE9);
            GX_WRITE_RAS_REG(range_adj);
        }
    }
    range_c = 0;
    SET_REG_FIELD(346, range_c, 10, 0, center + 342);
    SET_REG_FIELD(347, range_c, 1, 10, enable);
    SET_REG_FIELD(348, range_c, 8, 24, 0xE8);
    GX_WRITE_RAS_REG(range_c);
    __GXData->bpSentNot = 0;
}
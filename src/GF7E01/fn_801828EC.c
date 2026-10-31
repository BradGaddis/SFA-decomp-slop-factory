#define GDSetIndTexMtx fn_801828EC
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetIndTexMtx(GXIndTexMtxID mtx_id, const f32 offset[2][3], s8 scale_exp) {
    u32 id_offset;

    switch (mtx_id) {
    case GX_ITM_0:
        id_offset = 0;
        break;
    case GX_ITM_1:
        id_offset = 3;
        break;
    case GX_ITM_2:
        id_offset = 6;
        break;
    default:
        ASSERTMSGLINE(111, 0, "GDSetIndTexMtx: Invalid matrix id");
        break;
    }

    scale_exp += 17;

    GDWriteBPCmd(BP_IND_MTX(
        (s32)(offset[0][0] * 0x400) & 0x7FF,
        (s32)(offset[1][0] * 0x400) & 0x7FF,
        scale_exp & 3,
        6 + id_offset
    ));

    GDWriteBPCmd(BP_IND_MTX(
        (s32)(offset[0][1] * 0x400) & 0x7FF,
        (s32)(offset[1][1] * 0x400) & 0x7FF,
        (scale_exp >> 2) & 3,
        7 + id_offset
    ));

    GDWriteBPCmd(BP_IND_MTX(
        (s32)(offset[0][2] * 0x400) & 0x7FF,
        (s32)(offset[1][2] * 0x400) & 0x7FF,
        (scale_exp >> 4) & 3,
        8 + id_offset
    ));
}

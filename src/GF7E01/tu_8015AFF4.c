/* GXTev.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015AFF4-0x8015B0AC (184 bytes)
 * covers these retail split units, in order:
 *   0x8015AFF4  fn_8015AFF4   (GXSetTevKColorSel)
 *   0x8015B050  fn_8015B050   (GXSetTevKAlphaSel)
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

void fn_8015AFF4(GXTevStageID stage, GXTevKColorSel sel) {
    u32* Kreg;

    CHECK_GXBEGIN(872, "GXSetTevKColorSel");
    ASSERTMSGLINE(873, stage < GX_MAX_TEVSTAGE, "GXSetTevKColor*: Invalid Tev Stage Index");

    Kreg = &__GXData->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(0x36E, *Kreg, 5, 14, sel);
    } else {
        SET_REG_FIELD(0x370, *Kreg, 5, 4, sel);
    }

    GX_WRITE_RAS_REG(*Kreg);
    __GXData->bpSentNot = 0;
}

void fn_8015B050(GXTevStageID stage, GXTevKAlphaSel sel) {
    u32* Kreg;

    CHECK_GXBEGIN(905, "GXSetTevKAlphaSel");
    ASSERTMSGLINE(906, stage < GX_MAX_TEVSTAGE, "GXSetTevKColor*: Invalid Tev Stage Index");

    Kreg = &__GXData->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(911, *Kreg, 5, 19, sel);
    } else {
        SET_REG_FIELD(913, *Kreg, 5, 9, sel);
    }

    GX_WRITE_RAS_REG(*Kreg);
    __GXData->bpSentNot = 0;
}

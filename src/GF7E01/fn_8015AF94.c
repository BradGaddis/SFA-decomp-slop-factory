/* GXTev.c: shipped SDK source, reproduced as the retail object fn_8015AF94.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

#define GXSetTevColor fn_8015AF94
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void GXSetTevColor(GXTevRegID id, GXColor color) {
    u32 rgba;
    u32 regRA;
    u32 regBG;

    CHECK_GXBEGIN(740, "GXSetTevColor");
    rgba = *(u32*)&color;

    regRA = (0xE0 + id * 2) << 24;
    SET_REG_FIELD(745, regRA, 8, 0, rgba >> 24);
    SET_REG_FIELD(746, regRA, 8, 12, rgba & 0xFF);

    regBG = (0xE1 + id * 2) << 24;
    SET_REG_FIELD(749, regBG, 8, 0, (rgba >> 8) & 0xFF);
    SET_REG_FIELD(750, regBG, 8, 12, (rgba >> 16) & 0xFF);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);

    __GXData->bpSentNot = 0;
}

/* GXAttr.c: shipped SDK source, reproduced as the retail object fn_801571C0.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define GXClearVtxDesc fn_801571C0

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void GXClearVtxDesc(void) {
    CHECK_GXBEGIN(543, "GXClearVtxDesc");
    __GXData->vcdLo = 0;
    SET_REG_FIELD(0, __GXData->vcdLo, 2, 9, 1);
    __GXData->vcdHi = 0;
    __GXData->hasNrms = 0;
    __GXData->hasBiNrms = 0;
    __GXData->dirtyState |= 8;
}

/* GDTransform.c: shipped SDK source, reproduced as the retail object fn_801884DC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin.h>
#include <dolphin/gd.h>

#define GDSetProjection fn_801884DC
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetProjection(const Mtx44 mtx, GXProjectionType type) {
    u32 c;
    c = type == GX_ORTHOGRAPHIC ? 3 : 2;

    GDWriteXFCmdHdr(XF_REG_PROJECTIONA_ID, 7);
    GDWrite_f32(mtx[0][0]);
    GDWrite_f32(mtx[0][c]);
    GDWrite_f32(mtx[1][1]);
    GDWrite_f32(mtx[1][c]);
    GDWrite_f32(mtx[2][2]);
    GDWrite_f32(mtx[2][3]);
    GDWrite_u32(type);
}

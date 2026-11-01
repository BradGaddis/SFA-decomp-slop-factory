/* GDTransform.c: shipped SDK source, reproduced as the retail object fn_80187260.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin.h>
#include <dolphin/gd.h>

#define GDLoadPosMtxImm fn_80187260
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDLoadPosMtxImm(const Mtx mtx, u32 id) {
    GDWriteXFCmdHdr(4 * id, 12);
    GDWrite_f32(mtx[0][0]);
    GDWrite_f32(mtx[0][1]);
    GDWrite_f32(mtx[0][2]);
    GDWrite_f32(mtx[0][3]);
    GDWrite_f32(mtx[1][0]);
    GDWrite_f32(mtx[1][1]);
    GDWrite_f32(mtx[1][2]);
    GDWrite_f32(mtx[1][3]);
    GDWrite_f32(mtx[2][0]);
    GDWrite_f32(mtx[2][1]);
    GDWrite_f32(mtx[2][2]);
    GDWrite_f32(mtx[2][3]);
}

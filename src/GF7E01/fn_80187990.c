/* GDTransform.c: shipped SDK source, reproduced as the retail object fn_80187990.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin.h>
#include <dolphin/gd.h>

#define GDLoadTexMtxImm fn_80187990
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDLoadTexMtxImm(const Mtx mtx, u32 id, GXTexMtxType type) {
    u16 addr;
    u8 count;

    if (id >= 0x40) {
        ASSERTMSGLINE(178, type == GX_MTX3x4, "GDLoadTexMtxImm: invalid matrix type");
        addr = ((id - 0x40) << 2) + 0x500;
        count = 12;
    } else {
        addr = 4 * id;
        count = type == GX_MTX2x4 ? 8 : 12;
    }

    GDWriteXFCmdHdr(addr,count);
    GDWrite_f32(mtx[0][0]);
    GDWrite_f32(mtx[0][1]);
    GDWrite_f32(mtx[0][2]);
    GDWrite_f32(mtx[0][3]);
    GDWrite_f32(mtx[1][0]);
    GDWrite_f32(mtx[1][1]);
    GDWrite_f32(mtx[1][2]);
    GDWrite_f32(mtx[1][3]);

    if (type == GX_MTX3x4) {
        GDWrite_f32(mtx[2][0]);
        GDWrite_f32(mtx[2][1]);
        GDWrite_f32(mtx[2][2]);
        GDWrite_f32(mtx[2][3]);
    }
}

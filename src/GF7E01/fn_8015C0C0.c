/* GXTransform.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015C0C0-0x8015C0C0 covers these
 * retail split units, in order:
 *   0x8015C0C0  fn_8015C0C0   (GXSetScissorBoxOffset)
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

#define GXSetScissorBoxOffset fn_8015C0C0

void GXSetScissorBoxOffset(s32 x_off, s32 y_off) {
    u32 reg = 0;
    u32 hx;
    u32 hy;

    CHECK_GXBEGIN(1119, "GXSetScissorBoxOffset");

    ASSERTMSGLINE(1122, (u32)(x_off + 342) < 2048, "GXSetScissorBoxOffset: Invalid X offset");
    ASSERTMSGLINE(1124, (u32)(y_off + 342) < 2048, "GXSetScissorBoxOffset: Invalid Y offset");

    hx = (u32)(x_off + 342) >> 1;
    hy = (u32)(y_off + 342) >> 1;

    SET_REG_FIELD(1129, reg, 10, 0, hx);
    SET_REG_FIELD(1130, reg, 10, 10, hy);
    SET_REG_FIELD(1131, reg, 8, 24, 0x59);
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
}

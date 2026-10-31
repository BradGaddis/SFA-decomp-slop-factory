/* GXPixel.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015BB78-0x8015BB78 covers these
 * retail split units, in order:
 *   0x8015BB78  fn_8015BB78   (GXSetFieldMode)
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

#define GXSetFieldMode fn_8015BB78

void GXSetFieldMode(GXBool field_mode, GXBool half_aspect_ratio) {
    u32 reg;

    CHECK_GXBEGIN(637, "GXSetFieldMode");
    SET_REG_FIELD(641, __GXData->lpSize, 1, 22, half_aspect_ratio);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXFlushTextureState();
    reg = field_mode | 0x68000000;
    GX_WRITE_RAS_REG(reg);
    __GXFlushTextureState();
}

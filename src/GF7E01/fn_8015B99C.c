/* GXPixel.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015B99C-0x8015B99C covers these
 * retail split units, in order:
 *   0x8015B99C  fn_8015B99C   (GXSetZMode)
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

#define GXSetZMode fn_8015B99C

void GXSetZMode(GXBool compare_enable, GXCompare func, GXBool update_enable) {
    u32 reg;
    CHECK_GXBEGIN(459, "GXSetZMode");

    reg = __GXData->zmode;

    SET_REG_FIELD(462, reg, 1, 0, compare_enable);
    SET_REG_FIELD(463, reg, 3, 1, func);
    SET_REG_FIELD(464, reg, 1, 4, update_enable);
    GX_WRITE_RAS_REG(reg);

    __GXData->zmode = reg;
    __GXData->bpSentNot = 0;
}

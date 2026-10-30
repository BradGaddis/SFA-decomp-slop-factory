#include "types.h"

/* Retail .text fragment 0x80125798..0x80125804.  The dense 8-case switch
 * lowers to jumptable_802603A4, which dtk carved into a data unit; the private
 * table this object would own is retargeted by tools/jumptable_sym.py. */

s32 fn_80125798(s32 id) {
    switch (id) {
    case 0x2C:
        return 0x1B;
    case 0x2D:
        return 0x11;
    case 0x2E:
        return 0x12;
    case 0x2F:
        return 0x14;
    case 0x30:
        return 0x15;
    case 0x31:
        return 0x1A;
    case 0x32:
        return 0x18;
    case 0x33:
        return 0x1A;
    default:
        return -1;
    }
}

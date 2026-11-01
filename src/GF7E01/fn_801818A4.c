/* GDBase.c: shipped SDK source, reproduced as the retail object fn_801818A4.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __GDCurrentDL lbl_80386AF0
#include <dolphin.h>

#define GDPadCurr32 fn_801818A4
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDPadCurr32(void) {
    u32 n;

    n = (u32)__GDCurrentDL->ptr & 0x1F;
    if (n != 0) {
        for (; n < 32; n = n + 1) {
            __GDWrite(0);
        }
    }
}

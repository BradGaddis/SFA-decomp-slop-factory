#include "types.h"

extern u32 *lbl_80386348;

void fn_80102D04(void) {
}

void fn_80102D08(s32 idx, u32 val) {
    if (lbl_80386348 == 0) {
        return;
    }
    if (idx < 0 || idx >= 4) {
        return;
    }
    lbl_80386348[0x30 + idx] = val;
}

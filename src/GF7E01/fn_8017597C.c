#include "types.h"

extern u32 lbl_80386A00;

void fn_8017597C(u32 arg0) {
    lbl_80386A00 = OSGetTick(arg0);
}

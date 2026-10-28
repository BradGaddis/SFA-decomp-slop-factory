#include "types.h"

extern u32 lbl_8038696C;

u32 fn_80169B0C(u32 arg0) {
    u32 temp_r3;

    temp_r3 = OSGetTick(arg0);
    lbl_8038696C = temp_r3 / ((*(u32 *) 0x800000F8 >> 2) / 300);
    return fn_80169B54(temp_r3);
}

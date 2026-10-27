#include "types.h"

extern u32 lbl_80385FCC;

u32 fn_800A0E08(u32 arg0) {
    u32 temp_r3;

    if ((u32) lbl_80385FCC == 0) {
        return 0U;
    }
    temp_r3 = fn_80090060(lbl_80385FCC, arg0);
    lbl_80385FCC = 0;
    return temp_r3;
}

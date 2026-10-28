#include "types.h"

extern u32 lbl_80386960;
extern u32 lbl_80386964;

u32 fn_80169320(u32);
u32 fn_80169380(u32);

u32 fn_80169290(u32 arg0, u32 arg1) {
    u32 p;

    if (lbl_80386964 >= lbl_80386960) {
        return 0U;
    }
    if (fn_80169320(arg1) != 0) {
        return 0U;
    }
    p = fn_80169380(arg1);
    if (p == 0) {
        return 0U;
    }
    M2C_FIELD(p, u32 *, 0xC) = arg0;
    lbl_80386964 += 1;
    return 1U;
}

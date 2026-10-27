#include "types.h"

extern u32 lbl_8038614C;
extern void fn_80194930(u32);
extern u32 fn_80160030(u32);

u32 fn_800C4C20(u32 arg0) {
    u32 temp_r3;

    fn_80194930(M2C_FIELD(arg0, u32 *, 0x38));
    fn_80160030(M2C_FIELD(arg0, u32 *, 0x64));
    temp_r3 = fn_80160030(M2C_FIELD(arg0, u32 *, 0x78));
    if (lbl_8038614C == arg0) {
        lbl_8038614C = 0U;
    }
    return temp_r3;
}

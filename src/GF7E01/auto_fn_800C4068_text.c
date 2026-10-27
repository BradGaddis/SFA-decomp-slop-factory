#include "types.h"

extern u32 lbl_80386140;

u32 fn_800C4068(u32 arg0) {
    u32 temp_r3;
    u32 temp_r3_2;

    fn_80141770(0U);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x6C);
    if (temp_r3 != 0) {
        fn_80160030(temp_r3);
    }
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x68);
    if (temp_r3_2 != 0) {
        fn_80160030(temp_r3_2);
    }
    fn_80160030(M2C_FIELD(arg0, u32 *, 0x40));
    fn_80160030(M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), u32 *, 0x10));
    fn_80160030(M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), u32 *, 0xC));
    fn_80160030((u32) M2C_FIELD(arg0, void **, 0x3C));
    return fn_80160030(lbl_80386140);
}

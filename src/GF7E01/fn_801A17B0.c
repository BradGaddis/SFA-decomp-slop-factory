#include "types.h"

u32 fn_801A17B0(u32 arg0, u32 arg1) {
    fn_8019DBD0();
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) == 0) {
        M2C_FIELD(arg0, s8 *, 1) = 3;
    } else {
        M2C_FIELD(arg0, s8 *, 1) = 2;
    }
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x47) = 1;
    M2C_FIELD(arg0, u32 *, 0x5C) = arg1;
    fn_8019DBB0();
    return 1U;
}

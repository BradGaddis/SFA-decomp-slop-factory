#include "types.h"

u32 fn_8017D170(u32 arg0, u32 arg1, u32 arg2) {
    M2C_FIELD(arg0, s16 *, 0xC) = (s16) arg1;
    M2C_FIELD(arg0, s16 *, 0xE) = (s16) arg2;
    return arg0;
}

#include "types.h"

u32 fn_80159F04(u32 arg0) {
    return (u32) (u8) (((M2C_FIELD(arg0, u8 *, 0x1F) & 1) - 1) == 0);
}

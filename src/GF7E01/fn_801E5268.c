#include "types.h"

u32 fn_801E04BC(u32, u32);                          /* extern */

u32 fn_801E5268(u32 arg0, u32 arg1) {
    fn_801E08D0(M2C_FIELD(arg0, u32 *, 0x44));
    return fn_801E04BC(arg0, arg1);
}

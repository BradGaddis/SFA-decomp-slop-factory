#include "types.h"

extern void fn_801E675C(u32, u32, u32, u32);

void fn_801AE098(u32 arg0, u32 arg1, u32 arg2) {
    fn_801E675C(arg2, M2C_FIELD(arg0, u8 *, 0x14), M2C_FIELD(arg0, u8 *, 0x15),
                M2C_FIELD(arg0, u8 *, 0x16));
}

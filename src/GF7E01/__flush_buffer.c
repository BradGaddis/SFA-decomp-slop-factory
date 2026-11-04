#include "types.h"

u32 __flush_buffer(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 temp_r3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_r0 != 0) {
        M2C_FIELD(arg0, s32 *, 0x28) = temp_r0;
        temp_r3 = M2C_FIELD(arg0, s32 (**)(s32, s32, s32, s32), 0x40)(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x1C), arg0 + 0x28, M2C_FIELD(arg0, s32 *, 0x48));
        if (arg1 != 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0x28);
        }
        if (temp_r3 != 0) {
            return (u32) temp_r3;
        }
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + M2C_FIELD(arg0, s32 *, 0x28));
        goto block_6;
    }
block_6:
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) - (M2C_FIELD(arg0, s32 *, 0x18) & M2C_FIELD(arg0, s32 *, 0x2C)));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    return 0U;
}

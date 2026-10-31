#include "types.h"

u32 __StringRead(u32 arg0, u32 arg1, u32 arg2) {
    u8 *temp_r4;
    u8 temp_r3;

    switch ((s32) arg2) {                           /* irregular */
    case 0:
        temp_r4 = M2C_FIELD(arg0, u8 **, 0);
        temp_r3 = *temp_r4;
        if ((s8) temp_r3 == 0) {
            M2C_FIELD(arg0, s32 *, 4) = 1;
            return -1U;
        }
        M2C_FIELD(arg0, u8 **, 0) = (u8 *) (temp_r4 + 1);
        return (u32) temp_r3;
    case 1:
        if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
            M2C_FIELD(arg0, u8 **, 0) = (u8 *) (M2C_FIELD(arg0, u8 **, 0) - 1);
        } else {
            M2C_FIELD(arg0, s32 *, 4) = 0;
        }
        return arg1;
    case 2:
        return (u32) M2C_FIELD(arg0, s32 *, 4);
    default:
        return 0U;
    }
}

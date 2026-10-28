#include "types.h"

s32 fn_801D97F4(void *arg0) {
    s32 temp_r8;
    s32 temp_r4;

    temp_r8 = M2C_FIELD(arg0, s32 *, 0xFA4);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0xFA8);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x950) == 0) {
        return 1;
    }
    if (temp_r8 == -5) {
        return 0;
    }
    temp_r8 += (temp_r4 * 0x7D0) / 59940;
    return fn_801DF474(temp_r8, temp_r4, M2C_FIELD(arg0, u32 *, 0xFB4), M2C_FIELD(arg0, u32 *, 0xFB8), 0x8BF338ABU) != 0;
}

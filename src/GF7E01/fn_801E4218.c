#include "types.h"

s32 fn_801E07B8(u32);                               /* extern */

void fn_801E4218(void *arg0) {
    u32 temp_r0;
    u32 temp_r31;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x44);
    temp_r31 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((temp_r0 != 0U) && (fn_801E07B8(temp_r0) == 3)) {
        fn_801D6BC0(temp_r31);
    }
}

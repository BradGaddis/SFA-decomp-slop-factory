#include "types.h"

void fn_8003C9F8(void *arg0) {
    u8 temp_r4;
    void *var_r3;

    var_r3 = arg0;
    if (var_r3 != NULL) {
        temp_r4 = M2C_FIELD(var_r3, u8 *, 0xD);
loop_2:
        var_r3 = M2C_FIELD(var_r3, void **, 0x18);
        if (var_r3 != NULL) {
            if ((s32) temp_r4 >= (s32) M2C_FIELD(var_r3, u8 *, 0xD)) {
                return;
            }
            goto loop_2;
        }
    }
}

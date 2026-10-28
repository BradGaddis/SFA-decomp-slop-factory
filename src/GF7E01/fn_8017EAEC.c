#include "types.h"

void fn_8017EAEC(u32 arg0) {
    u32 *temp_r0;
    u32 var_r5;
    u8 *var_r6;
    u32 val;
    u8 *sp;
    s32 i;

    temp_r0 = *(u32 **) arg0;
    if (temp_r0 == NULL) {
        return;
    }
    *(u32 **) (arg0 + 4) = temp_r0;
    var_r6 = (u8 *) temp_r0;
    var_r5 = 0;
    goto check;
body:
    var_r5 += 1;
    *(u32 *) var_r6 = (u32) (var_r6 + 0x10);
    var_r6 += 0x10;
check:
    if (var_r5 < (u32) (*(u32 *) (arg0 + 8) - 1)) {
        goto body;
    }
    *(u32 *) var_r6 = 0;
    sp = (u8 *) (arg0 + 0x20);
    val = arg0 + 0x10;
    for (i = 0x65; i != 0; i--) {
        *(u32 *) sp = val;
        sp += 4;
    }
    *(u32 *) (arg0 + 0xC) = 0;
}

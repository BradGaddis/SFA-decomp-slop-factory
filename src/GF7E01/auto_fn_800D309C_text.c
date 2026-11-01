#include "types.h"

extern void *lbl_80386178;

void fn_800D309C(void) {
    u16 temp_r31;
    u32 var_r30;
    s32 var_r29;
    u32 temp_r28;
    u8 *__restrict root;

    if ((void *) lbl_80386178 == NULL) {
        return;
    }
    root = (u8 *) lbl_80386178;
    temp_r31 = *(u16 *) (root + 8);
    var_r30 = *(u32 *) (root + 0x18);
    for (var_r29 = 0; var_r29 < (s32) temp_r31; var_r29++) {
        temp_r28 = fn_8003C9F8(var_r30);
        if ((u8) M2C_FIELD(var_r30, u8 *, 4) == 0xB) {
            fn_800D65BC(var_r30);
        }
        var_r30 = temp_r28;
    }
}

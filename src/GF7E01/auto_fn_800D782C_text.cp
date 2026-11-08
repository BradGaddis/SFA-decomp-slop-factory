#define fn_800D782C__FPv fn_800D782C
#include "types.h"

u32 fn_800D38E4(s32);                               /* extern */
extern const f32 lbl_803894B8;

u32 fn_800D782C(void *__restrict arg0) {
    u8 var_r30;
    u8 var_r31;

    var_r30 = 0;
    if (!(M2C_FIELD(arg0, s32 *, 0x1C) & 0x20000)) {
        var_r31 = var_r30;
        if ((lbl_803894B8 != M2C_FIELD(arg0, f32 *, 0x18)) && (fn_800D38E4(M2C_FIELD(arg0, s32 *, 4)) == 0U)) {
            var_r31 = 1;
        }
        if ((var_r31 != 0) || ((s32) M2C_FIELD(arg0, s32 *, 0x28) > 0)) {
            var_r30 = 1;
        }
    }
    return var_r30;
}

#include "types.h"

u32 fn_8001DA20();                                  /* extern */
extern f32 lbl_8038A8F8;

s32 fn_801269FC(void *arg0, void *arg1) {
    f32 v;
    if (fn_8001DA20() == 0U) {
        v = lbl_8038A8F8;
        M2C_FIELD(arg1, f32 *, 0) = v;
        M2C_FIELD(arg1, f32 *, 4) = v;
        M2C_FIELD(arg1, f32 *, 8) = v;
        return -1;
    }
    return 0;
}

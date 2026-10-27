#include "types.h"

s32 fn_80022DC4(s32, s32);                          /* extern */
u32 fn_8004EB70();                                  /* extern */

s32 fn_8001F46C(s32 arg0, s32 arg1) {
    if (fn_8004EB70() != 0U) {
        return 0;
    }
    return fn_80022DC4(arg0, arg1);
}

#include "types.h"

u32 fn_80169320(u32);
u32 fn_80162F4C(u32, u32, u32, u32, f32);

void fn_801621F0(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u32 temp_r3;

    temp_r3 = fn_80169320(arg0);
    if (temp_r3 != 0) {
        fn_80162F4C(temp_r3, 0U, arg1, arg2, farg0);
    }
}

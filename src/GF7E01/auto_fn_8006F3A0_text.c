#include "types.h"

void fn_80011C68(void *, u32);
u32 fn_8006F414(u32, u32, u32, f32);

u32 fn_8006F3A0(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u8 sp8[0x38];

    if (arg2 != 0) {
        fn_80011C68(sp8, arg2);
        return fn_8006F414(arg0, arg1, (u32)sp8, farg0);
    }
    return fn_8006F414(arg0, arg1, 0U, farg0);
}

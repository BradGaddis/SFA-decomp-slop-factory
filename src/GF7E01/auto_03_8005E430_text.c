#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80229100;

extern const f32 lbl_80387CD0;

void fn_8005E430(void * arg0, s16 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s16 *, 8) = arg1;
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_80387CD0;
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80387CD0;
    }
}

s32 fn_8005E44C(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 8)) {
        return ((u32 *)&lbl_80229100)[arg0];
    }
    return 0;
}

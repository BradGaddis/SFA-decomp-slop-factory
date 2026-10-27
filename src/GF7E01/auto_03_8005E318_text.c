#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80229100;
extern const f32 lbl_80387CD0;

void fn_8005E318(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    f32 temp_f0;

    if (arg0 != NULL) {
        if ((arg1 >= 0) && (arg1 < 8)) {
            var_r0 = ((s32 *) &lbl_80229100)[arg1];
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, s32 *, 0) = var_r0;
        M2C_FIELD(arg0, s32 *, 4) = arg2;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, s16 *, 8) = -1;
            temp_f0 = lbl_80387CD0;
            M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x28) = temp_f0;
        }
        if (arg0 != NULL) {
            M2C_FIELD(arg0, s16 *, 0xA) = -1;
        }
        temp_f0 = lbl_80387CD0;
        M2C_FIELD(arg0, f32 *, 0x28) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x10) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x14) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x18) = temp_f0;
    }
}

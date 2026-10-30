#include "types.h"
extern const f32 lbl_21_data_7748;
extern f32 fn_801EFB1C(f32);
f32 fn_21_6200(u16 arg) {
    f32 a = lbl_21_data_7748;
    f32 b = 0.5f;
    return fn_801EFB1C(32768.0f * (a * b / (f32) ((s32) arg + 1) / 1000.875f));
}
__declspec(section ".text") static const u8 pad[16] = {0};

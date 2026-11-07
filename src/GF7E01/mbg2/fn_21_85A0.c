/* mbg2:fn_21_85A0 */
#include "types.h"

extern const f32 lbl_21_data_7748;
extern f32 fn_801EFB1C(f32);

__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

__declspec(section ".data") static f32 filler(f32 n) {
    return n * 500.4375f * 262144.0f * 14.0f * 13.0f * 12.0f * 11.0f * 10.0f
        * 9.0f * 8.0f * 7.0f * 6.0f * 5.0f * 4.0f * 3.0f * 2.0f
        * 0.125f * 0.0625f;
}

f32 fn_21_85A0(u16 arg) {
    f32 t = 0.125f * lbl_21_data_7748 / 262144.0f;
    return fn_801EFB1C(32768.0f * (t * (f32) (s32) arg / 500.4375f));
}

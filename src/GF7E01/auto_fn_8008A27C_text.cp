#include "types.h"

extern "C" u32 fn_80016D70(s32, u8 *, f32);
extern "C" f32 fn_80070B80();
extern "C" f32 fn_80070C78(u8 *, f32, f32);
extern "C" u32 fn_8008ABB4();
extern "C" u32 fn_8008ABF4(u8 *, f32, f32, f32, f32);
extern "C" u32 fn_80162610(u32);

extern "C" const f32 lbl_80388478;
extern "C" const f32 lbl_8038847C;
extern "C" const f32 lbl_80388480;
extern "C" const f32 lbl_80388484;
extern "C" const f32 lbl_80388488;
extern "C" const f64 lbl_80388490;

extern "C" void fn_8008A27C(u8 *p) {
    f32 v;
    f32 t;
    s8 n;

    if (!(*(s16 *) (p + 0xF6) & 2)) {
        return;
    }
    t = fn_80070C78(p + 0x13C, *(f32 *) (p + 0x148), *(f32 *) (p + 0x14C));
    if (!(t >= lbl_80388478)) {
        return;
    }
    v = fn_80070B80();
    if (*(s8 *) (p + 0xEC) != 0) {
        n = *(s8 *) (p + 0xEB);
        if (n > 0) {
            v = v * ((f32) n / lbl_80388480);
        }
    }
    if (v > lbl_80388484) {
        fn_80162610(1);
        if (*(s8 *) (p + 0xEA) > 0) {
            fn_8008ABF4(p + 0x11C, lbl_8038847C, lbl_8038847C, lbl_8038847C,
                        lbl_80388488);
        }
        fn_80016D70(*(s16 *) (p + 0xEE), p + 0xF8, v);
        if (*(s8 *) (p + 0xEA) > 0) {
            fn_8008ABB4();
        }
    }
}

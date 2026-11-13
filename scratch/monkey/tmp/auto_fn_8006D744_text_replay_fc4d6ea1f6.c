#include "types.h"

extern f32 lbl_80385B00;
extern s8 lbl_80385E14;
extern s8 lbl_80385E15;
extern s8 lbl_80385E16;
extern f32 lbl_80385E18;
extern f32 lbl_80385E1C;
__declspec(section ".sdata") extern f32 lbl_80385E20[];
extern f32 lbl_80385E28;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DF0;
extern const f32 lbl_80387E64;
extern const f32 lbl_80387EE4;
extern const f32 lbl_80387F40;
extern const f32 lbl_80387F44;
extern const f32 lbl_80387F48;

extern f64 __fabs(f64);
u32 fn_80076748();
void fn_8007672C();
s32 fn_8015F1BC();
f32 fn_8015F068();
f32 fn_8015EFD0();
f32 fn_80089B70();
u32 fn_80076794();

u32 fn_8006D744(f32 arg0, f32 arg1, f32 arg2)
{
    f32 sp[3];
    f32 temp_f31;
    f32 a;
    f32 b;
    s32 r4v;
    s32 v;
    s32 r5v;

    a = lbl_80385B00 * (lbl_80387F40 * ((f32)lbl_80385E14 - lbl_80385E18)) + lbl_80385E18;
    b = lbl_80385B00 * (lbl_80387F40 * ((f32)lbl_80385E15 - lbl_80385E1C)) + lbl_80385E1C;
    lbl_80385E18 = a;
    temp_f31 = (f32)__fabs(b * a);
    lbl_80385E1C = b;
    if (lbl_80385E1C >= lbl_80387DEC) {
        r5v = 1;
    } else if (lbl_80385E1C < lbl_80387DEC) {
        r5v = -1;
    } else {
        r5v = 0;
    }
    if (lbl_80385E18 >= lbl_80387DEC) {
        r4v = 1;
    } else if (lbl_80385E18 < lbl_80387DEC) {
        r4v = -1;
    } else {
        r4v = 0;
    }
    fn_80076748(0, r4v, r5v, 0, temp_f31);
    if (lbl_80385E16 != 0) {
        if (lbl_80385E20[0] > lbl_80387F44) {
            lbl_80385E20[0] = -((lbl_80387EE4 * lbl_80385B00) - lbl_80385E20[0]);
        }
        if (lbl_80385E20[1] > lbl_80385E20[0]) {
            lbl_80385E20[1] = -((lbl_80387DF0 * lbl_80385B00) - lbl_80385E20[1]);
        }
        if (lbl_80385E28 < lbl_80387F48) {
            lbl_80385E28 = lbl_80385E28 + lbl_80387EE4 * lbl_80385B00;
        }
    } else {
        lbl_80385E20[0] = lbl_80387DEC;
        lbl_80385E20[1] = lbl_80387DEC;
        lbl_80385E28 = lbl_80387DEC;
    }
    {
        struct { f32 a; f32 b; } *p = (void *)lbl_80385E20;
        fn_8007672C(p, p->a, p->b, lbl_80387DE8 + lbl_80385E28);
    }

    v = fn_8015F1BC(lbl_80385E18, lbl_80387DEC);
    sp[0] = fn_8015F068();
    sp[1] = lbl_80387DEC;
    sp[2] = fn_8015EFD0(v);
    return fn_80076794(fn_80089B70(sp, lbl_80387E64 * temp_f31, lbl_80387DEC));
}

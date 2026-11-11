#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} Mat;

__declspec(section ".data") extern Mat lbl_802FA130;
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern u8 *lbl_803869E0;
extern f32 lbl_8038AE00;
extern const f32 lbl_8038AE04;
extern f32 lbl_8038AE08;

extern void fn_8017508C();
extern void fn_801772FC(s32);
extern s32 fn_80141898();
extern s32 fn_8017745C(f32, f32, f32, f32);
extern void fn_80174E28(s32);

void fn_8017719C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    Mat *m;
    f32 t;

    m = &lbl_802FA130;
    t = lbl_8038AE00 * farg2;
    m->f04 = lbl_8038AE04;
    m->f08 = lbl_8038AE04;
    m->f0C = lbl_8038AE04;
    m->f00 = t;
    m->f10 = lbl_8038AE04;
    m->f14 = lbl_8038AE00 * -farg3;
    m->f18 = lbl_8038AE04;
    m->f1C = lbl_8038AE04;
    m->f20 = lbl_8038AE04;
    m->f24 = lbl_8038AE04;
    m->f28 = farg5 - farg4;
    m->f2C = lbl_8038AE04;
    m->f30 = t + farg0;
    m->f34 = (lbl_8038AE00 * farg3) + farg1;
    m->f38 = farg4;
    m->f3C = lbl_8038AE08;
    fn_8017508C();
    lbl_8038691C = farg0;
    lbl_80386918 = farg1;
    lbl_80386914 = farg2;
    lbl_80386910 = farg3;
    lbl_8038690C = farg4;
    lbl_80386908 = farg5;
    if (lbl_803869E0[0x18] != 0) {
        fn_801772FC(fn_80141898() == 0);
    } else {
        fn_801772FC(1);
    }
    fn_80174E28(fn_8017745C(farg0, farg1, farg2, farg3));
}

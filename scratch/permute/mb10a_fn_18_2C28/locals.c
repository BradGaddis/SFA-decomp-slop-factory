#include "types.h"
extern const f32 lbl_18_rodata_108[];
extern const f32 lbl_18_rodata_AC[];
extern const f32 lbl_18_rodata_10C[];
extern const f32 lbl_18_rodata_74[];
extern const f32 lbl_18_rodata_110[];
extern u8 lbl_80385E14;
extern u8 lbl_80385E15;
extern f32 fn_8003C370(void *, f32, f32, f32, f32, f32);
void fn_18_2C28(u8 *self) {
    u8 *p;
    f32 a;
    f32 b;
    f32 d;
    f32 c108;
    f32 cac;
    f32 c10c;
    f32 v;
    f32 f1;
    p = *(u8 **) (self + 0x10);
    a = *(f32 *) (self + 0x100);
    b = *(f32 *) (p + 0x100);
    d = b - a;
    c108 = lbl_18_rodata_108[0];
    cac = lbl_18_rodata_AC[0];
    c10c = lbl_18_rodata_10C[0];
    *(f32 *) (self + 0x104) = fn_8003C370(p, c108, cac, c108, c10c, d);
    *(f32 *) (self + 0x100) += *(f32 *) (self + 0x104);
    v = *(f32 *) (self + 0x104);
    f1 = (v < lbl_18_rodata_74[0]) ? -v : v;
    if (f1 < lbl_18_rodata_110[0]) {
        lbl_80385E14 = 0;
        lbl_80385E15 = 0;
    } else {
        lbl_80385E14 = (v > lbl_18_rodata_74[0]) ? 1 : -1;
        lbl_80385E15 = 1;
    }}

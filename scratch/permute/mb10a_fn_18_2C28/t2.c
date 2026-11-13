#include "types.h"
extern f32 fn_8003C370(void *, f32, f32, f32, f32, f32);
extern const f32 lbl_18_rodata_108;
extern const f32 lbl_18_rodata_AC;
extern const f32 lbl_18_rodata_10C;
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_110;
extern u8 lbl_80385E14;
extern u8 lbl_80385E15;
void fn_18_2C28(u8 *self) {
    u8 *p;
    f32 d;
    f32 v;
    f32 a;
    p = *(u8 **) (self + 0x10);
    d = *(f32 *) (p + 0x100) - *(f32 *) (self + 0x100);
    *(f32 *) (self + 0x104) = fn_8003C370(p, lbl_18_rodata_108, lbl_18_rodata_AC, lbl_18_rodata_108, lbl_18_rodata_10C, d);
    *(f32 *) (self + 0x100) = *(f32 *) (self + 0x100) + *(f32 *) (self + 0x104);
    v = *(f32 *) (self + 0x104);
    if (v < lbl_18_rodata_74) a = -v; else a = v;
    if (a < lbl_18_rodata_110) {
        lbl_80385E14 = 0;
        lbl_80385E15 = 0;
    } else {
        if (v > lbl_18_rodata_74) lbl_80385E14 = 1; else lbl_80385E14 = -1;
        lbl_80385E15 = 1;
    }}

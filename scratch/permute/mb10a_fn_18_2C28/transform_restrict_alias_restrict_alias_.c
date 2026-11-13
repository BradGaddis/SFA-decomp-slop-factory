#include "types.h"
extern const f32 lbl_18_rodata_108[];
extern const f32 lbl_18_rodata_AC[];
extern const f32 lbl_18_rodata_10C[];
extern const f32 lbl_18_rodata_74[];
extern const f32 lbl_18_rodata_110[];
extern u8 lbl_80385E14;
extern u8 lbl_80385E15;
extern f32 fn_8003C370(void *, f32, f32, f32, f32, f32);
void fn_18_2C28(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *p = *(u8 **) (self_ + 0x10);
    f32 a = *(f32 *) (self_ + 0x100);
    f32 b = *(f32 *) (p + 0x100);
    f32 v;
    f32 f1;
    *(f32 *) (self_ + 0x104) = fn_8003C370(p, lbl_18_rodata_108[0], lbl_18_rodata_AC[0], lbl_18_rodata_108[0], lbl_18_rodata_10C[0], b - a);
    *(f32 *) (self_ + 0x100) += *(f32 *) (self_ + 0x104);
    v = *(f32 *) (self_ + 0x104);
    f1 = (v < lbl_18_rodata_74[0]) ? -v : v;
    if (f1 < lbl_18_rodata_110[0]) {
        lbl_80385E14 = 0;
        lbl_80385E15 = 0;
    } else {
        lbl_80385E14 = (v > lbl_18_rodata_74[0]) ? 1 : -1;
        lbl_80385E15 = 1;
    }
}

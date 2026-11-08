#include "types.h"

extern "C" {
extern u8 lbl_80226D00[];
extern const f32 lbl_80387620;
extern void fn_80040C8C(void *, void *, f32, s32);
extern void fn_800406C8(void *, void *, f32, s32);
extern void fn_800404F8(void *, void *);
extern void fn_80042BB4(void);
}

extern "C" void fn_80042B3C(u8 *self) {
    fn_80040C8C(self + 0x110, lbl_80226D00 + 0x2c, lbl_80387620, 0);
    fn_800406C8(self + 0x17C, lbl_80226D00 + 0x4c, lbl_80387620, 0);
    fn_800404F8(self, lbl_80226D00);
    *(u32 *)(self + 0x20) = (u32)fn_80042BB4;
}

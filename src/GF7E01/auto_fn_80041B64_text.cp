#include "types.h"

extern "C" {
extern u8 lbl_80226978[];
extern u8 lbl_80226998[];
extern const f32 lbl_803875C0;
extern void fn_80040C8C(void *, void *, f32, s32);
extern void fn_800406C8(void *, void *, f32, s32);
extern void fn_80041BC8(void);
}

extern "C" void fn_80041B64(u8 *self) {
    fn_80040C8C(self + 0x110, lbl_80226978, lbl_803875C0, 0);
    fn_800406C8(self + 0x17C, lbl_80226998, lbl_803875C0, 0);
    *(u32 *)(self + 0x20) = (u32)fn_80041BC8;
}

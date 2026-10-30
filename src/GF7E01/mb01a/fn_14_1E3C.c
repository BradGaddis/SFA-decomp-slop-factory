#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern void fn_80160030(void *);
extern const f32 lbl_14_rodata_130;

void fn_14_1E3C(u8 *self) {
    fn_800D31D8(self + 0x144, 1, lbl_14_rodata_130);
    fn_800D31D8(self + 0x14C, 1, lbl_14_rodata_130);
    fn_800D31D8(self + 0x154, 1, lbl_14_rodata_130);
    fn_800D31D8(self + 0x15C, 1, lbl_14_rodata_130);
    fn_800D31D8(self + 0x164, 1, lbl_14_rodata_130);
    fn_80160030(*(void **)(self + 0x140));
    fn_80160030(*(void **)(self + 0x13C));
}

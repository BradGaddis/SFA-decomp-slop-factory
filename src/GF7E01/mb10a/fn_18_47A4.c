#include "types.h"

extern void fn_8003D75C(void);
extern const f32 lbl_18_rodata_90;

void fn_18_47A4(u8 *self) {
    s32 t;

    t = (s32)(lbl_18_rodata_90 * *(f32 *)(self + 0x100));
    *(s32 *)(self + 0x94) = t - *(s32 *)(*(u8 **)(self + 0x10) + 0x94);
    fn_8003D75C();
}

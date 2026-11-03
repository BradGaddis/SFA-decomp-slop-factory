#include "types.h"
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A868;
extern void fn_800D335C(u8 *, u32, u32, u32, u8 *, u32, u32, u32, f32);
extern void fn_80160E14(u32, u32, u8 *);
void fn_80123D10(u32 a0) {
    u8 buf[0x20] __attribute__((aligned(16)));
    f32 v;
    fn_80160E14(*(u32 *)(a0 + 0xA8), 0xFFFFFFFF, buf + 0x10);
    if (lbl_8038A80C != *(f32 *)(buf + 0x1C)) {
        v = lbl_8038A868 * *(f32 *)(buf + 0x1C);
    } else {
        v = lbl_8038A7F4;
    }
    fn_800D335C(buf, 0, 0, 0x22D, (u8 *)(a0 + 0x80), 0, 0, 1, v);
}

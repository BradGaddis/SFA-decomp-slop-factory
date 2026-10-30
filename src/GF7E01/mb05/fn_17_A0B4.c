#include "types.h"

extern const f32 lbl_17_rodata_200;
extern f32 fn_8003C890(f32);
extern void fn_17_A374(void *, s32, s32);

void fn_17_A0B4(u8 *a) {
    u8 *p = *(u8 **)(a + 0x10);
    s32 t = *(s32 *)(a + 0x10C);
    s32 rem = (t - (s32)fn_8003C890(lbl_17_rodata_200 * *(f32 *)(p + 0x114)) + 0xB) % 6;

    if (*(u8 *)(*(s32 *)(a + 0x100) + 0x17E + rem) == 1) {
        fn_17_A374(a, rem, *(s32 *)(a + 0x10C) & 1);
    }
}

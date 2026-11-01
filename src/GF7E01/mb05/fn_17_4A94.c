#include "types.h"

extern const f32 lbl_17_rodata_19C;
extern void fn_800D31D8(void *, u32, f32);

void fn_17_4A94(void *arg0) {
    s32 i;
    u8 *p = arg0;

    fn_800D31D8(p + 0x118, 1, lbl_17_rodata_19C);
    fn_800D31D8(p + 0x120, 1, lbl_17_rodata_19C);
    for (i = 0; i < 10; i++) {
        fn_800D31D8(p + 0x128 + i * 8, 1, lbl_17_rodata_19C);
    }
}

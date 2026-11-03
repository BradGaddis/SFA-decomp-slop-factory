#include "types.h"

extern u8 lbl_9_bss_260[];
extern u8 lbl_802A2D0C[];
extern const f32 lbl_9_rodata_16C;
extern const f32 lbl_9_rodata_D0;

extern void fn_800A90E0(u32);
extern void fn_800A8E6C(s32, s32);
extern void fn_800A8DF0(f32, f32);
extern void fn_800A8E04(f32, f32, f32, f32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 *fn_800A8E98(u32, u8 *, s32);
extern void fn_800A8774(u32 *, s32);

void fn_9_17EC(u8 *p) {
    u32 *q;

    if (*(s32 *) (p + 0xDC) == 0 || *(s32 *) (p + 0x138) == 0) {
        return;
    }
    fn_800A90E0(*(u32 *) (*(u8 **) lbl_9_bss_260 + 0xC8));
    switch (lbl_802A2D0C[6]) {
    case 1:
        fn_800A8E6C(0x18, 0x138);
        fn_800A8DF0(lbl_9_rodata_16C, lbl_9_rodata_16C);
        fn_800A8E04(lbl_9_rodata_D0, lbl_9_rodata_D0, lbl_9_rodata_D0,
                    lbl_9_rodata_D0);
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x24);
        break;
    case 2:
        fn_800A8E6C(0x18, 0x138);
        fn_800A8DF0(lbl_9_rodata_16C, lbl_9_rodata_16C);
        fn_800A8E04(lbl_9_rodata_D0, lbl_9_rodata_D0, lbl_9_rodata_D0,
                    lbl_9_rodata_D0);
        fn_800A8D94(-1, 0);
        fn_800A8DA8(0x18);
        break;
    }
    q = fn_800A8E98(*(u32 *) (p + 0xCC),
                    *(u8 **) (p + 0x1C0) + *(s32 *) (p + 0x118) * 0x4C + 0x38,
                    *(s32 *) (p + 0xDC) - 1);
    fn_800A8774(q, 1);
    while ((s16) *q != -1) {
        q++;
    }
    switch (*(s32 *) (p + 0xDC)) {
    case 1:
        fn_800A8E6C(0x90, 0x158);
        fn_800A8DF0(lbl_9_rodata_D0, lbl_9_rodata_D0);
        break;
    case 2:
        fn_800A8E6C(0x90, 0x150);
        fn_800A8DF0(lbl_9_rodata_D0, lbl_9_rodata_D0);
        break;
    }
    fn_800A8774(q + 1, 3);
}

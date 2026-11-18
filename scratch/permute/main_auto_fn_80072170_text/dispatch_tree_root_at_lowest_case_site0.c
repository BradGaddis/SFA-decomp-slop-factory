#include "types.h"

extern void *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern u32 lbl_803853B8[2];
extern __declspec(section ".sdata") char lbl_80388070[];
extern char lbl_8020B090[];

extern f32 fn_8015F49C(u32 a, u32 b);
extern void fn_8015F4EC(char *fmt, ...);

void fn_80072170(u32 arg0) {
    u8 *p;
    s32 __attribute__((aligned(16))) flags;

    p = (u8 *)arg0;
    fn_8015F4EC(lbl_80388070, fn_8015F49C(0x28, 5), *(s16 *)(p + 0x3A), *(u32 *)(p + 0x3C));
    if (lbl_80385DD0 != NULL) {
        switch (*(s16 *)(p + 0x38)) {
        case 1:
            flags = *(s16 *)((u8 *)((u32 *)lbl_80385DD0)[0] + *(s16 *)(p + 0x3A) * 8 + 6);
            break;
        case 2:
            flags = *(s16 *)((u8 *)((u32 *)lbl_80385DD0)[1] + *(s16 *)(p + 0x3A) * 0x18 + 6);
            break;
        case 3:
            flags = *(s16 *)((u8 *)((u32 *)lbl_80385DD0)[2] + *(s16 *)(p + 0x3A) * 0x30 + 8);
            break;
        case 0:
        default:
            flags = 0;
            break;
        }
    }
    fn_8015F4EC(lbl_8020B090 + 0x10C, fn_8015F49C(0x28, 7), lbl_803853B8[(flags & 0x1) != 0]);
    fn_8015F4EC(lbl_8020B090 + 0x118, fn_8015F49C(0x28, 8), lbl_803853B8[(flags & 0x2) != 0]);
    fn_8015F4EC(lbl_8020B090 + 0x124, fn_8015F49C(0x28, 9), lbl_803853B8[(flags & 0x8) != 0]);
    switch (*(s16 *)(p + 0x38)) {
    case 2:
        fn_8015F4EC(lbl_8020B090 + 0x130, fn_8015F49C(0x28, 0xB), lbl_803853B8[(flags & 0x20) == 0]);
        break;
    case 3:
        fn_8015F4EC(lbl_8020B090 + 0x13C, fn_8015F49C(0x28, 0xB), lbl_803853B8[(flags & 0x20) == 0]);
        break;
    }
    fn_8015F4EC(lbl_8020B090 + 0x148, fn_8015F49C(0x28, 0xC), lbl_803853B8[(flags & 0x40) != 0]);
    if (flags & 0x80) {
        fn_8015F4EC(lbl_8020B090 + 0x154, fn_8015F49C(0x28, 0xD));
    }
    if (lbl_80385E2C & flags) {
        fn_8015F4EC(lbl_8020B090 + 0x164, fn_8015F49C(0x28, 0x14), lbl_80385E2C, flags);
    }
}

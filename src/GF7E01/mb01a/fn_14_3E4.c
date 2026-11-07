#include "types.h"

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern u8 lbl_802A2B60[];
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B4;
extern const f32 lbl_14_rodata_B8;
extern const f32 lbl_14_rodata_BC;

extern void fn_8001D1FC(void *);
extern void fn_14_724(void *);
extern void fn_800FCC9C(f32);
extern void fn_8003C4D4(void *, void *);
extern u32 fn_8003BF68(u32, s32, u32, f32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

void fn_14_3E4(u8 *self) {
    u8 *p;
    f32 *kb;
    Vec v;

    if (*(u8 *)(self + 0x110) != 3) {
        *(f32 *)(self + 0x11C) = *(f32 *)(self + 0x11C) + lbl_80385B08;
    } else {
        *(f32 *)(self + 0x120) = *(f32 *)(self + 0x120) + lbl_80385B08;
        if (*(f32 *)(self + 0x120) > lbl_14_rodata_A8) {
            if (lbl_802A2B60[0x142] == 5 && (lbl_802A2B60[0x177] & 1) == 0) {
                fn_8001D1FC(lbl_802A2B60);
            }
        }
    }
    fn_14_724(self);
    if (*(u8 *)(self + 0x111) != 0 && *(u8 *)(self + 0x112) != 0) {
        *(s32 *)(self + 0x114) = *(s32 *)(self + 0x114) + 1;
    }
    *(u8 *)(self + 0x112) = 0;
    if (*(u8 *)(self + 0x124) != 0) {
        fn_800FCC9C((f32)(*(s32 *)(self + 0x128) + *(s32 *)(self + 0x12C)) /
                    (f32)(*(s32 *)(self + 0x130) + *(s32 *)(self + 0x134)));
    }
    p = *(u8 **)(self + 0xC4);
    kb = &lbl_80385B00;
    if (*(u32 *)p == *(u32 *)(self + 0xC8)) {
        *(f32 *)(self + 0xCC) = *(f32 *)(p + 0x2B4);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(self + 0xD0) = *(f32 *)(p + 0x2B8);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(self + 0xD4) = *(f32 *)(p + 0x2BC);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(self + 0xD8) = *(f32 *)(p + 0x80);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(self + 0xDC) = *(f32 *)(p + 0x84);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(self + 0xE0) = *(f32 *)(p + 0x88);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(p + 0x2B4) = *kb * (*(f32 *)(self + 0xE8) * *(f32 *)(self + 0xF0)) +
                              *(f32 *)(p + 0x2B4);
        p = *(u8 **)(self + 0xC4);
        *(f32 *)(p + 0x2B8) = *kb * (*(f32 *)(self + 0xEC) * *(f32 *)(self + 0xF0)) +
                              *(f32 *)(p + 0x2B8);
    }
    if (*(f32 *)(self + 0xF0) > lbl_14_rodata_A8) {
        *(f32 *)(self + 0xF0) = *(f32 *)(self + 0xF0) - lbl_14_rodata_B4 * lbl_80385B00;
        if (*(f32 *)(self + 0xF0) < lbl_14_rodata_A8) {
            *(f32 *)(self + 0xF0) = lbl_14_rodata_A8;
        }
    }
    if (*(f32 *)(self + 0x100) > lbl_14_rodata_A8) {
        *(f32 *)(self + 0x104) = *(f32 *)(self + 0x104) + lbl_80385B08;
        if (*(f32 *)(self + 0x104) > lbl_14_rodata_B8) {
            *(f32 *)(self + 0x104) = lbl_14_rodata_B8;
        }
        if (*(f32 *)(self + 0x100) > lbl_14_rodata_BC) {
            v.x = *(f32 *)(self + 0x80) - *(f32 *)(self + 0xD8);
            v.y = *(f32 *)(self + 0x84) - *(f32 *)(self + 0xDC);
            v.z = *(f32 *)(self + 0x88) - *(f32 *)(self + 0xE0);
            fn_8003C4D4(self + 0x108, &v);
        }
        *(s32 *)(self + 0x90) = fn_8003BF68(0, *(s16 *)(self + 0x108), 1, *(f32 *)(self + 0x104));
        *(s32 *)(self + 0x94) = fn_8003BF68(0, *(s16 *)(self + 0x10A), 1, *(f32 *)(self + 0x104));
        *(f32 *)(self + 0x100) = *(f32 *)(self + 0x100) - lbl_80385B00;
    } else {
        if (*(f32 *)(self + 0x104) > lbl_14_rodata_A8) {
            *(f32 *)(self + 0x104) = *(f32 *)(self + 0x104) - lbl_80385B08;
            if (*(f32 *)(self + 0x104) < lbl_14_rodata_A8) {
                *(f32 *)(self + 0x104) = lbl_14_rodata_A8;
            }
            *(s32 *)(self + 0x90) = fn_8003BF68(0, *(s16 *)(self + 0x108), 1, *(f32 *)(self + 0x104));
            *(s32 *)(self + 0x94) = fn_8003BF68(0, *(s16 *)(self + 0x10A), 1, *(f32 *)(self + 0x104));
        }
    }
}

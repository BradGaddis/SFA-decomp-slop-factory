#include "types.h"

extern u8 lbl_15_bss_0[];
extern const f32 lbl_15_rodata_120;
extern const f32 lbl_15_rodata_130;
extern const f32 lbl_15_rodata_C0;
extern const f32 lbl_15_rodata_EC;
extern f32 lbl_80385B08;
extern s32 lbl_80385B04;
extern u8 lbl_802B2900[];
extern void fn_8003B898();
extern void fn_8003CFD0();
extern void fn_80025494();
extern void fn_800911D4();
extern void *memset();

void fn_15_232C(u8 *arg0)
{
    f32 t;
    u8 *p;

    switch (*(s32 *)(arg0 + 0x34)) {
    case 0:
        *(f32 *)(arg0 + 0x12C) -= lbl_80385B08;
        if (*(f32 *)(arg0 + 0x12C) <= lbl_15_rodata_C0) {
            *(f32 *)(arg0 + 0x128) = lbl_15_rodata_C0;
            *(s32 *)(arg0 + 0x34) += 1;
        }
        break;
    case 1:
        *(f32 *)(arg0 + 0x128) += lbl_80385B08 / *(f32 *)(arg0 + 0x130);
        if (*(f32 *)(arg0 + 0x128) > lbl_15_rodata_EC) {
            *(f32 *)(arg0 + 0x128) = lbl_15_rodata_EC;
        }
        fn_8003B898(arg0 + 0x80, arg0 + 0x100, arg0 + 0x10C, 6, *(f32 *)(arg0 + 0x128));
        if (*(f32 *)(arg0 + 0x128) >= lbl_15_rodata_EC) {
            *(f32 *)(arg0 + 0x128) = lbl_15_rodata_C0;
            *(s32 *)(arg0 + 0x34) += 1;
        }
        break;
    case 2:
        *(f32 *)(arg0 + 0x128) += lbl_80385B08 * lbl_15_rodata_130;
        if (*(f32 *)(arg0 + 0x128) > lbl_15_rodata_EC) {
            fn_8003CFD0(lbl_802B2900, arg0);
            return;
        }
        fn_8003B898(arg0 + 0x80, arg0 + 0x10C, arg0 + 0x118, 0, *(f32 *)(arg0 + 0x128));
        t = *(f32 *)(arg0 + 0x124);
        memset(lbl_15_bss_0, 0, 0x2C);
        p = lbl_15_bss_0;
        *(u32 *)(p + 0) = (u32)arg0;
        *(s32 *)(p + 0x24) = 0x2F0;
        *(s8 *)(p + 0x20) = 1;
        *(f32 *)(p + 4) = *(f32 *)(arg0 + 0x80);
        *(f32 *)(p + 8) = *(f32 *)(arg0 + 0x84);
        *(f32 *)(p + 0xC) = *(f32 *)(arg0 + 0x88);
        *(f32 *)(p + 0x10) = t;
        *(s16 *)(p + 0x28) = 0x3F;
        *(s8 *)(p + 0x2A) = 5;
        fn_80025494(p);
        if (*(s8 *)(arg0 + 0x138) == 0 &&
            *(f32 *)(arg0 + 0x88) < lbl_15_rodata_120) {
            *(s8 *)(arg0 + 0x138) = 1;
            fn_800911D4(0x59, arg0 + 0x80, 0, arg0, lbl_15_rodata_EC, lbl_15_rodata_EC);
        }
        break;
    }
    *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) +
                            ((*(s32 *)(arg0 + 0x134) * lbl_80385B04) >> 8);
}

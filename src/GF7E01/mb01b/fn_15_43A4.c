#include "types.h"

extern void memset(void *, s32, u32);
extern void fn_8015E874(void *, void *, void *);
extern void fn_800D335C(void *, void *, u32, u32, u32, u32, u32, u32, f32);
extern void fn_800D21CC(void *, s32);
extern void fn_800D20C8(void *, s32);
extern void fn_800D2A50(void *, void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_80025494(void *, f32);
extern void fn_8003CFD0(void *, void *);

extern const f32 lbl_15_rodata_12C;
extern const f32 lbl_15_rodata_130;
extern const f32 lbl_15_rodata_1C8;
extern const f32 lbl_15_rodata_1D8;
extern const f32 lbl_15_rodata_C0;
extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_F4;
extern const f32 lbl_80385B08;
extern u8 lbl_15_bss_0[];
extern u8 lbl_802B2900[];

typedef struct {
    u32 a;
    u32 b;
} Pair;

void fn_15_43A4(u8 *arg0) {
    Pair sp28;
    Pair sp20;
    Pair sp18;
    Pair sp10;
    Pair sp8;
    u8 *p;
    u8 flag;
    u32 v4;
    u32 v8;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 f;

    switch (*(s32 *)(arg0 + 0x34)) {
    case 0:
        fn_8015E874(arg0 + 0x80, arg0 + 0x80, arg0 + 0x100);
        t0 = *(f32 *)(arg0 + 0x88);
        if (!(t0 < lbl_15_rodata_C0)) {
            break;
        }
        *(f32 *)(arg0 + 0x88) = lbl_15_rodata_C0;
        *(f32 *)(arg0 + 0x10C) = lbl_15_rodata_130;
        p = *(u8 **)(arg0 + 0x110);
        flag = 0;
        if (*(u32 **)(p + 0xC) != NULL) {
            if (**(u32 **)(p + 0xC) == *(u32 *)(p + 0x10)) {
                flag = 1;
            }
        }
        if (flag) {
            t2 = *(f32 *)(arg0 + 0x88);
            t1 = *(f32 *)(arg0 + 0x84);
            t0 = *(f32 *)(arg0 + 0x80);
            *(f32 *)(p + 0x80) = t0;
            *(f32 *)(p + 0x84) = t1;
            *(f32 *)(p + 0x88) = t2;
        }
        flag = 0;
        if (*(u32 **)(p + 4) != NULL) {
            if (**(u32 **)(p + 4) == *(u32 *)(p + 8)) {
                flag = 1;
            }
        }
        if (flag == 0) {
            fn_800D335C(&sp8, p + 4, 0U, 0x254U, 0U, 0U, 0U, 1U, lbl_15_rodata_EC);
            sp10 = *(Pair *)(p + 4);
            fn_800D21CC(&sp10, 0);
            sp18 = *(Pair *)(p + 4);
            fn_800D20C8(&sp18, 1);
        }
        sp20 = *(Pair *)(p + 4);
        fn_800D2A50(&sp20, arg0 + 0x80);
        sp28 = *(Pair *)(p + 4);
        fn_800D32DC(&sp28, 0, lbl_15_rodata_12C, lbl_15_rodata_1C8);
        *(s32 *)(arg0 + 0x34) = *(s32 *)(arg0 + 0x34) + 1;
        break;
    case 1:
        *(f32 *)(arg0 + 0x10C) = *(f32 *)(arg0 + 0x10C) - lbl_80385B08;
        if (*(f32 *)(arg0 + 0x10C) <= lbl_15_rodata_C0) {
            *(f32 *)(arg0 + 0x10C) = lbl_15_rodata_1D8;
            *(s32 *)(arg0 + 0x34) = *(s32 *)(arg0 + 0x34) + 1;
        }
        memset(lbl_15_bss_0, 0, 0x2C);
        *(u8 **)lbl_15_bss_0 = arg0;
        *(s32 *)(lbl_15_bss_0 + 0x24) = 0x2F0;
        *(s8 *)(lbl_15_bss_0 + 0x20) = 1;
        *(f32 *)(lbl_15_bss_0 + 4) = *(f32 *)(arg0 + 0x80);
        *(f32 *)(lbl_15_bss_0 + 8) = *(f32 *)(arg0 + 0x84);
        f = *(f32 *)(arg0 + 0x88);
        *(f32 *)(lbl_15_bss_0 + 0xC) = f;
        *(f32 *)(lbl_15_bss_0 + 0x10) = lbl_15_rodata_F4;
        *(s16 *)(lbl_15_bss_0 + 0x28) = 0x3F;
        *(s8 *)(lbl_15_bss_0 + 0x2A) = 5;
        fn_80025494(lbl_15_bss_0, f);
        break;
    case 2:
        *(f32 *)(arg0 + 0x10C) = *(f32 *)(arg0 + 0x10C) - lbl_80385B08;
        f = *(f32 *)(arg0 + 0x10C);
        if (f <= lbl_15_rodata_C0) {
            fn_8003CFD0(lbl_802B2900, arg0);
            break;
        }
        if (f >= lbl_15_rodata_12C) {
            memset(lbl_15_bss_0, 0, 0x2C);
            *(u8 **)lbl_15_bss_0 = arg0;
            *(s32 *)(lbl_15_bss_0 + 0x24) = 0x2F0;
            *(s8 *)(lbl_15_bss_0 + 0x20) = 1;
            *(f32 *)(lbl_15_bss_0 + 4) = *(f32 *)(arg0 + 0x80);
            *(f32 *)(lbl_15_bss_0 + 8) = *(f32 *)(arg0 + 0x84);
            f = *(f32 *)(arg0 + 0x88);
            *(f32 *)(lbl_15_bss_0 + 0xC) = f;
            *(f32 *)(lbl_15_bss_0 + 0x10) = lbl_15_rodata_F4;
            *(s16 *)(lbl_15_bss_0 + 0x28) = 0x3F;
            *(s8 *)(lbl_15_bss_0 + 0x2A) = 5;
            fn_80025494(lbl_15_bss_0, f);
        }
        break;
    }
}

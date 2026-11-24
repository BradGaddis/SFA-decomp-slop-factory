#include "types.h"

typedef struct {
    u32 x;
    u32 y;
} Vec2u;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void *fn_8015FFD4(s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_800950A4(void *, void *, void *, void *);
extern void fn_80094D18(void *, s32);
extern void fn_800D335C(void *, void *, void *, s32, void *, s32, s32, s32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_14_1E3C();
extern void fn_14_1EEC();
extern void fn_14_1F38();
extern void fn_14_2B1C();
extern void fn_14_2EA8();
extern void fn_14_306C();
extern void fn_14_310C();
extern void fn_14_318C();
extern void fn_14_33C8();
extern void fn_14_33E4();
extern u8 lbl_14_data_2BC[];
extern u8 lbl_14_data_C8[];
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_BC;
extern const f32 lbl_14_rodata_114;
extern const f32 lbl_14_rodata_118;
extern const f32 lbl_14_rodata_11C;
extern const f32 lbl_14_rodata_120;
extern const f32 lbl_14_rodata_124;
extern const f32 lbl_14_rodata_128;
extern const f32 lbl_14_rodata_12C;
extern Vec3u lbl_14_rodata_88;
extern u8 lbl_80230734[];
extern u8 lbl_80232E38[];
extern u8 lbl_802B2900[];

void fn_14_19D8(u8 *arg0, s32 arg1) {
    u8 *p;
    s32 i;
    s32 t;
    u32 v;
    u8 sp10[8];
    Vec2u sp8;
    Vec3u sp18;

    arg0 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x180);
    if (arg0 == 0) {
        return;
    }
    p = arg0;
    *(void **)(p + 0x13C) = fn_8015FFD4(0x640);
    *(void **)(p + 0x140) = fn_8015FFD4(0x640);
    if (*(u32 *)(p + 0x13C) != 0 && *(u32 *)(p + 0x140) != 0) {
        fn_8002010C(p, 4, 0);
        fn_8001F4C0(p, 0xDAC);
        *(s16 *)(p + 0xE4) = 0xB;
        *(u8 *)(p + 0xAC) = 0;
        *(u8 *)(p + 0x100) = arg1;
        *(u8 *)(p + 0x101) = 1;
        *(u8 *)(p + 0x102) = 0;
        *(u8 *)(p + 0x103) = 0;
        *(f32 *)(p + 0x104) = lbl_14_rodata_A8;
        *(u8 *)(p + 0x109) = 0;
        *(u8 *)(p + 0x10A) = 0;
        *(u8 *)(p + 0x10B) = 0;
        *(volatile u32 *)(p + 0x164) = 0;
        v = *(volatile u32 *)(p + 0x164);
        *(u32 *)(p + 0x168) = (v != 0) ? *(u32 *)v : -1;
        if (arg1 == 0) {
            *(u32 *)(p + 0xA8) = 0x5E4;
            fn_800950A4(p + 0x118, *(void **)(p + 0x13C),
                        (void *)(lbl_80230734 + 0xE0), (void *)(lbl_80232E38 + 0x1098));
            t = *(s16 *)(*(u8 **)(p + 0x10) + 0xC4);
            *(u8 *)(p + 0x10F) = 1;
            *(s16 *)(p + 0x10C) = t;
            *(u8 *)(p + 0x10E) = 1;
            *(f32 *)(p + 0x114) = lbl_14_rodata_A8;
            *(u32 *)(p + 0x110) =
                *(u32 *)(lbl_14_data_C8 + (t * 0xC) + (*(u8 *)(p + 0x10F) * 4));
            fn_80094D18(p + 0x118, *(s16 *)(*(u32 *)(p + 0x110)));
        } else {
            *(u32 *)(p + 0xA8) = 0x5E6;
            fn_800950A4(p + 0x118, *(void **)(p + 0x13C),
                        (void *)(lbl_80230734 + 0x104), (void *)(lbl_80232E38 + 0x1194));
            t = *(s16 *)(*(u8 **)(p + 0x10) + 0xC4);
            *(u8 *)(p + 0x10F) = 2;
            *(s16 *)(p + 0x10C) = t;
            *(u8 *)(p + 0x10E) = 1;
            *(f32 *)(p + 0x114) = lbl_14_rodata_A8;
            *(u32 *)(p + 0x110) =
                *(u32 *)(lbl_14_data_C8 + (t * 0xC) + (*(u8 *)(p + 0x10F) * 4));
            fn_80094D18(p + 0x118, *(s16 *)(*(u32 *)(p + 0x110)));
        }
        sp18 = lbl_14_rodata_88;
        fn_800D335C(sp10, p + 0x144, p, 0x111, &sp18, 0, 0, 1, lbl_14_rodata_BC);
        sp8 = *(Vec2u *)(p + 0x144);
        fn_800D2EF8(&sp8, p + 0x40);
        *(f32 *)(p + 0x16C) = lbl_14_rodata_A8;
        *(f32 *)(p + 0x170) = lbl_14_rodata_114;
        *(f32 *)(p + 0x174) = lbl_14_rodata_118;
        *(f32 *)(p + 0x178) = lbl_14_rodata_11C;
        *(void **)(p + 0x20) = (void *)fn_14_2B1C;
        *(void **)(p + 0x24) = (void *)fn_14_1F38;
        *(void **)(p + 0x2C) = (void *)fn_14_1EEC;
        *(void **)(p + 0x28) = (void *)fn_14_1E3C;
        p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x120);
        if (p != 0) {
            fn_8002010C(p, 4, 0xA0);
            *(s16 *)(p + 0xE4) = 0;
            if (*(u8 *)(*(u8 **)(p + 0x10) + 0x100) != 0) {
                *(f32 *)(p + 0x80) = lbl_14_rodata_120;
                *(f32 *)(p + 0x84) = lbl_14_rodata_124;
                *(f32 *)(p + 0x88) = lbl_14_rodata_128;
            } else {
                *(f32 *)(p + 0x80) = lbl_14_rodata_12C;
                *(f32 *)(p + 0x84) = lbl_14_rodata_124;
                *(f32 *)(p + 0x88) = lbl_14_rodata_128;
            }
            *(void **)(p + 0xC4) = (void *)fn_14_2EA8;
            *(void **)(p + 0x20) = (void *)fn_14_318C;
            *(void **)(p + 0x24) = (void *)fn_14_310C;
            *(void **)(p + 0x2C) = (void *)fn_14_306C;
        }
        {
            u8 *q = lbl_14_data_2BC + (arg1 * 0x78);
            for (i = 0; i < 12; i++) {
                p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x110);
                if (p != 0) {
                    fn_8002010C(p, 4, *(s16 *)(q + 0));
                    *(s16 *)(p + 0xE4) = 0;
                    *(u32 *)(p + 0xA8) = 0;
                    *(u32 *)(p + 0x90) = *(s16 *)(q + 4);
                    *(u32 *)(p + 0x94) = *(s16 *)(q + 6);
                    *(u32 *)(p + 0x98) = *(s16 *)(q + 8);
                    *(void **)(p + 0xC4) = (void *)fn_14_33C8;
                    *(u8 *)(p + 0xCC) = 7;
                    *(u32 *)(p + 0x100) = arg1;
                    *(u32 *)(p + 0x104) = i;
                    *(u32 *)(p + 0x20) = 0;
                    *(void **)(p + 0x24) = (void *)fn_14_33E4;
                    *(u32 *)(p + 0x2C) = 0;
                    *(u16 *)(p + 6) = *(u16 *)(p + 6) & 0xFFFE;
                }
                q += 0xA;
            }
        }
        return;
    }
    fn_8003CFD0(lbl_802B2900, arg0);
}

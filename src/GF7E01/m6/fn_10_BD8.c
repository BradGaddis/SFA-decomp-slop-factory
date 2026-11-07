#include "types.h"

extern u8 *lbl_10_bss_0;
extern f32 lbl_10_data_840[];
extern f32 lbl_10_data_8A0[];
extern const f32 lbl_10_rodata_38C;
extern const f32 lbl_10_rodata_42C;
extern const f32 lbl_10_rodata_430;
extern const f32 lbl_10_rodata_434;
extern const f32 lbl_10_rodata_44C;
extern const f32 lbl_10_rodata_454;
extern const f32 lbl_10_rodata_478;
extern const f32 lbl_10_rodata_47C;
extern const f64 lbl_10_rodata_498;
extern u8  lbl_10_rodata_458[];
extern u8  lbl_10_rodata_480[];
extern u8  lbl_8029A8B0[];

extern void fn_800B0F14(void *, void *, void *);
extern void fn_80177604(void);
extern void fn_8015D1C4(void);
extern void fn_80177C48(void);
extern void fn_80177DE8(s32, s32);
extern void fn_80177E2C(s32, s32);
extern void fn_80177EC8(s32, f32, f32, f32);
extern void fn_80177EF0(s32, f32, f32, f32);
extern void fn_80177E7C(s32, f32, f32, f32);
extern void fn_80177F18(s32, s32);
extern void fn_80177F38(f32, f32, f32);
extern void fn_80169B04(s32);
extern void fn_800ACD5C(void);
extern void fn_10_1D78(void *);
extern void fn_80162610(s32);
extern void fn_801625C0(f32, f32, f32);
extern void fn_8016255C(s32, f32, f32);
extern void fn_801775E4(void);
extern void fn_80177900(s32, s32);
extern void fn_800ACBC0(void);
extern void fn_8015F49C(s32, s32);
extern s32  fn_801EFB1C(f32);
extern void fn_8015F4EC(const char *, ...);
extern void fn_8003CA20(u32);

void fn_10_BD8(u8 *p) {
    s32 i;
    s32 j;

    if (*(s32 *)(p + 0x34) >= 2) {
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
            s8 t = 1 - *(u8 *)(p + 0x78);
            *(u8 *)(p + 0x78) = t;
            if (t != 0) {
                fn_800B0F14(p + 0x200, p + 0x230, p + 0xF8);
            }
        }
        fn_80177604();
        fn_8015D1C4();

        *lbl_10_data_840 = lbl_10_rodata_38C;
        lbl_10_data_840[1] = lbl_10_rodata_38C;
        lbl_10_data_840[2] = lbl_10_rodata_430;
        lbl_10_data_840[3] = lbl_10_rodata_38C;
        lbl_10_data_840[4] = lbl_10_rodata_38C;
        lbl_10_data_840[5] = lbl_10_rodata_42C;
        lbl_10_data_840[6] = lbl_10_rodata_38C;
        lbl_10_data_840[7] = lbl_10_rodata_38C;
        lbl_10_data_840[8] = lbl_10_rodata_38C;
        lbl_10_data_840[9] = lbl_10_rodata_38C;
        lbl_10_data_840[10] = lbl_10_rodata_430;
        lbl_10_data_840[11] = lbl_10_rodata_38C;
        *lbl_10_data_8A0 = lbl_10_rodata_42C;
        lbl_10_data_8A0[1] = lbl_10_rodata_42C;
        lbl_10_data_8A0[2] = lbl_10_rodata_42C;
        lbl_10_data_8A0[3] = lbl_10_rodata_38C;
        lbl_10_data_8A0[4] = lbl_10_rodata_38C;
        lbl_10_data_8A0[5] = lbl_10_rodata_38C;
        lbl_10_data_8A0[6] = lbl_10_rodata_38C;
        lbl_10_data_8A0[7] = lbl_10_rodata_38C;
        lbl_10_data_8A0[8] = lbl_10_rodata_434;
        lbl_10_data_8A0[9] = lbl_10_rodata_434;
        lbl_10_data_8A0[10] = lbl_10_rodata_434;
        lbl_10_data_8A0[11] = lbl_10_rodata_38C;

        fn_80177C48();

        for (i = 0; i < 8; i++) {
            fn_80177DE8(i, 0);
        }
        for (j = 0; j < 2; j++) {
            fn_80177E2C(j, 1);
            fn_80177EC8(j, lbl_10_data_8A0[j * 4], lbl_10_data_8A0[j * 4 + 1],
                        lbl_10_data_8A0[j * 4 + 2]);
            fn_80177EF0(j, lbl_10_data_8A0[j * 4], lbl_10_data_8A0[j * 4 + 1],
                        lbl_10_data_8A0[j * 4 + 2]);
            fn_80177E7C(j, lbl_10_data_840[j * 4], lbl_10_data_840[j * 4 + 1],
                        lbl_10_data_840[j * 4 + 2]);
            fn_80177F18(j, 4);
            fn_80177DE8(j, 1);
        }
        fn_80177F38(lbl_10_rodata_434, lbl_10_rodata_434, lbl_10_rodata_434);

        if (*(s32 *)(p + 0x254) == 0) {
            u32 t = *(u32 *)(p + 0x98) + 0xA;
            *(u32 *)(p + 0x98) = t;
            if (t > 0x12C00000) {
                *(u32 *)(p + 0x98) -= 0x12C00000;
            }
        }
        fn_80169B04(*(s32 *)(p + 0x98));
        fn_800ACD5C();
        if (*(s8 *)(p + 0x78) != 0) {
            fn_10_1D78(p);
        }
        if (*(u32 *)(lbl_10_bss_0 + 0x250) & 0x200) {
            fn_80162610(1);
            fn_801625C0(lbl_10_rodata_42C, lbl_10_rodata_42C, lbl_10_rodata_42C);
            fn_8016255C(0, lbl_10_rodata_38C, lbl_10_rodata_44C);
        } else {
            fn_80162610(0);
        }
        fn_8015D1C4();
        fn_801775E4();
        if (*(u32 *)(p + 0x250) & 0x200) {
            fn_801625C0(lbl_10_rodata_42C, lbl_10_rodata_42C, lbl_10_rodata_42C);
            fn_8016255C(0, lbl_10_rodata_38C, lbl_10_rodata_454);
            fn_80162610(1);
        }
        fn_80177900(1, 0);
        fn_800ACBC0();
        fn_80177900(1, 0);
        fn_80177604();
        if (!(*(u32 *)(p + 0x250) & 0x100)) {
            fn_8015F49C(1, 0x1A);
            fn_8015F4EC((const char *)lbl_10_rodata_458,
                        *(f32 *)(p + 0x200), *(f32 *)(p + 0x204),
                        *(f32 *)(p + 0x208),
                        (s32)((lbl_10_rodata_478 * (f32)*(s32 *)(p + 0x230)) /
                              lbl_10_rodata_47C) % 360,
                        (s32)((lbl_10_rodata_478 * (f32)*(s32 *)(p + 0x234)) /
                              lbl_10_rodata_47C) % 360,
                        (s32)((lbl_10_rodata_478 * (f32)*(s32 *)(p + 0x238)) /
                              lbl_10_rodata_47C) % 360);
        }
        fn_801775E4();
        if (*(s8 *)(p + 0x7C) != 0) {
            fn_8003CA20(*(u32 *)(lbl_10_bss_0 + 0x40));
        }
        fn_8003CA20(*(u32 *)(lbl_10_bss_0 + 0x48));
        fn_80177604();
        if (!(*(u32 *)(p + 0x250) & 0x100)) {
            fn_8015F49C(1, 1);
            fn_8015F4EC((const char *)lbl_10_rodata_480, *(u32 *)(p + 0x120),
                        fn_801EFB1C(*(f32 *)(p + 0xA8)));
        }
    }
}

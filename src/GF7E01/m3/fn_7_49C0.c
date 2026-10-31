#include "types.h"

extern u8 lbl_802B2900;
extern u8 lbl_7_bss_14[];
extern u8 lbl_7_bss_10;
extern u8 lbl_802995E0[];
__declspec(section ".rodata") extern const f32 lbl_7_rodata_1B4;
__declspec(section ".rodata") extern const f32 lbl_7_rodata_1B8;

extern void fn_7_6264();
extern void fn_7_6150();
extern void fn_7_5FB0();
extern void fn_7_5EF4();
extern void fn_80177C48();
extern void fn_80177DE8(u32, u32);
extern void fn_80177E2C(u32, u32);
extern void fn_80177EC8(u32, f32, f32, f32);
extern void fn_80177EF0(u32, f32, f32, f32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern void fn_8001C7CC(void *);
extern u32 fn_8001CAB4();
extern void fn_7_8C5C(void *);
extern void fn_8005F470(void *, u32, u32, u32);
extern void fn_7_8700(void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);

u8 *fn_7_49C0(u8 *p, s32 a1) {
    if ((p = fn_8003D1D4(&lbl_802B2900, p, -1, 0x400)) != 0) {
        *(u32 *)(p + 0x20) = (u32)fn_7_6264;
        *(u32 *)(p + 0x24) = (u32)fn_7_6150;
        *(u32 *)(p + 0x2C) = (u32)fn_7_5FB0;
        *(u32 *)(p + 0x28) = (u32)fn_7_5EF4;
        *(u16 *)(p + 6) |= 1;
        fn_80177C48();
        fn_80177DE8(0, 1);
        fn_80177E2C(0, 1);
        fn_80177EC8(0, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
        fn_80177EF0(0, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
        fn_80177E7C(0, lbl_7_rodata_1B8, lbl_7_rodata_1B8, lbl_7_rodata_1B8);
        fn_80177F18(0, 0x40);
        *(s8 *)(p + 0x271) = -1;
        *(u8 *)(p + 0xA4) = lbl_7_bss_14[0];
        fn_8001C7CC(lbl_802995E0 + 0x6E);
        *(u32 *)(p + 0x2C8) = fn_8001CAB4();
        *(u8 *)(p + 0x22C) = (a1 >> 6) & 1;
        if ((s8)*(u8 *)(p + 0x22C) != 0) {
            fn_7_8C5C(p);
            fn_8005F470(p, 5, 1, 1);
            if ((a1 & 3) == 2) {
                *(u32 *)(p + 0x34) = 1;
            }
        } else {
            fn_7_8700(p);
        }
        *(u32 *)&lbl_7_bss_10 = (u32)p;
    }
    return p;
}

#include "types.h"

extern u8 lbl_802B2900;
extern u8 lbl_6_bss_260;
extern u8 lbl_802A2D0C[];
__declspec(section ".data") extern u32 lbl_80385AF4;
extern u8 lbl_80385B0C;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_510;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_514;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_578;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_57C;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_580;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_584;

extern void fn_6_6918();
extern void fn_8009FA0C();
extern void fn_6_3D84();
extern void fn_6_3C38();
extern void fn_80177E2C(u32, u32);
extern void fn_80177EC8(u32, f32, f32, f32);
extern void fn_80177EF0(u32, f32, f32, f32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177F38(f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern void fn_80177DE8(u32, u32);
extern void fn_80015E80();
extern u8 *fn_8003D1D4(void *, void *, s32, s32);

u8 *fn_6_B18(u8 *p, u32 a1) {
    u32 v;

    if ((p = fn_8003D1D4(&lbl_802B2900, p, -1, 0x3D0)) != 0) {
        *(u32 *)(p + 0x20) = (u32)fn_6_6918;
        *(u32 *)(p + 0x24) = (u32)fn_8009FA0C;
        *(u32 *)(p + 0x2C) = (u32)fn_6_3D84;
        *(u32 *)(p + 0x28) = (u32)fn_6_3C38;
        *(u16 *)(p + 6) |= 1;
        fn_80177E2C(0, 1);
        fn_80177EC8(0, lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510);
        fn_80177EF0(0, lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510);
        fn_80177E7C(0, lbl_6_rodata_578, lbl_6_rodata_578, lbl_6_rodata_578);
        fn_80177F38(lbl_6_rodata_57C, lbl_6_rodata_57C, lbl_6_rodata_57C);
        fn_80177F18(0, 0x40);
        fn_80177DE8(0, 1);
        *(u32 *)&lbl_6_bss_260 = (u32)p;
        *(u32 *)(p + 0xAC) = a1;
        *(u8 *)(p + 0x50) = 0;
        *(u32 *)(p + 0x94) = 1;
        *(f32 *)(p + 0x74) = lbl_6_rodata_510;
        *(f32 *)(p + 0x70) = lbl_6_rodata_578;
        v = 6;
        if (lbl_802A2D0C[6] == 1) {
            v = 0xC;
        }
        *(u8 *)(p + 0x144) = v;
        *(f32 *)(p + 0xD0) = lbl_6_rodata_514;
        *(f32 *)(p + 0xD4) = lbl_6_rodata_580;
        *(f32 *)(p + 0xD8) = lbl_6_rodata_584;
        *(f32 *)(p + 0xE0) = lbl_6_rodata_514;
        *(f32 *)(p + 0xE4) = lbl_6_rodata_580;
        *(f32 *)(p + 0xE8) = lbl_6_rodata_514;
        *(f32 *)(p + 0xF0) = lbl_6_rodata_514;
        *(f32 *)(p + 0xF4) = lbl_6_rodata_510;
        *(f32 *)(p + 0xF8) = lbl_6_rodata_514;
        lbl_80385AF4 = 0x3C;
        *(u32 *)&lbl_80385B0C = 0;
        fn_80015E80();
    }
    return p;
}

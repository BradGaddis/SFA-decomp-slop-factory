#include "types.h"

extern u8 lbl_802B2900;
extern u8 lbl_9_bss_260;
extern u8 lbl_802A2D0C[];
extern u8 lbl_80385B0C;
extern u8 lbl_9_data_A0[];
__declspec(section ".rodata") extern const f32 lbl_9_rodata_CC;
__declspec(section ".rodata") extern const f32 lbl_9_rodata_D0;
__declspec(section ".rodata") extern const f32 lbl_9_rodata_E0;
__declspec(section ".rodata") extern const f32 lbl_9_rodata_E4;

extern void fn_9_19B0();
extern void fn_8009FA0C();
extern void fn_9_D88();
extern void fn_9_C64();
extern void fn_80015E80();
extern void fn_80177E2C(u32, u32);
extern void fn_80177EC8(u32, f32, f32, f32);
extern void fn_80177EF0(u32, f32, f32, f32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177F38(f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern void fn_80177DE8(u32, u32);
extern void fn_9_28E0(void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);

u8 fn_9_994[0](u8 *p, s32 a1) {
    s32 v;

    if ((p = fn_8003D1D4(&lbl_802B2900, p, -1, 0x1D0)) != 0) {
        *(u32 *)(p + 0x20) = (u32)fn_9_19B0;
        *(u32 *)(p + 0x24) = (u32)fn_8009FA0C;
        *(u32 *)(p + 0x2C) = (u32)fn_9_D88;
        *(u32 *)(p + 0x28) = (u32)fn_9_C64;
        *(u16 *)(p + 6) |= 1;
        *(u32 *)&lbl_80385B0C = 0;
        fn_80015E80();
        fn_80177E2C(0, 1);
        fn_80177EC8(0, lbl_9_rodata_D0, lbl_9_rodata_D0, lbl_9_rodata_D0);
        fn_80177EF0(0, lbl_9_rodata_D0, lbl_9_rodata_D0, lbl_9_rodata_D0);
        fn_80177E7C(0, lbl_9_rodata_E0, lbl_9_rodata_E0, lbl_9_rodata_E0);
        fn_80177F38(lbl_9_rodata_E4, lbl_9_rodata_E4, lbl_9_rodata_E4);
        fn_80177F18(0, 0x40);
        fn_80177DE8(0, 1);
        *(f32 *)(p + 0x170) = lbl_9_rodata_CC;
        *(f32 *)(p + 0x174) = lbl_9_rodata_CC;
        *(f32 *)(p + 0x178) = lbl_9_rodata_E0;
        *(f32 *)(p + 0x180) = lbl_9_rodata_CC;
        *(f32 *)(p + 0x184) = lbl_9_rodata_D0;
        *(f32 *)(p + 0x188) = lbl_9_rodata_CC;
        *(u32 *)(p + 0x13C) = 1;
        *(u32 *)(p + 0x140) = 0;
        *(u32 *)(p + 0x144) = 0;
        *(u32 *)(p + 0x154) = 0x14;
        *(u32 *)(p + 0x134) = 0;
        *(u32 *)(p + 0x14C) = 0;
        *(f32 *)(p + 0x18C) = lbl_9_rodata_D0;
        *(u32 *)(p + 0x108) = 1;
        *(u32 *)(p + 0xE0) = a1;
        *(u32 *)(p + 0xDC) = lbl_802A2D0C[6];
        *(u32 *)(p + 0x190) = (u32)(lbl_9_data_A0 + (*(s32 *)(p + 0xE0) / 2) * 0x80);
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x06] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x06] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x16] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x16] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x26] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x26] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x36] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x36] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x46] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x46] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x56] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x56] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x66] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x66] = 0;
        }
        if ((s8)((u8 *)*(u32 *)(p + 0x190))[0x76] > 0) {
            ((u8 *)*(u32 *)(p + 0x190))[0x76] = 0;
        }
        v = *(s32 *)(p + 0xE0) / 2;
        switch (v) {
        case 0:
        case 3:
        case 4:
        case 7:
            *(u32 *)(p + 0xE4) = 8;
            break;
        default:
            *(u32 *)(p + 0xE4) = 7;
            break;
        }
        *(u32 *)&lbl_9_bss_260 = (u32)p;
        fn_9_28E0(p);
    }
    return p;
}

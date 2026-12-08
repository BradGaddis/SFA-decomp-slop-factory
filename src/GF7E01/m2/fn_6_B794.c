#include "types.h"

extern void fn_800A8E04(f32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A70E4(int);
extern s32 fn_801F7320(char *, const char *, ...);
extern void fn_800A8E6C(u32, u32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 fn_800A8E98(u32, void *, u32);
extern void fn_800A8278(u32, u32, s32);
extern u32 fn_800A8774(u32, s32);
extern void fn_800A8DF0(f32, f32);

extern u8 *lbl_6_bss_260;
extern f32 lbl_6_rodata_510;
extern char lbl_6_rodata_754[];
extern char lbl_6_rodata_760[];
extern char lbl_6_rodata_768[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_802995E0[];

void fn_6_B794(u32 arg0, f32 f1)
{
    char buf[0x10];

    if (((u8 *)lbl_6_bss_260)[0x50] == 0xE || ((u8 *)lbl_6_bss_260)[0x50] == 0xF || ((u8 *)lbl_6_bss_260)[0x50] == 0x13) {
        return;
    }
    fn_800A8E04(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, f1);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, f1);
    fn_800A70F4(lbl_6_rodata_510, lbl_6_rodata_510);
    fn_800A70E4(0);
    fn_801F7320(buf, lbl_6_rodata_754, arg0 + 1);
    fn_800A8E6C(0, 0x34);
    switch ((s32)lbl_802A2D0C[6]) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x27);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x18);
        break;
    }
    fn_800A8278(0x280, fn_800A8E98(*(u32 *)((u8 *)lbl_6_bss_260 + 0x4C), buf, lbl_802A2D0C[6] != 1), 3);
    fn_800A8DA8(0);
    fn_800A8DF0(lbl_6_rodata_510, lbl_6_rodata_510);
    switch ((s32)lbl_802A2D0C[6]) {
    case 1: {
        fn_801F7320(buf, lbl_6_rodata_760, arg0 + 1);
        fn_800A8E6C(0x1C, 0x12F);
        switch ((s32)lbl_802A2D0C[6]) {
        case 1:
            fn_800A8D94(0, 0);
            fn_800A8DA8(0x27);
            break;
        default:
            fn_800A8D94(-2, 0);
            fn_800A8DA8(0x18);
            break;
        }
        fn_800A8774(fn_800A8E98(*(u32 *)((u8 *)lbl_6_bss_260 + 0x4C), buf, lbl_802A2D0C[6] != 1), 3);
        fn_800A8DA8(0);
        fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, *(f32 *)((u8 *)lbl_6_bss_260 + 0x128));
        fn_801F7320(buf, lbl_6_rodata_768, (s8)lbl_802995E0[6] + 1);
        fn_800A8E6C(0x1C, 0x183);
        switch ((s32)lbl_802A2D0C[6]) {
        case 1:
            fn_800A8D94(0, 0);
            fn_800A8DA8(0x27);
            break;
        default:
            fn_800A8D94(-2, 0);
            fn_800A8DA8(0x18);
            break;
        }
        fn_800A8774(fn_800A8E98(*(u32 *)((u8 *)lbl_6_bss_260 + 0x4C), buf, lbl_802A2D0C[6] != 1), 3);
        fn_800A8DA8(0);
        return;
    }
    default: {
    fn_801F7320(buf, lbl_6_rodata_760, arg0 + 1);
    fn_800A8E6C(0x1C, 0x12D);
    switch ((s32)lbl_802A2D0C[6]) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x29);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x1A);
        break;
    }
    fn_800A8774(fn_800A8E98(*(u32 *)((u8 *)lbl_6_bss_260 + 0x4C), buf, lbl_802A2D0C[6] != 1), 3);
    fn_800A8DA8(0);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, *(f32 *)((u8 *)lbl_6_bss_260 + 0x128));
    fn_801F7320(buf, lbl_6_rodata_768, (s8)lbl_802995E0[6] + 1);
    fn_800A8E6C(0x1C, 0x17D);
    switch ((s32)lbl_802A2D0C[6]) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x29);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x1A);
        break;
    }
    fn_800A8774(fn_800A8E98(*(u32 *)((u8 *)lbl_6_bss_260 + 0x4C), buf, lbl_802A2D0C[6] != 1), 3);
    fn_800A8DA8(0);
    }
    }
}
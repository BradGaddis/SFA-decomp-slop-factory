#include "types.h"

extern u8 lbl_21_bss_18[];
extern u8 lbl_21_data_7390[];
extern f32 lbl_21_rodata_174;
extern f32 lbl_21_rodata_178;

extern void fn_21_8980(void);
extern void fn_21_6060(u8 *, s32);
extern void fn_21_7C80(s32);
extern void fn_21_8E40(void);
extern s32 VIGetTvFormat(void);

void fn_21_9180(void) {
    u8 *dat = lbl_21_data_7390;
    u8 *bss = lbl_21_bss_18;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *p3;
    u8 *p4;
    u8 *p5;
    u8 *p6;
    u8 *p7;
    u8 *p8;
    u8 *p9;

    fn_21_8980();
    fn_21_6060(bss + 0x24, 0x4C);
    fn_21_6060(bss + 0x70, 0x4C);
    fn_21_6060(bss + 0xBC, 0x4C);
    fn_21_6060(bss + 0x108, 0x4C);
    fn_21_6060(bss + 0x178, 0x4C);
    fn_21_6060(bss + 0x1C4, 0x4C);
    fn_21_6060(bss + 0x210, 0x4C);
    fn_21_6060(bss + 0x25C, 0x4C);
    fn_21_6060(bss + 0x2A8, 0x4C);
    fn_21_6060(bss + 0x154, 0x24);
    fn_21_6060(bss + 0x2F4, 0x4C);
    fn_21_6060(bss + 0x340, 0x18);

    p0 = bss + 0x24;
    p1 = bss + 0x70;
    p2 = bss + 0xBC;
    p3 = bss + 0x108;
    p4 = bss + 0x2F4;
    p5 = bss + 0x340;
    p6 = bss + 0x178;
    p7 = bss + 0x1C4;
    p8 = bss + 0x210;
    p9 = bss + 0x154;

    *(u16 *) (p0 + 0x3E) = 0;
    *(u16 *) (p1 + 0x3E) = 0;
    *(u16 *) (p2 + 0x3E) = 0;
    *(u16 *) (p3 + 0x3E) = 0;
    *(u16 *) (p4 + 0x3C) = 0;
    *(u16 *) (p5 + 0x0E) = 0;
    *(u16 *) (p6 + 0x3E) = 0;
    *(u16 *) (p7 + 0x3E) = 0;
    *(u16 *) (p8 + 0x3E) = 0;
    *(u32 *) (p0 + 0x04) = 0;
    *(u32 *) (p1 + 0x04) = 0;
    *(u32 *) (p2 + 0x04) = 0;
    *(u32 *) (p3 + 0x04) = 0;
    *(u32 *) (p9 + 0x04) = 0;
    *(u32 *) (p4 + 0x04) = 0;
    *(u32 *) (p5 + 0x04) = 0;
    *(u16 *) (p0 + 0x48) = 0;
    *(u16 *) (p1 + 0x48) = 0;
    *(u16 *) (p2 + 0x48) = 0;
    *(u32 *) (p6 + 0x04) = 0;
    *(u32 *) (p7 + 0x04) = 0;
    *(u32 *) (p8 + 0x04) = 0;
    *(u8 *) (p5 + 0x0D) = 0;

    fn_21_7C80(0);
    fn_21_8E40();

    switch (VIGetTvFormat()) {
    case 0:
    case 2:
    case 5:
        *(s32 *) (dat + 0x3B4) = 2;
        *(f32 *) (dat + 0x3B8) = lbl_21_rodata_174;
        *(s32 *) (dat + 0x3BC) = 0x3C;
        break;
    default:
        *(s32 *) (dat + 0x3B4) = 2;
        *(f32 *) (dat + 0x3B8) = lbl_21_rodata_178;
        *(s32 *) (dat + 0x3A8) = 0x280;
        *(s32 *) (dat + 0x3AC) = 0x280;
        *(s32 *) (dat + 0x3B0) = 0xA0;
        *(s32 *) (dat + 0x3BC) = 0x32;
        break;
    }
}

#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_19_bss_18[];
extern u8 lbl_19_data_B388[];
extern const f32 lbl_19_rodata_174[];

extern void fn_19_8960(void);
extern void fn_19_6040(u8 *, u32);
extern void fn_19_7C60(void);
extern void fn_19_8E20(void);
extern s32 VIGetTvFormat(void);

void fn_19_9160(void) {
    u8 *p = lbl_19_bss_18;
    u8 *d = lbl_19_data_B388;
    u8 *q24;
    u8 *q70;
    u8 *qBC;
    u8 *q108;
    u8 *q2F4;
    u8 *q340;
    u8 *q178;
    u8 *q1C4;
    s32 fmt;
    u8 *q210;
    u8 *q154;

    fn_19_8960();
    fn_19_6040(p + 0x24, 0x4C);
    fn_19_6040(p + 0x70, 0x4C);
    fn_19_6040(p + 0xBC, 0x4C);
    fn_19_6040(p + 0x108, 0x4C);
    fn_19_6040(p + 0x178, 0x4C);
    fn_19_6040(p + 0x1C4, 0x4C);
    fn_19_6040(p + 0x210, 0x4C);
    fn_19_6040(p + 0x25C, 0x4C);
    fn_19_6040(p + 0x2A8, 0x4C);
    fn_19_6040(p + 0x154, 0x24);
    fn_19_6040(p + 0x2F4, 0x4C);
    fn_19_6040(p + 0x340, 0x18);

    q24 = p + 0x24;
    q70 = p + 0x70;
    qBC = p + 0xBC;
    q108 = p + 0x108;
    q2F4 = p + 0x2F4;
    q340 = p + 0x340;
    q178 = p + 0x178;
    q1C4 = p + 0x1C4;
    q210 = p + 0x210;
    q154 = p + 0x154;

    *(u16 *) (q24 + 0x3E) = 0;
    *(u16 *) (q70 + 0x3E) = 0;
    *(u16 *) (qBC + 0x3E) = 0;
    *(u16 *) (q108 + 0x3E) = 0;
    *(u16 *) (q2F4 + 0x3C) = 0;
    *(u16 *) (q340 + 0x0E) = 0;
    *(u16 *) (q178 + 0x3E) = 0;
    *(u16 *) (q1C4 + 0x3E) = 0;
    *(u16 *) (q210 + 0x3E) = 0;

    *(u32 *) (q24 + 0x04) = 0;
    *(u32 *) (q70 + 0x04) = 0;
    *(u32 *) (qBC + 0x04) = 0;
    *(u32 *) (q108 + 0x04) = 0;
    *(u32 *) (q154 + 0x04) = 0;
    *(u32 *) (q2F4 + 0x04) = 0;
    *(u32 *) (q340 + 0x04) = 0;

    *(u16 *) (q24 + 0x48) = 0;
    *(u16 *) (q70 + 0x48) = 0;
    *(u16 *) (qBC + 0x48) = 0;

    *(u32 *) (q178 + 0x04) = 0;
    *(u32 *) (q1C4 + 0x04) = 0;
    *(u32 *) (q210 + 0x04) = 0;

    *(u8 *) (q340 + 0x0D) = 0;

    fn_19_7C60();
    fn_19_8E20();
    fmt = VIGetTvFormat();
    switch (fmt) {
    case 0:
    case 2:
    case 5:
        *(u32 *) (d + 0x3B4) = 2;
        *(f32 *) (d + 0x3B8) = lbl_19_rodata_174[0];
        *(u32 *) (d + 0x3BC) = 0x3C;
        break;
    default:
        *(u32 *) (d + 0x3B4) = 2;
        *(f32 *) (d + 0x3B8) = lbl_19_rodata_174[5];
        *(u32 *) (d + 0x3A8) = 0x280;
        *(u32 *) (d + 0x3AC) = 0x280;
        *(u32 *) (d + 0x3B0) = 0xA0;
        *(u32 *) (d + 0x3BC) = 0x32;
        break;
    }
}

#include "types.h"

extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A8E6C(u32, u32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 fn_800A8E98(u32, u32, u32);
extern void fn_800A8278(u32, u32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A6738(const char *, ...);
extern s32 fn_800A7084(s8 *);
extern u32 strlen(u32);

extern f32 lbl_6_rodata_510;
extern f32 lbl_6_rodata_514;
extern const f32 lbl_6_rodata_588;
extern const f32 lbl_6_rodata_58C;
extern const f32 lbl_6_rodata_590;
extern const f32 lbl_6_rodata_5AC;
extern const f32 lbl_6_rodata_5B0;
extern const f32 lbl_6_rodata_5B4;
extern const f32 lbl_6_rodata_5B8;
extern const f32 lbl_6_rodata_640;
extern u8 lbl_6_rodata_5BC[];
extern u8 lbl_6_rodata_5C8[];
extern u8 lbl_6_rodata_644[];
extern u8 lbl_6_data_4C[];
extern u8 lbl_6_bss_260[];
extern u8 lbl_802A2D0C[];

void fn_6_22EC(u8 *self) {
    u8 *p;
    char buf[2];
    s32 total;
    s32 i;
    s32 y;
    s32 row;
    s32 col;
    s32 xx;
    s32 yy;
    s32 k;
    s32 so;
    s32 len;
    s32 t;
    u32 v;

    so = ((s32)(s8) * (u8 *)(self + 0x142)) << 3;
    p = (u8 *)(*(u32 *)(*(u32 *)(self + 0x1D4) + 0x10));
    *(u8 *)(p + (*(s32 *)(self + 0x98) * 0x10) + 8) = 1;

    fn_80180218(0x2000, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590);

    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                *(f32 *)(self + 0xB8));
    fn_800A8E6C(0, 9);
    switch (*(u8 *)(lbl_802A2D0C + 6)) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x27);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x18);
        break;
    }
    v = *(u8 *)(lbl_802A2D0C + 6);
    fn_800A8278(0x280,
                fn_800A8E98(*(u32 *)(*(u32 *)lbl_6_bss_260 + 0x4C),
                            (u32)lbl_6_rodata_5BC, ((1 - v) | (v - 1)) >> 31),
                3);
    fn_800A8DA8(0);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                lbl_6_rodata_510);
    fn_800A719C(0x16, 0x104);

    switch (*(u8 *)(self + 0x50)) {
    case 0x30:
    if (*(s32 *)(self + 0x88) == 1) {

    fn_800A70F4(lbl_6_rodata_640, lbl_6_rodata_640);

    total = 0;
    for (i = 0; i < (s32)(s8) * (u8 *)(self + 0x144); i++) {
        if ((s8) * (u8 *)(self + 0x1C0 + i) != 0) {
            buf[0] = *(u8 *)(self + 0x1C0 + i);
            buf[1] = 0;
            total += fn_800A7084((s8 *)buf);
        }
    }

    len = (s32)strlen((u32)(self + 0x1C0));
    if ((u32)len < (u32)(s32)(s8) * (u8 *)(self + 0x144)) {
        y = (0x118 - (total + fn_800A7084((s8 *)lbl_6_rodata_644))) / 2 + 0x2C;
        fn_800A719C(y + total, 0x4A);
        fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                    *(f32 *)(self + 0xB4));
        fn_800A6738((const char *)lbl_6_rodata_644);
    } else {
        y = (0x118 - total) / 2 + 0x2C;
    }
    fn_800A719C(y, 0x4A);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                lbl_6_rodata_510);
    fn_800A6738((const char *)lbl_6_rodata_5C8, (const char *)(self + 0x1C0));
    fn_800A70F4(lbl_6_rodata_510, lbl_6_rodata_510);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                lbl_6_rodata_510);

    k = 0;
    yy = 0x86;
    for (row = 0; row < 5; row++) {
        xx = 0x2C;
        for (col = 0; col < 12; col++) {
            if ((u32)k < strlen(*(u32 *)(lbl_6_data_4C + so))) {
                buf[0] = *(u8 *)(*(u32 *)(lbl_6_data_4C + so) +
                                 (row * 12) + col);
                buf[1] = 0;
                fn_800A719C(xx + ((0x18 - fn_800A7084((s8 *)buf)) / 2), yy);
                fn_800A6738((const char *)lbl_6_rodata_5C8, buf);
            }
            k++;
            xx += 0x30;
        }
        yy += 0x30;
    }

    t = *(u8 *)(self + 0x141);
    if ((u32)t < 0x64) {
        fn_800A1160(0x1002003A, ((t % 12) * 0x30) + 0x20, ((t / 12) * 0x30) + 0x7A,
                    *(f32 *)(self + 0xB4));
    } else if ((u32)t < 0xC8) {
        fn_800A1160(0x1002003B, ((t - 0x66) * 0x55) + 0x7E, 0x17F,
                    *(f32 *)(self + 0xB4));
    } else {
        fn_800A1160(0x1002003C, ((t - 0xC8) * 0x91) + 0x14C, 0x180,
                    *(f32 *)(self + 0xB4));
    }
    fn_800A1160(0x1002003D,
                (((s32)(s8) * (u8 *)(self + 0x142)) - 2) * 0x55 + 0x7E, 0x17F,
                lbl_6_rodata_510);
    if ((s8) * (u8 *)(self + 0x149) != 0) {
        fn_800A1160(0x1002003E, 0x7C, 0xC8, lbl_6_rodata_510);
    }
    }
        break;
    }
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0,
                lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
}

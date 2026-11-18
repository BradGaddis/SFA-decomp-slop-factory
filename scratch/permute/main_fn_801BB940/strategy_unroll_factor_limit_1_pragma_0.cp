#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern u8 lbl_8021A248;
__declspec(section ".data") extern u8 lbl_8036AB10;

void fn_801BB384(u32 a);
extern "C" void fn_801BAFC0(void);
extern "C" void fn_801BAC04(void);
extern "C" void fn_801BAB50(void);
extern "C" u32 fn_801BA9E4(void);
void fn_801BA608(u32 a);
u8 *fn_801BA460(u8 *p);
void fn_801B9C2C(u8 *p);
void fn_801B99A8(void);
void fn_801B9734(void);
void fn_801B922C(void);
void fn_801B8DC0(void);
void fn_801B8AF8(void);
void fn_801DF4C0(u8 *dst, u8 *src, u32 n);

#define P(o) (*(u8 **)(gb + (o)))

void fn_801BB940(u32 arg0) {
    u8 *gb = &lbl_8036AB10;
    u8 *ga = &lbl_8021A248;
    u8 *t0 = gb + 0x1400;
    u8 *t1 = gb + 0x1380;
    u8 *t2 = gb + 0x1280;
    u8 *t3 = gb + 0x1240;
    u8 *t4 = gb + 0x1140;
    u8 *t5 = gb + 0x1100;
    u8 *t6 = gb + 0x10C0;
    u8 *t7 = gb + 0x1040;
    u8 *t8 = gb + 0xF40;
    u8 *t9 = gb + 0xF00;
    u8 *t10 = gb + 0xB00;
    u8 *t11 = gb + 0xA80;
    u8 *t12 = gb + 0xA00;
    u8 *t13 = gb + 0x600;
    u8 *t14 = gb + 0x200;
    u8 *t15 = ga;
    u8 *t16 = ga + 0x20;
    u8 *t17 = ga + 0x40;
    u8 *t18 = ga + 0x60;
    u8 *t19 = ga + 0x80;
    u8 *t20 = ga + 0xA0;
    u8 *t21 = gb;
    u8 *p300;
    u8 *p;

    fn_801BB384(arg0);
    fn_801BAFC0();
    fn_801BAC04();
    fn_801BAB50();
    fn_801BA608(fn_801BA9E4());
    fn_801B9C2C(fn_801BA460(gb + 0xB00));
    fn_801B99A8();
    fn_801B9734();
    fn_801B922C();
    fn_801B8DC0();
    fn_801B8AF8();
    P(0x1654) = t0;
    P(0x1650) = t1;
    P(0x164C) = t2;
    P(0x1648) = t3;
    P(0x1644) = t4;
    P(0x1640) = t5;
    P(0x163C) = t6;
    P(0x1638) = t7;
    P(0x1634) = t8;
    P(0x1630) = t9;
    P(0x162C) = t10;
    P(0x1628) = t11;
    P(0x1624) = t12;
    P(0x1620) = t13;
    P(0x161C) = t14;
    P(0x1618) = t15;
    P(0x1614) = t16;
    P(0x1610) = t17;
    P(0x160C) = t18;
    P(0x1608) = t19;
    P(0x1604) = t20;
    P(0x1600) = t21;
    if (arg0) {
        p = (u8 *)arg0 + 0x3B0;
        P(0x1600) = p;
        fn_801DF4C0(p, gb, 0x80);
        p = (u8 *)arg0 + 0x3A0;
        P(0x1604) = p;
        fn_801DF4C0(p, ga + 0xA0, 4);
        p = (u8 *)arg0 + 0x380;
        P(0x1608) = p;
        fn_801DF4C0(p, ga + 0x80, 8);
        p = (u8 *)arg0 + 0x360;
        P(0x160C) = p;
        fn_801DF4C0(p, ga + 0x60, 8);
        p = (u8 *)arg0 + 0x340;
        P(0x1610) = p;
        fn_801DF4C0(p, ga + 0x40, 8);
        p = (u8 *)arg0 + 0x320;
        P(0x1614) = p;
        fn_801DF4C0(p, ga + 0x20, 8);
        p = (u8 *)arg0 + 0x300;
        P(0x1618) = p;
        fn_801DF4C0(p, ga, 8);
        p300 = (u8 *)arg0 + 0x300;
        p = (u8 *)arg0 + 0x280;
        P(0x1628) = p;
        fn_801DF4C0(p, gb + 0xA80, 0x20);
        p = p300 - 0x100;
        P(0x1624) = p;
        fn_801DF4C0(p, gb + 0xA00, 0x20);
        p = p300 - 0x200;
        P(0x1634) = p;
        fn_801DF4C0(p, t8, 0x40);
        p = p300 - 0x240;
        P(0x1630) = p;
        fn_801DF4C0(p, t9, 0x10);
        p = p300 - 0x280;
        P(0x163C) = p;
        fn_801DF4C0(p, t6, 0x10);
        p = p300 - 0x300;
        P(0x1638) = p;
        fn_801DF4C0(p, t7, 0x20);
    }
}

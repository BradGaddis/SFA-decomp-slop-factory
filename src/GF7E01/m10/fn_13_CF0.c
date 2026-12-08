#include "types.h"

extern void fn_80019C7C();
extern void fn_80162610();
extern u32 fn_8003D1D4();
extern void fn_8003E968();
extern void fn_801075BC();
extern void fn_800A9984();
extern void fn_80032DF8();
extern void fn_8008D8A8();
extern void fn_80092358();
extern void fn_80073084();
extern void fn_13_28E4();
extern void fn_80057378();
extern void fn_801101BC();
extern void fn_80105758();
extern void fn_8001D458();
extern u32 fn_80055430();
extern void fn_8002010C();
extern void fn_13_234();
extern u32 fn_80079250();
extern void fn_80040EFC();
extern void fn_80029108();
extern void fn_80028FCC();
extern void fn_80020838();
extern void fn_800A2164();
extern void fn_800A1878();
extern void fn_800A9904();
extern void fn_80072F98();
extern void fn_800A16BC();
extern void fn_800F4F34();
extern void fn_800D35D0();
extern void fn_800D35B8();
extern void fn_800D134C();
extern void fn_800EB2E4();
extern void fn_80101D0C();
extern void fn_800369CC();
extern void fn_80115BB8();
extern void fn_800B16D4();
extern void fn_800C29C4();
extern void fn_8008FEF8();

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];
extern u8 lbl_13_data_0[];
extern u8 lbl_13_rodata_110[];
extern f32 lbl_13_rodata_128;

#define B60W(o) (*(u32 *) (lbl_802A2B60 + (o)))
#define B60B(o) (*(u8 *) (lbl_802A2B60 + (o)))
#define B60S(o) (*(s32 *) (lbl_802A2B60 + (o)))

void fn_13_CF0(void *arg0) {
    u8 *p;
    u8 *block;
    u32 t;
    u32 u;
    u32 q;
    s32 sel;
    u32 tmp;

    fn_80019C7C();
    fn_80162610(0);
    t = fn_8003D1D4(lbl_802B2900, 0, -1, 0x38);
    if (t == 0) {
        goto done;
    }
    *(u32 *) ((u8 *) arg0 + 0x44) = t;
    fn_8003E968(arg0, t);
    fn_801075BC(arg0);
    fn_800A9984(arg0, t);
    fn_80032DF8(t);
    fn_8008D8A8(t, B60B(0x13E));
    fn_80092358(t);
    fn_80073084(t, B60B(0x13E));
    fn_13_28E4(t);
    fn_80057378(B60W(0x180));
    fn_801101BC(t, 0);
    fn_80105758(t, 0);
    B60B(0x15) = lbl_802A2D20[0];
    B60W(0x188) = fn_8003D1D4(lbl_802B2900, t, -1, 0x38);
    B60S(0) = 0;
    B60S(4) = 0;
    u = fn_8003D1D4(lbl_802B2900, t, -1, 0x38);
    if ((u != 0) && ((s8) lbl_802A2D20[0] >= 0)) {
        fn_8001D458(0);
        B60B(0x15) = lbl_802A2D20[0];
        if (B60B(0x13E) == 2) {
            p = (u8 *) fn_80055430(B60W(0x188), 0);
            sel = 0;
        } else {
            p = (u8 *) fn_80055430(B60W(0x188), 1);
            q = fn_8003D1D4(lbl_802B2900, p, -1, 0xD0);
            if (q != 0) {
                fn_8002010C(q, 1, -1);
                *(u32 *) (q + 0x20) = (u32) &fn_13_234;
                *(s32 *) (q + 0xA8) = 0x1F96;
                *(f32 *) (q + 0x80) = *(f32 *) (lbl_13_data_0 + 0);
                *(f32 *) (q + 0x84) = *(f32 *) (lbl_13_data_0 + 4);
                *(f32 *) (q + 0x88) = *(f32 *) (lbl_13_data_0 + 8);
                *(s32 *) (q + 0x90) = *(s32 *) (lbl_802A2B50 + 0);
                *(s32 *) (q + 0x94) = *(s32 *) (lbl_802A2B50 + 4);
                *(s32 *) (q + 0x98) = *(s32 *) (lbl_802A2B50 + 8);
                *(u8 *) (q + 0xB0) |= 0x80;
                *(u8 **) (q + 0xC0) = p;
                if (p != 0) {
                    *(s32 *) (q + 0xC4) = *(s32 *) p;
                }
            }
            sel = 1;
        }
        tmp = fn_80079250(u, 0, 0, lbl_13_rodata_110 + sel * 0xC, lbl_802A2B50, p);
        fn_80040EFC(0, tmp, lbl_13_rodata_128);
    }
    B60W(0x17C) = u;
    fn_80029108(t);
    fn_80028FCC(t);
    fn_80020838(t);
    fn_800A2164(0xA0, 0xA0);
    fn_800A1878(arg0);
    fn_800A9904(t, 0);
    fn_80072F98(t, B60B(0x13E));
    fn_800A16BC(t);
    fn_800F4F34();
    fn_800D35D0(t, 0x2EE, 1);
    fn_800D35B8();
    fn_800D134C(B60B(0x13E));
    fn_800EB2E4(t);
    fn_800A9904(t, 1);
    fn_80101D0C(t, 0);
    fn_800369CC(t);
    fn_80115BB8(t);
    fn_800B16D4(t);
    fn_800C29C4();
    fn_8008FEF8(t, B60B(0x13E));
done:
    ;
}
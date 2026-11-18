#include "types.h"

extern u8 lbl_80223B40[];
extern u8 lbl_8020A130[];
extern u8 lbl_802A2B60[];
extern u32 lbl_80386170;
extern u32 lbl_80386174;
extern u8 lbl_80385CC8;
extern u32 lbl_80385CCC;
extern u32 lbl_80385CD0;
extern const u32 lbl_80386FB4;
extern const u32 lbl_80386FB8;
extern const f64 lbl_80386FC0;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FCC;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FD4;
extern const f32 lbl_80386FD8;
extern const f32 lbl_80386FDC;
extern const f32 lbl_80386FE0;
extern const f32 lbl_80386FE4;
extern const f32 lbl_80386FE8;
extern f32 lbl_80386FEC;
extern const f32 lbl_80386FF0;
extern const f32 lbl_80386FF4;

extern void fn_800D335C(void *out, const void *tag, u32 a, u32 line, u32 b, u32 c, u32 d, u32 e, f32 f);
extern void fn_800D2EF8(void *out, u32 v);
extern void fn_800D32DC(void *out, u32 mode, f32 a, f32 b);
extern s32 fn_800D1468(void *out, u32 a, f32 b, f32 c);
extern s32 fn_800D13CC(void *out, u32 a, u32 b, u32 c, void *p, u32 d, f32 f);
extern void fn_800D1780(void *out, u32 a, u32 b, u32 c, u32 d, s32 e);
extern void fn_800D1834(void *out, void *p, s32 n);
extern void fn_800D18C8(void *out, u32 a, u32 b, f32 f);
extern void fn_800D245C(void *out, f32 f);
extern void fn_800D255C(void *out, f32 a, f32 b, f32 c);
extern void fn_800C9B60(void *p);

void fn_80021B58(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u8 *arg4, u32 arg5) {
    u8 *rec;
    u32 spBC[3];
    u32 spB4[2];
    u32 spAC[2];
    u32 spA4[2];
    u32 sp9C[2];
    u32 sp94[2];
    u32 sp8C[2];
    u32 sp84[2];
    u32 sp7C[2];
    u32 sp74[2];
    u32 sp6C[2];
    u32 sp64[2];
    u32 sp5C[2];
    u32 sp54[2];
    u32 sp4C[2];
    u32 sp44[2];
    u32 sp3C[2];
    u32 sp34[2];
    u32 sp2C[2];
    u32 sp24[2];
    u32 sp1C[2];
    u32 sp14[2];
    u32 sp8Arr[3];   u32 sp8Arr[2];
    f32 f;
    u32 t;
    u32 r24;
    u8 r25;

    rec = lbl_80223B40 + arg2 * 0xE;
    t = rec[0];

    if (t == 0xC) {
        *(u32 *) (arg0 + 0x2C) = 0;
        fn_800D335C(spAC, &lbl_80386170, arg0, 0x2A1, 0, 0, 0, 1, lbl_80386FCC);
        spA4[0] = lbl_80386170;
        spA4[1] = lbl_80386174;
        fn_800D2EF8(spA4, arg1);
        sp9C[0] = lbl_80386170;
        sp9C[1] = lbl_80386174;
        fn_800D32DC(sp9C, 1, lbl_80386FD0, lbl_80386FD0);
        sp94[0] = lbl_80386170;
        sp94[1] = lbl_80386174;
        fn_800D1780(sp94, 0x32, 0x4B, 0xFF, 0xFF, -1);
    } else if ((t == 0x1B) || (t == 0x11)) {
        spBC[0] = *(u32 *) lbl_8020A130;
        spBC[1] = *(u32 *) (lbl_8020A130 + 4);
        spBC[2] = *(u32 *) (lbl_8020A130 + 8);
        spB4[0] = lbl_80386FB4;
        spB4[1] = lbl_80386FB8;
        fn_800D335C(sp8C, &lbl_80386170, arg0, 0x18E, (u32) spBC, 0, 0, 1, lbl_80386FD4);
        sp84[0] = lbl_80386170;
        sp84[1] = lbl_80386174;
        fn_800D2EF8(sp84, arg1);
        { volatile u32 sel = (u32) ((0x1B - (s32) t) | ((s32) t - 0x1B)) >> 31; sp8Arr[2] = spB4[sel]; }
        sp7C[0] = lbl_80386170;
        sp7C[1] = lbl_80386174;
        fn_800D1834(sp7C, &sp8Arr[2], -1);
        if (arg3 != 0) {
            sp74[0] = lbl_80386170;
            sp74[1] = lbl_80386174;
            fn_800D32DC(sp74, 0, lbl_80386FD8, lbl_80386FDC);
        }
        sp6C[0] = lbl_80386170;
        sp6C[1] = lbl_80386174;
        fn_800D32DC(sp6C, 1, lbl_80386FD0, lbl_80386FE0);
        sp64[0] = lbl_80386170;
        sp64[1] = lbl_80386174;
        fn_800D245C(sp64, lbl_80386FDC);
    } else if (t == 0x16) {
        fn_800D335C(sp5C, &lbl_80386170, arg0, 0x1AC, 0, 0, 0, 1, lbl_80386FE4);
        sp54[0] = lbl_80386170;
        sp54[1] = lbl_80386174;
        fn_800D2EF8(sp54, arg1);
        sp4C[0] = lbl_80386170;
        sp4C[1] = lbl_80386174;
        fn_800D32DC(sp4C, 1, lbl_80386FD0, lbl_80386FE0);
    } else if (rec[6] != 0) {
        sp8Arr[1] = *(u32 *) (rec + 7);
        ((u8 *) &sp8Arr[1])[3] = (u8) ((f32) ((u8 *) &sp8Arr[1])[3] * lbl_80386FE8);
        if (lbl_80385CC8 != 0) {
        } else {
            lbl_80385CCC = 0;
            *(u32 *) ((u8 *) &lbl_80385CCC + 4) = (u32) -1;
            lbl_80385CC8 = 1;
        }
        r24 = 1;
        while (1) {
            sp8Arr[0] = sp8Arr[1];
            sp34[0] = lbl_80385CCC;
            sp34[1] = lbl_80385CD0;
            r25 = 0;
            if ((fn_800D13CC(sp34, 0, 0, arg1, &sp8Arr[0], arg0, lbl_80386FC8) == -1) && (r24 != 0)) {
                r25 = 1;
            }
            if (r25 == 0) {
                break;
            }
            fn_800D335C(sp44, &lbl_80385CCC, 0, 0x44, 0, 0, 0, 1, lbl_80386FC8);
            sp3C[0] = lbl_80385CCC;
            sp3C[1] = lbl_80385CD0;
            if (fn_800D1468(sp3C, 0x3800, lbl_80386FEC, lbl_80386FEC) == 0) {
                fn_800C9B60(&lbl_80385CCC);
            }
            r24 = 0;
        }
    }

    if (arg4 != 0) {
        u8 t2 = *(volatile u8 *) rec;
        if ((t2 == 0x12) || ((u8) (t2 - 0x13) <= 3) || (t2 == 0x1A) || (t2 == 0x11) || (t2 == 0x1B)) {
            f = lbl_80386FF0;
            if ((*(u8 *) (lbl_802A2B60 + 0x13F) == 1) && (rec[6] == 0)) {
                f *= lbl_80386FDC;
            }
            fn_800D335C(sp2C, arg4, arg0, 0x1AB, 0, 0, 0, 1, f);
            sp24[0] = *(u32 *) arg4;
            sp24[1] = *(u32 *) (arg4 + 4);
            fn_800D2EF8(sp24, arg5);
            sp1C[0] = *(u32 *) arg4;
            sp1C[1] = *(u32 *) (arg4 + 4);
            fn_800D18C8(sp1C, 0x1FB7, 0, lbl_80386FC8);
            sp14[0] = *(u32 *) arg4;
            sp14[1] = *(u32 *) (arg4 + 4);
            fn_800D255C(sp14, lbl_80386FD0, lbl_80386FF4, lbl_80386FD0);
        }
    }
}

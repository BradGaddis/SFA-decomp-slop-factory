#include "types.h"

#define F(T, p, off) (*(T *)((u8 *)(p) + (off)))

typedef struct {
    f32 x, y, z;
} Vec3F;

typedef struct {
    s32 x, y;
    f32 z;
} Ang3;

s32 fn_800F9FC0(u32, void *, void *, s32, s32, f32);
u32 fn_8003CE84(void *, void *);
u32 fn_8003CFD0(void *, void *);
void fn_80045AA8(void *, s32);
void fn_8004600C(void *, s32, u32, u8, s32, s32);
void fn_8004A6AC(void *);
void fn_801107AC(u8, void *);
void fn_8011041C(u8, void *, u32);
void fn_800C25B8(u32);
void fn_800C2570(u32);
s32 fn_801103B8(void *);
void fn_80022CFC(void *, u8);
void fn_80121A08(void *, u8);
f32 fn_8003C180(s32, f32, f32, f32);
void fn_800FA944(void *, u32 *, u32 *, u32 *, u32 *, f32);
void fn_800FA9E0(void *, u32 *, u32 *, u32 *, u32 *, f32);
void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void);
void fn_8003C754(void *, void *);
void fn_8004A6E8(void *, s32);
void fn_800482C4(void *, u8);
f32 fn_8003C7E8(f32);
void fn_8001295C(void *, void *, s32);
void fn_800131C4(void *, void *, void *);
f32 fn_800469A8(void *);
u32 fn_800FE83C(u32, s32, f32, f32, f32);
s32 fn_8010AEC8(void *, u8);
s32 fn_8010B150(void *, u8);

__declspec(section ".data") extern s16 lbl_80227B68[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900;

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_803879F0;
extern const f32 lbl_80387A0C;
extern const f32 lbl_80387A1C;
extern const f32 lbl_80387A20;
extern const f32 lbl_80387A24;
extern const f32 lbl_80387A28;
extern const f32 lbl_80387A2C;

u32 fn_800562F0(u8 *A) {
    u8 sp58[0x28];
    Vec3F vA;
    Ang3 in40;
    Vec3F out34;
    Ang3 in28;
    Vec3F out1C;
    Vec3F v10;
    s16 v8[3];

    u8 *S;
    s32 sel;
    u8 *p;
    f32 v;
    f32 t;
    u32 r;

    sel = 1;
    S = F(u8 *, A, 0x338);

    if (F(s32, A, 0x2AC) == 0) {
        if (fn_800F9FC0(F(u32, S, 0x6C), S + 0x74, S + 0x78, 2, 1,
                        F(f32, A, 0x110) / lbl_803879F0) != 0) {
            F(s32, A, 0x2AC) = F(s32, A, 0x2AC) + 1;
        }
    } else if (F(f32, A, 0x330) <= lbl_803879E4) {
        fn_8003CE84(&lbl_802B2900, A);
        return fn_8003CFD0(&lbl_802B2900, A);
    }

    switch (F(s32, A, 0x2AC)) {
    case 0:
        if (F(u32, S, 0xB8) != 0) {
            p = (u8 *)(F(u32, S, 0xB8) + F(s32, S, 0xB0) * 0x18);
            while (F(s32, S, 0xB0) < F(s32, S, 0xB4)) {
                if (((f32) F(s32, S, 0x74) + F(f32, S, 0x78)) <
                    ((f32) * (s16 *) (p + 2) + F(f32, p, 4))) {
                    break;
                }
                switch (*(s16 *) p) {
                case 1:
                    F(u8, S, 0xC0) = 1;
                    F(f32, S, 0xBC) = lbl_803879E4;
                    break;
                case 2:
                    F(u8, S, 0xC0) = 0;
                    break;
                case 3:
                    fn_80045AA8(A, 1);
                    break;
                case 4:
                    fn_80045AA8(A, 0);
                    break;
                case 6:
                    fn_8004600C(A, 2, F(u32, p, 8), F(u8, A, 0xE6), -1, 0);
                    fn_8004A6AC(A);
                    fn_801107AC(F(u8, A, 0x2B0), A + 0x268);
                    if (F(s16, A, 0x268) <= 0) {
                        fn_8011041C(F(u8, A, 0x2B0), A, F(u32, S, 0x6C));
                    }
                    break;
                case 7:
                    fn_800C25B8(F(u32, p, 8));
                    break;
                case 11:
                    if (fn_801103B8(A) == 0) {
                        fn_8011041C(F(u8, A, 0x2B0), A, F(u32, S, 0x6C));
                        fn_800C25B8(F(u32, p, 8));
                        fn_800C25B8(F(u32, p, 0xC));
                        fn_800C25B8(F(u32, p, 0x10));
                        F(u8, S, 0xC2) = (u8) F(s32, p, 0x14);
                        F(u8, S, 0xC3) = 0;
                        F(s32, A, 0x2AC) = 1;
                    }
                    break;
                case 12:
                    fn_8011041C(F(u8, A, 0x2B0), A, F(u32, S, 0x6C));
                    fn_800C2570(F(u32, p, 8));
                    fn_800C2570(F(u32, p, 0xC));
                    fn_800C2570(F(u32, p, 0x10));
                    if (F(s16, A, 0x268) <= 0) {
                        F(u8, S, 0xC2) = (u8) F(s32, p, 0x14);
                        F(u8, S, 0xC3) = 0;
                        F(s32, A, 0x2AC) = 1;
                    }
                    break;
                case 13:
                    F(u8, S, 0xC1) = 1;
                    F(f32, S, 0xE0) = lbl_803879E4;
                    F(f32, S, 0xD8) = F(f32, A, 0x110) / lbl_803879F0;
                    F(f32, S, 0xDC) = (f32) F(s32, p, 8);
                    F(f32, S, 0xE4) = (f32) F(s32, p, 0xC) / lbl_80387A1C;
                    break;
                case 14:
                    F(u8, S, 0x80) = 1;
                    break;
                case 15:
                    F(u8, S, 0x80) = 0;
                    break;
                case 16:
                    if (((u8 *) &lbl_802A2B60)[0x13F] != 1) {
                        fn_80022CFC(A + 0x80, (u8) (F(u32, p, 8) + 0x11));
                    } else {
                        fn_80121A08(A + 0x80, (u8) (F(u32, p, 8) + 0x11));
                    }
                    break;
                }
                p += 0x18;
                F(s32, S, 0xB0) = F(s32, S, 0xB0) + 1;
            }
        }
        if (F(u8, S, 0xC1) != 0) {
            if (F(f32, S, 0xE4) <= lbl_80385B08) {
                F(f32, A, 0x110) = F(f32, S, 0xDC);
                F(u8, S, 0xC1) = 0;
            } else {
                F(f32, S, 0xE0) = F(f32, S, 0xE0) + (lbl_80385B08 / F(f32, S, 0xE4));
                if (F(f32, S, 0xE0) > lbl_803879E8) {
                    F(f32, S, 0xE0) = lbl_803879E8;
                }
                F(f32, A, 0x110) = lbl_803879F0 * fn_8003C180(0, F(f32, S, 0xD8),
                                                             F(f32, S, 0xDC), F(f32, S, 0xE0));
                if (F(f32, S, 0xE0) >= lbl_803879E8) {
                    F(u8, S, 0xC1) = 0;
                }
                if (F(f32, S, 0xD8) > F(f32, S, 0xDC)) {
                    sel = 0;
                } else {
                    sel = 2;
                }
            }
        }
        p = (u8 *)(F(u32, S, 0x7C) + F(s32, S, 0x74) * 0x44);
        vA.x = F(f32, S, 0x88);
        vA.y = F(f32, S, 0x8C);
        vA.z = F(f32, S, 0x90);
        fn_800FA944(S + 0x88, (u32 *) p, (u32 *) (p + 0xC), (u32 *) (p + 0x18),
                    (u32 *) (p + 0x24), F(f32, S, 0x78));
        fn_800FA9E0(S + 0xA0, (u32 *) p, (u32 *) (p + 0xC), (u32 *) (p + 0x18),
                    (u32 *) (p + 0x24), F(f32, S, 0x78));
        F(s32, S, 0xA0) = -F(s32, S, 0xA0);
        fn_8015E8A8(&vA, &vA, S + 0x88);
        F(f32, S, 0xAC) = fn_8015ECE4();
        break;
    case 1:
        switch (F(u8, S, 0xC3)) {
        case 0:
            F(f32, S, 0xC4) = lbl_803879E4;
            F(s32, S, 0xC8) = F(s32, S, 0xA0);
            F(s32, S, 0xD0) = F(s32, S, 0xA4);
            switch (F(u8, S, 0xC2)) {
            default:
                F(s32, S, 0xCC) = F(s32, S, 0xA0);
                F(s32, S, 0xD4) = F(s32, S, 0xA4);
                break;
            case 0:
                F(s32, S, 0xCC) = F(s32, S, 0xA0) - 0x4000;
                F(s32, S, 0xD4) = F(s32, S, 0xA4);
                break;
            case 2:
                F(s32, S, 0xCC) = F(s32, S, 0xA0);
                F(s32, S, 0xD4) = F(s32, S, 0xA4) - 0x4000;
                break;
            case 3:
                F(s32, S, 0xCC) = F(s32, S, 0xA0);
                F(s32, S, 0xD4) = F(s32, S, 0xA4) + 0x4000;
                break;
            case 4:
                F(s32, S, 0xCC) = F(s32, S, 0xA0) - 0x8000;
                F(s32, S, 0xD4) = F(s32, S, 0xA4);
                break;
            }
            F(u8, S, 0xC3) = F(u8, S, 0xC3) + 1;
            /* fallthrough */
        case 1:
            F(f32, S, 0xC4) = F(f32, S, 0xC4) + lbl_80385B08;
            if (F(f32, S, 0xC4) > lbl_803879E8) {
                F(f32, S, 0xC4) = lbl_803879E8;
            }
            F(s32, S, 0xA0) = (s32) fn_8003C180(1, (f32) F(s32, S, 0xC8),
                                                (f32) F(s32, S, 0xCC), F(f32, S, 0xC4));
            F(s32, S, 0xA4) = (s32) fn_8003C180(1, (f32) F(s32, S, 0xD0),
                                                (f32) F(s32, S, 0xD4), F(f32, S, 0xC4));
            in40.x = F(s32, S, 0xA4);
            in40.y = -F(s32, S, 0xA0);
            in40.z = F(f32, S, 0xAC);
            fn_8003C754(&out34, &in40);
            F(f32, S, 0x88) = F(f32, S, 0x88) + out34.x;
            F(f32, S, 0x8C) = F(f32, S, 0x8C) + out34.y;
            F(f32, S, 0x90) = F(f32, S, 0x90) + out34.z;
            break;
        }
        break;
    case 2:
        in28.x = F(s32, S, 0xA4);
        in28.y = -F(s32, S, 0xA0);
        in28.z = F(f32, S, 0xAC);
        fn_8003C754(&out1C, &in28);
        F(f32, S, 0x88) = F(f32, S, 0x88) + out1C.x;
        F(f32, S, 0x8C) = F(f32, S, 0x8C) + out1C.y;
        F(f32, S, 0x90) = F(f32, S, 0x90) + out1C.z;
        break;
    }

    fn_8004A6E8(A, sel - 1);
    fn_800482C4(A, (u8) (sel == 0));

    t = fn_8003C7E8(((f32) (F(s32, S, 0xA4) - F(s16, S, 0x82))) / lbl_80387A20);
    F(f32, S, 0x84) = -((lbl_80387A0C * t) - F(f32, S, 0x84));

    v = lbl_80387A24;
    v = (v > F(f32, S, 0x84)) ? v : F(f32, S, 0x84);
    t = (v > lbl_80387A28) ? lbl_80387A28
                           : ((lbl_80387A24 > F(f32, S, 0x84)) ? lbl_80387A24 : F(f32, S, 0x84));
    F(f32, S, 0x84) = t;

    v = F(f32, S, 0x84);
    F(f32, S, 0x84) = -((lbl_80387A2C * v * lbl_80385B00) - v);

    F(s16, S, 0x82) = (s16) F(s32, S, 0xA4);
    F(s32, S, 0xA8) = (s32) (lbl_80387A20 * F(f32, S, 0x84));

    v10.x = F(f32, S, 0x88);
    v10.y = F(f32, S, 0x8C);
    v10.z = F(f32, S, 0x90);
    v8[0] = (s16) F(s32, S, 0x60);
    v8[1] = (s16) F(s32, S, 0x64);
    v8[2] = (s16) F(s32, S, 0x68);
    fn_8001295C(&sp58, v8, 2);
    fn_800131C4(&v10, &v10, &sp58);
    F(f32, A, 0x80) = F(f32, S, 0x50) + v10.x;
    F(f32, A, 0x84) = F(f32, S, 0x54) + v10.y;
    F(f32, A, 0x88) = F(f32, S, 0x58) + v10.z;
    F(s32, A, 0x90) = F(s32, S, 0x60) + F(s32, S, 0xA0);
    F(s32, A, 0x94) = F(s32, S, 0x64) + F(s32, S, 0xA4);
    F(s32, A, 0x98) = F(s32, S, 0x68) + F(s32, S, 0xA8);

    if (F(u8, S, 0xC0) != 0) {
        F(f32, S, 0xBC) = F(f32, S, 0xBC) - lbl_80385B08;
        if (F(f32, S, 0xBC) < lbl_803879E4) {
            F(f32, S, 0xBC) = fn_800469A8(A);
        }
    }

    r = fn_800FE83C(F(u32, A, 0x94), lbl_80227B68[F(u8, A, 0x2B0)],
                    F(f32, A, 0x80), F(f32, A, 0x84), F(f32, A, 0x88));

    if (F(u8, S, 0x80) != 0 && ((u8 *) &lbl_802A2B60)[0x13F] != 1) {
        r = fn_8010AEC8(A + 0x80, F(u8, A, 0x2B1));
    }
    if (F(u8, A, 0x2B2) != 0) {
        r = fn_8010B150(A + 0x80, F(u8, A, 0x2B1));
    }
    return r;
}

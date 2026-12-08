#include "types.h"

typedef unsigned long long u64;
typedef long long s64;

extern s32 fn_801B72B4(void *, s32, s32);
extern s32 fn_801A9744(u32, s32, s32);
extern u32 fn_801B6B44(void *, u32);
extern s32 fn_801CEB3C(s32, s32);
extern void fn_801CCAD8(s32, s32, s32);
extern s32 fn_801B54CC(void *, void *);
extern s32 fn_801D946C(void *, s32);
extern s32 fn_801B7290(void *, void *, void *);
extern s32 fn_801B46BC(u32, u32, u32);
extern u32 fn_801D8854(u32, u32, u32, f64 *);
extern s32 memcmp(const void *, const void *, u32);
extern void fn_801D30B0(void *, void *, u32);
extern void fn_801D2E60(void *, void *, u32, u32, u32, s32);
extern void fn_801DA1CC(s32, s32, s32);
extern void fn_801D950C(void *, s32, s32);
extern s32 fn_801B546C(void *, void *);
extern void fn_801B53A4(void *, void *, void *, void *);
extern s32 fn_801CCBF0(void *, s32);
extern void fn_801B0C68(u32, u32);
extern s32 fn_801D2754(void *, void *, s32, s32);
extern u32 lbl_8021A6D0[];

typedef struct {
    u32 w0, w1, w2, w3, w4, w5, w6, w7;
} Q8;

typedef struct {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, wA;
} Q11;

struct Locals {
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    u32 pad34;
    u64 sp38;
    u64 sp40;
    u32 A[8];
    u32 B[8];
    u32 C[8];
};

u32 fn_801D3580(u8 *arg0, u32 *arg1, u32 arg2, u32 arg3, s32 *arg4) {
    struct Locals L;
    s64 acc;
    s64 t64;

    u8 *q;
    u8 *d;
    u8 *p29;
    u8 *p30;
    void *p27;
    s32 r17;
    s32 r19;
    s32 r22;
    s32 r23;
    s32 r18;
    s32 r24;
    s32 r25;
    u32 r20;
    s32 r21;
    s32 r26;
    u32 r28;
    s32 t0;
    s32 t1;
    u32 tmp;
    s32 r27;
    void *fp;
    void *f1;
    void *f2;
    s32 i;

    p30 = *(u8 **) (arg0 + 0x1FB8);
    p27 = *(void **) p30;
    p29 = p30 + 0x8C;
    *(s32 *) (p30 + 0xF90) = 0;
    fn_801B72B4(p27, *(s32 *) (p30 + 0xF8C), *(s32 *) (p30 + 0xF88));
    r17 = fn_801A9744(arg2, 0, 1);
    *arg4 = fn_801B6B44(p27, arg2);
    r19 = fn_801A9744(arg2, 0, 1) - r17;
    t0 = *arg4;
    switch (t0) {
    case 0:
        r17 = 0;
        break;
    case -2:
        if (r19 > 0) {
            r17 = 0;
        } else {
            r17 = fn_801CEB3C((s32) arg0, -2);
        }
        break;
    case -3:
        if (r19 > 0) {
            r17 = 0;
        } else {
            r17 = fn_801CEB3C((s32) arg0, -3);
        }
        break;
    default:
        r17 = fn_801CEB3C((s32) arg0, -0xFFF0FC);
        break;
    }
    fn_801CCAD8((s32) arg0, *(s32 *) (arg0 + 0x1FC0), r19);
    *(s64 *) (arg0 + 0x9A0) += r19;
    if (r17 != 0) {
        return r17;
    }
    if (*arg4 == -2) {
        return 0;
    }
    t0 = fn_801B54CC(p27, p29);
    *arg4 = t0;
    if (t0 != 0) {
        return fn_801CEB3C((s32) arg0, -0xFFF0FB);
    }
    r26 = arg3;
    r17 = arg3 & 0x40;
    if (r17) {
        t0 = *(s32 *) (arg0 + 0x90C);
        if (t0 > 0) {
            if (t0 == *(s32 *) p29) {
                if (*(s32 *) (arg0 + 0x910) == *(s32 *) (p29 + 4)) {
                    goto ok40;
                }
            }
            *arg4 = -2;
            return 0;
        }
ok40:
        fp = (void *) fn_801D946C(arg0, 0x5F);
        fn_801D946C(arg0, 0x5F);
        if (fp != 0) {
            if (((s32 (*)(s32, s32)) fp)(*(s32 *) p29, *(s32 *) (p29 + 4)) != 0) {
                *arg4 = -2;
                return 0;
            }
        }
    }
    t0 = *(s32 *) (p29 + 0x18);
    if (t0 == 1) {
        *(s32 *) (p30 + 0x174) = 0;
    } else if (*(s32 *) (arg0 + 0x38) == 3) {
        q = *(u8 **) (p30 + 0x164);
        if (q != NULL) {
            t1 = *(s32 *) (q + 0x6C);
            if (t0 == 2) {
                if (*(s32 *) (p29 + 0x14) < t1) {
                    if (t1 < 0x200) {
                        *(s32 *) (p30 + 0x174) = 1;
                    }
                }
            } else if (t0 == 3) {
                if (*(s32 *) (p29 + 0x14) >= t1) {
                    *(s32 *) (p30 + 0x174) = 1;
                }
            }
        }
    }
    fn_801B7290(p27, NULL, p30 + 0xF90);
    if (*(s32 *) (p30 + 0x10C) != (t0 = *(s32 *) (p29 + 0x30))) {
        *(s32 *) (p30 + 0x10C) = t0;
        *(s32 *) (p30 + 0x110) = 1;
    } else {
        *(s32 *) (p30 + 0x110) = 0;
    }
    if (r17) {
        f1 = (void *) fn_801D946C(arg0, 0x4D);
        f2 = (void *) fn_801D946C(arg0, 0x4E);
        if (f1 != 0) {
            t0 = fn_801B46BC(arg1[0], arg1[1], 1);
            if ((u32) t0 != 0) {
                ((void (*)(void *, u32, s32)) f1)(f2, arg1[0], (t0 + 4) - arg1[0]);
            }
        }
    }
    t0 = fn_801B46BC(arg1[0], arg1[1], 4);
    r17 = *(s32 *) (p30 + 0x110);
    r24 = (s32) *(u8 **) (arg0 + 0x1FB8);
    r20 = 0xFFFFFFFF;
    r27 = *(s32 *) (arg0 + 0x1FC0);
    r22 = -1;
    r25 = -1;
    r19 = -1;
    if (t0 != 0) {
        fn_801D8854((u32) arg0, r27, t0, (f64 *) &L.sp38);
        t64 = *(s64 *) &L.sp38;
        if (t64 > 0) {
            t1 = *(s32 *) (p29 + 0x10);
            r23 = lbl_8021A6D0[t1];
            if (*(s64 *) (arg0 + 0xE78) > 0) {
                t64 = t64
                    - ((s64) (*(s32 *) (p29 + 0x14)) * 0x055D4A80) / (s64) r23;
                t64 = t64 > 0 ? t64 : 0;
                *(s32 *) (arg0 + 0xE7C) = (s32) t64;
                *(s32 *) (arg0 + 0xE78) = (s32) (t64 >> 32);
            }
            acc = *(s64 *) &L.sp38 - *(s64 *) (arg0 + 0xE78);
            acc = acc > 0 ? acc : 0;
            if (memcmp((void *) (r24 + 0x128), &L.sp38, 4) != 0) {
                *(f64 *) (r24 + 0x128) = *(f64 *) &L.sp38;
                *(f64 *) (r24 + 0x130) = *(f64 *) &L.sp40;
                *(s32 *) (r24 + 0x11C) = 0;
                *(s32 *) (r24 + 0x118) = r22;
                if (*(s32 *) (p29 + 0x18) == 3) {
                    *(s32 *) (r24 + 0x120) = 1;
                } else {
                    *(s32 *) (r24 + 0x120) = 0;
                }
                r19 = *(s32 *) &L.sp38;
                r25 = *(s32 *) ((u8 *) &L.sp38 + 4);
            } else {
                if (r17 != 0) {
                    *(s32 *) (r24 + 0x11C) = *(s32 *) (r24 + 0x120)
                        + *(s32 *) (r24 + 0x11C) + 1;
                    *(s32 *) (r24 + 0x120) = 0;
                    *(s32 *) (r24 + 0x118) = 0;
                }
                t1 = *(s32 *) (r24 + 0x120);
                t0 = r22 - *(s32 *) (r24 + 0x118);
                if (t1 > t0) {
                    t0 = t1;
                }
                *(s32 *) (r24 + 0x120) = t0;
                t1 = *(s32 *) (r24 + 0x11C) + t0;
                acc += ((s64) t1 * 0x055D4A80) / (s64) r23;
                acc = acc > 0 ? acc : 0;
            }
            r22 = (s32) (acc >> 32);
        }
    }
    *(s32 *) (p30 + 0x101C) = r25;
    *(s32 *) (p30 + 0x1018) = r19;
    if (!(arg3 & *(u32 *) (p30 + 0x78))) {
        return 0;
    }
    fn_801D30B0(arg0, p29, *(s32 *) (p30 + 0x110));
    r18 = *(s32 *) (p30 + 0x110);
    r17 = fn_801D946C(arg0, 0x34);
    if (r17 == 0) {
        t0 = 0;
        if (acc > 0) {
            if (*(s32 *) (p29 + 0x30) != 0 && *(s8 *) (p29 + 0x57) == 0) {
                if (r18 != 0) {
                    q = arg0 + 0xD90;
                    if (*(s32 *) q != 0) {
                        *(Q8 *) L.A = *(Q8 *) (arg0 + 0xD44);
                        fn_801DA1CC((s32) L.A, (s32) &L.sp8, (s32) &L.sp10);
                        fn_801DA1CC((s32) (q + 4), (s32) &L.spC, (s32) &L.sp10);
                        t1 = L.sp10 * fn_801D946C(arg0, 0x35);
                        if (L.sp8 <= L.spC) {
                            t0 = 1;
                        } else if (L.sp8 >= L.spC + t1) {
                            t0 = 1;
                        } else {
                            t0 = 0;
                        }
                    }
                    if (t0 == 0) {
                        goto skip34;
                    }
                } else {
                    goto skip34;
                }
            }
        }
        fn_801D950C(arg0, 0x34, 1);
        r17 = 1;
    }
skip34:
    if (r17 == 1) {
        fn_801D2E60(arg0, p29, r22, (u32) acc, r18, 0);
    }
    q = arg0 + 0xD64;
    if (*(s32 *) q == 0) {
        *(Q8 *) L.C = *(Q8 *) (arg0 + 0xD44);
        L.C[6] = 0;
        fn_801DA1CC((s32) L.C, (s32) &L.sp2C, (s32) &L.sp30);
        *(Q8 *) (q + 4) = *(Q8 *) L.C;
        *(u32 *) (q + 0x24) = L.sp2C;
        *(u32 *) (q + 0x28) = L.sp30;
        *(u32 *) q = 1;
    }
    d = arg0 + 0xD90;
    q = arg0 + 0xDE8;
    *(Q8 *) L.B = *(Q8 *) (arg0 + 0xD44);
    fn_801DA1CC((s32) L.B, (s32) &L.sp24, (s32) &L.sp28);
    *(Q8 *) (q + 4) = *(Q8 *) L.B;
    *(u32 *) (q + 0x24) = L.sp24 - *(s32 *) (arg0 + 0xD88);
    *(u32 *) (q + 0x28) = L.sp28;
    *(u32 *) q = 1;
    if (*(s32 *) (d + 0x24) <= *(s32 *) (q + 0x24)) {
        *(Q11 *) d = *(Q11 *) q;
    }
    q = arg0 + 0x90C;
    p30 = *(u8 **) (arg0 + 0x1FB8);
    if (*(s32 *) (arg0 + 0x91C) != 0) {
        return 0;
    }
    if (fn_801B546C(p27, &L.sp14) != 0) {
        return fn_801CEB3C((s32) arg0, -0xFFF0EA);
    }
    fn_801B53A4(p27, &L.sp18, &L.sp1C, &L.sp20);
    if (fn_801D946C(arg0, 0x3C) == 0) {
        *(u32 *) (p30 + 0x114) = 0;
    } else {
        r28 = (u32) fn_801CCBF0((void *) arg0, 1);
        if (L.sp20 == -1) {
            L.sp20 = L.sp18;
        }
        if (L.sp20 < (s32) r28) {
            r28 = L.sp20;
        }
        *(u32 *) (p30 + 0x114) = r28;
    }
    t0 = *(s32 *) (arg0 + 0x34C8);
    if (t0 == 0) {
        r24 = 0;
    } else if (*(s32 *) (*(u8 **) (arg0 + 0x1FB8) + 0x88) > 0) {
        r24 = 0;
    } else {
        r24 = t0 + 0xAD0;
    }
    if (r24 != 0) {
        if (*(s32 *) r24 == 0) {
            u32 *t = (u32 *) (r24 + 0x38);
            tmp = (s32) arg1[1] < 0x200 ? arg1[1] : 0x200;
            t[0x80] = tmp;
            fn_801B0C68(arg1[0], t[0x80]);
            if ((u32) (L.sp14 + 0xFFFD0000) == 0xFFFF) {
                *(s32 *) (r24 + 4) = 0;
                *(s32 *) (r24 + 8) = 0;
            } else {
                *(s32 *) (r24 + 4) = L.sp14 * 0x32;
                *(s32 *) (r24 + 8) = 1;
            }
            *(Q11 *) (r24 + 0xC) = *(Q11 *) (arg0 + 0xD64);
            *(s32 *) r24 = 1;
        }
    }
    *(s32 *) q = *(s32 *) p29;
    *(s32 *) (q + 4) = *(s32 *) (p29 + 4);
    *(s32 *) (q + 8) = *(s32 *) (p29 + 8);
    *(s32 *) (q + 0xC) = *(s32 *) (p29 + 0xC);
    *(s32 *) (q + 0x14) = *(s32 *) (p29 + 0x10);
    *(s32 *) (q + 0x10) = L.sp14;
    *(s32 *) (q + 0x20) = L.sp18;
    return fn_801D2754(arg0, q, L.sp14, L.sp18);
}
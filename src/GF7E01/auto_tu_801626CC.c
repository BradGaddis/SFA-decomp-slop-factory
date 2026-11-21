#include "types.h"

typedef struct {
    f32 m[4][4];
} Mtx;

typedef struct {
    u32 time;
    u32 delta;
    u32 p40;
    u32 w44;
    u32 p48;
    u32 p4c;
} Rec;

typedef struct {
    u32 v[4];
} Q4;

typedef struct {
    Rec rec;
    u8 pad[0x40];
} Tail;

typedef struct {
    f32 mtx[16];
    Rec rec;
    u8 pad[0x8];
} Buf5;

extern Mtx lbl_802FA0B0;
extern Mtx lbl_802FA2B0;
extern Mtx lbl_802FA3C0;
extern Mtx lbl_802FA400;
extern Mtx lbl_802FA0F0;
extern Mtx lbl_802FA380;
extern Mtx lbl_802FA1F0;
extern const f32 lbl_8038AC60;
extern const f32 lbl_8038AC64;
extern const f32 lbl_8038AC68;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;
extern u32 lbl_80385938;
extern u32 lbl_80385940;
extern u32 lbl_80385944;
extern u32 lbl_80385948;
extern u32 lbl_8038594C;
extern f32 lbl_803868F0;
extern f32 lbl_803868F4;
extern f32 lbl_80386944;
extern u32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern u8 lbl_80215D18[];

extern void fn_8015CE60(void *, void *, void *);
extern void fn_8015CD34(void);
extern void fn_8015D214(Mtx *);
extern void fn_8015DD34(void);
extern void fn_8015DCC8(void);
extern void fn_8015D25C(Mtx *);
extern void fn_8015CD98(void);
extern void fn_801695A4(void *);
extern s32 fn_8016265C();
extern void fn_8018898C(Mtx *, u32);
extern void fn_80188B60(Mtx *, u32);
extern void fn_8018507C(u32, u32, u32);
extern void fn_80189950(u8, u8, u8);
extern void fn_80189934(void);
extern void *fn_801624D4(void *);
extern void fn_801818A4(void);
extern s32 fn_8017528C(void);
extern u32 fn_801656FC(u32);
extern void fn_80175298(s32);
extern void fn_801884DC(void *, u32);
extern s32 fn_801EFB1C(f32);
extern s32 fn_801651D0(void *, void *, s32, void *, u32, u32);
extern s32 fn_80169C44(void *, s32, void *, u32, void *);
extern s32 fn_80169BE8(void *);
extern void fn_80176A14(void *, s32, s32, f32);
extern s32 fn_80176990(void *, s32, s32);
extern void fn_80176834(void *, s32, s32, f32);
extern void fn_80176B70(void *, s32, s32);
extern void fn_80176BF0(f32);
extern void fn_80181810(u32, u32);
extern void fn_801F75F0(void *, ...);
extern void DCFlushRange(u32, u32);
extern void fn_80166168(u8 *, u8 *, u8 *, u32 *, u32 *);
extern void fn_80182178(s32, u32, u8);
extern void *memcpy(void *, const void *, u32);

void fn_801626CC(u8 *arg0, u32 arg1, f32 farg0) {
    u8 sp08[0x10];
    Rec sp38;
    u8 sp18[0x20];
    f32 sp50[16];
    u8 *p;
    u8 *e;
    u16 cnt;
    u32 t;
    s32 i;
    s32 res;
    u32 hit;
    u32 kind;
    s32 st;
    s32 ld;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f31;

    p = arg0;
    if (*(u8 *) (p + 8) < 4) {
        t = *(u32 *) (p + 0xC);
        if (t != 0) {
            p = (u8 *) t;
        }
    }
    if (lbl_802FA0B0.m[0][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][3] == lbl_8038AC60) {
        res = -1;
    } else {
        fn_8015CE60(&lbl_802FA2B0, &lbl_802FA0B0, &lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(&lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(&lbl_802FA0F0, &lbl_802FA3C0, &lbl_802FA380);
        res = 0;
    }
    if (res != 0) {
        return;
    }
    cnt = *(u16 *) (p + 0xA);
    e = p + 0x20;
    for (i = 0; i < cnt; i++, e += 0x80) {
        f31 = lbl_802FA3C0.m[3][2] +
              ((lbl_802FA3C0.m[2][2] * *(f32 *) (e + 8)) +
               ((lbl_802FA3C0.m[0][2] * *(f32 *) (e + 0)) +
                (lbl_802FA3C0.m[1][2] * *(f32 *) (e + 4))));
        if (lbl_80385938 == 1) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_8038AC60) {
                hit = 1;
                goto hit_done;
            }
        } else if (lbl_80385938 == 2) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_803868F4) {
                hit = 1;
                goto hit_done;
            } else if (f31 + *(f32 *) (e + 0xC) <= lbl_803868F0) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][0] +
                        ((lbl_802FA380.m[2][0] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][0] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][0] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][2] +
                        ((lbl_802FA380.m[2][2] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][2] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][2] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][1] +
                        ((lbl_802FA380.m[2][1] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][1] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][1] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][3] +
                        ((lbl_802FA380.m[2][3] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][3] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][3] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            }
        }
        hit = 0;
    hit_done:
        if (!hit) {
            s32 n = *(u8 *) (e + 0x1B);
            u8 *q = *(u8 **) (e + 0x20);
            u8 *r;
            while (n != 0) {
                switch (*(s32 *) q & 0x0FFFFF00) {
                case 0x200:
                case 0x300:
                case 0x500:
                    r = *(u8 **) (e + 0x1C) + (*(u8 *) (q + 0x19) << 3);
                    *(u16 *) (r + 4) = *(u16 *) (e + 0x64);
                    *(u32 *) r = fn_8017528C();
                    fn_80175298(*(u32 *) r +
                                *(u8 *) (r + 7) *
                                    (*(u16 *) (r + 4) *
                                     (fn_801656FC(*(u8 *) (r + 6) & 0xF) &
                                      0xFFFF)));
                    fn_801818A4();
                    break;
                }
                n--;
                q += 0x20;
            }
            sp38.time = fn_8017528C();
            if (lbl_802FA1F0.m[3][3] != lbl_8038AC60) {
                fn_801884DC(&lbl_802FA1F0, 1);
            } else if ((*(u32 *) (e + 0x10) & 0xF0000000) != 0) {
                memcpy(sp50, lbl_802FA1F0.m, 0x40);
                f2 = sp50[11];
                sp50[11] = f2 -
                           (lbl_8038AC64 * -f2) *
                               (f32) (*(u32 *) (e + 0x10) >> 28);
                fn_801884DC(sp50, 0);
            } else if (arg1 == 2) {
                memcpy(sp50, lbl_802FA1F0.m, 0x40);
                f1 = sp50[11];
                sp50[11] = f1 - lbl_8038AC68 * (lbl_8038AC64 * -f1);
                fn_801884DC(sp50, 0);
            } else {
                fn_801884DC(&lbl_802FA1F0, 0);
            }
            fn_801695A4(e);
            fn_8016265C();
            fn_8018898C(&lbl_802FA3C0, 0);
            fn_80188B60(&lbl_802FA400, 0);
            if (lbl_80386A6C != 0) {
                fn_8018507C(0, 0, 0);
            } else {
                fn_8018507C(1, 3, lbl_8038594C & 0xFF);
            }
            fn_80189950((u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
            fn_80189934();
            if (arg1 == 0 && *(u8 *) (e + 0x19) != 0 && farg0 >= lbl_8038AC6C &&
                fn_801624D4(e) != 0) {
                fn_801818A4();
                sp38.delta = (u32) fn_8017528C() - sp38.time;
                if (!(*(u8 *) (e + 0x7F) != 0 && *(u8 *) (e + 0x18) == 1)) {
                    if (*(u8 *) (e + 0x1B) > 8) {
                        fn_801F75F0(lbl_80215D18);
                        for (;;) {
                        }
                    }
                    *(u8 *) (e + 0x18) = 1;
                    fn_80181810(*(u32 *) (e + 0x78), 0x1000);
                    fn_801651D0(e, sp18, 0, 0, *(u32 *) (e + 0x60),
                                *(u32 *) (e + 0x68));
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp18, 0, 0);
                    *(u16 *) (e + 0x7C) = (u16) fn_80181854();
                    *(u8 *) (e + 0x7F) = 1;
                    DCFlushRange(*(u32 *) (e + 0x78), *(u16 *) (e + 0x7C));
                }
                ld = 3;
                st = 1;
                kind = 0;
                sp38.p40 = *(u32 *) (e + 0x78);
                sp38.w44 = *(u16 *) (e + 0x7C);
                sp38.p48 = *(u32 *) (e + 0x58);
                sp38.p4c = *(u32 *) (e + 0x5C);
            } else {
                *(u8 *) (e + 0x7F) = 0;
                kind = fn_801651D0(e, sp18, arg1, sp08, *(u32 *) (e + 0x60),
                                   *(u32 *) (e + 0x68));
                if (kind != 4) {
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp18, kind,
                                sp08);
                }
                fn_801818A4();
                sp38.delta = (u32) fn_8017528C() - sp38.time;
                sp38.p40 = *(u32 *) (e + 0x58);
                sp38.w44 = *(u32 *) (e + 0x5C);
                sp38.p4c = (u32) fn_80169BE8(&sp38.p48);
                if (sp38.p4c != 0) {
                    ld = 3;
                    st = 5;
                } else {
                    ld = 2;
                    st = 1;
                }
            }
            switch (kind) {
            case 2:
            case 3:
                fn_80176A14(&sp38, ld, st, -f31);
                break;
            case 4:
                break;
            default:
                if (lbl_80386A6C != 0) {
                    fn_80176990(&sp38, ld, st);
                } else switch ((s32) lbl_80386A68) {
                case 0:
                    if ((*(u32 *) (e + 0x10) & 8) != 0) {
                        fn_80176990(&sp38, ld, st);
                    } else {
                        f0 = *(f32 *) (e + 0x4C) * farg0;
                        t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                        if (t < 0xFF ||
                            *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                            fn_80176A14(&sp38, ld, st, -f31);
                        } else {
                            fn_80176834(&sp38, ld, st, -f31);
                        }
                    }
                    break;
                case 1:
                    fn_80176990(&sp38, ld, st);
                    break;
                case 2:
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                    if (t < 0xFF ||
                        *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                        fn_80176B70(&sp38, ld, st);
                    } else {
                        fn_80176834(&sp38, ld, st, lbl_80386944);
                    }
                    break;
                }
                break;
            }
        }
    }
    if (lbl_80386A6C == 0 && lbl_80386A68 == 2) {
        fn_80176BF0(lbl_80386944);
    }
}

void fn_80162F4C(u8 *arg0, u32 arg1, u8 *arg2, u8 *arg3, f32 farg0) {
    u32 sp0c;
    u32 sp08;
    u8 sp10[0x10];
    Rec sp40;
    u8 sp20[0x20];
    f32 sp58[16];
    u8 *p;
    u8 *e;
    u8 *q2;
    u8 *q3;
    u16 cnt;
    u32 t;
    s32 i;
    s32 res;
    u32 hit;
    u32 kind;
    s32 st;
    s32 ld;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f31;

    p = arg0;
    if (*(u8 *) (p + 8) < 4) {
        t = *(u32 *) (p + 0xC);
        if (t != 0) {
            p = (u8 *) t;
        }
    }
    if (lbl_802FA0B0.m[0][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][3] == lbl_8038AC60) {
        res = -1;
    } else {
        fn_8015CE60(&lbl_802FA2B0, &lbl_802FA0B0, &lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(&lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(&lbl_802FA0F0, &lbl_802FA3C0, &lbl_802FA380);
        res = 0;
    }
    if (res != 0) {
        return;
    }
    cnt = *(u16 *) (p + 0xA);
    {
        u8 *a2 = arg2;
        u8 *a3 = arg3;
        q2 = a2;
        q3 = a3;
    }
    e = p + 0x20;
    for (i = 0; i < cnt; i++, e += 0x80) {
        f31 = lbl_802FA3C0.m[3][2] +
              ((lbl_802FA3C0.m[2][2] * *(f32 *) (e + 8)) +
               ((lbl_802FA3C0.m[0][2] * *(f32 *) (e + 0)) +
                (lbl_802FA3C0.m[1][2] * *(f32 *) (e + 4))));
        if (lbl_80385938 == 1) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_8038AC60) {
                hit = 1;
                goto hit_done;
            }
        } else if (lbl_80385938 == 2) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_803868F4) {
                hit = 1;
                goto hit_done;
            } else if (f31 + *(f32 *) (e + 0xC) <= lbl_803868F0) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][0] +
                        ((lbl_802FA380.m[2][0] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][0] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][0] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][2] +
                        ((lbl_802FA380.m[2][2] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][2] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][2] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][1] +
                        ((lbl_802FA380.m[2][1] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][1] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][1] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][3] +
                        ((lbl_802FA380.m[2][3] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][3] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][3] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            }
        }
        hit = 0;
    hit_done:
        if (!hit) {
            s32 n;
            u8 *q;
            u8 *r;

            fn_80166168(e, q2, q3, &sp0c, &sp08);
            q2 += (*(u16 *) (e + 0x64) * *(u8 *) (e + 0x67)) << 2;
            if (*(u16 *) (e + 0x6C) != 0) {
                q3 += (*(u16 *) (e + 0x6C) * *(u8 *) (e + 0x6F)) << 2;
            }
            n = *(u8 *) (e + 0x1B);
            q = *(u8 **) (e + 0x20);
            while (n != 0) {
                switch (*(s32 *) q & 0x0FFFFF00) {
                case 0x200:
                case 0x300:
                case 0x500:
                    r = *(u8 **) (e + 0x1C) + (*(u8 *) (q + 0x19) << 3);
                    *(u16 *) (r + 4) = *(u16 *) (e + 0x64);
                    *(u32 *) r = fn_8017528C();
                    fn_80175298(*(u32 *) r +
                                *(u8 *) (r + 7) *
                                    (*(u16 *) (r + 4) *
                                     (fn_801656FC(*(u8 *) (r + 6) & 0xF) &
                                      0xFFFF)));
                    fn_801818A4();
                    break;
                }
                n--;
                q += 0x20;
            }
            sp40.time = fn_8017528C();
            fn_80189934();
            if (lbl_802FA1F0.m[3][3] != lbl_8038AC60) {
                fn_801884DC(&lbl_802FA1F0, 1);
            } else if ((*(u32 *) (e + 0x10) & 0xF0000000) != 0) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f2 = sp58[11];
                sp58[11] = f2 -
                           (lbl_8038AC64 * -f2) *
                               (f32) (*(u32 *) (e + 0x10) >> 28);
                fn_801884DC(sp58, 0);
            } else if (arg1 == 2) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f1 = sp58[11];
                sp58[11] = f1 - lbl_8038AC68 * (lbl_8038AC64 * -f1);
                fn_801884DC(sp58, 0);
            } else {
                fn_801884DC(&lbl_802FA1F0, 0);
            }
            fn_801695A4(e);
            fn_8016265C();
            fn_8018898C(&lbl_802FA3C0, 0);
            fn_80188B60(&lbl_802FA400, 0);
            if (lbl_80386A6C != 0) {
                fn_8018507C(0, 0, 0);
            } else {
                fn_8018507C(1, 3, lbl_8038594C & 0xFF);
            }
            fn_80189950((u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
            if (arg1 == 0 && *(u8 *) (e + 0x19) != 0 && farg0 >= lbl_8038AC6C &&
                fn_801624D4(e) != 0) {
                fn_80182178(9, sp0c,
                            (u8) (*(u8 *) (e + 0x67) *
                                  fn_801656FC(*(u8 *) (e + 0x66) & 0xF)));
                if (*(u16 *) (e + 0x6C) != 0) {
                    fn_80182178(0xA, sp08,
                                (u8) (*(u8 *) (e + 0x6F) *
                                      fn_801656FC(*(u8 *) (e + 0x6E) & 0xF)));
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                if (!(*(u8 *) (e + 0x7F) != 0 && *(u8 *) (e + 0x18) == 2)) {
                    if (*(u8 *) (e + 0x1B) > 8) {
                        fn_801F75F0(lbl_80215D18);
                        for (;;) {
                        }
                    }
                    *(u8 *) (e + 0x18) = 2;
                    fn_80181810(*(u32 *) (e + 0x78), 0x1000);
                    fn_801651D0(e, sp20, 0, 0, 0, 0);
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, 0, 0);
                    *(u16 *) (e + 0x7C) = (u16) fn_80181854();
                    *(u8 *) (e + 0x7F) = 1;
                    DCFlushRange(*(u32 *) (e + 0x78), *(u16 *) (e + 0x7C));
                }
                ld = 3;
                kind = 0;
                st = 1;
                sp40.p40 = *(u32 *) (e + 0x78);
                sp40.w44 = *(u16 *) (e + 0x7C);
                sp40.p48 = *(u32 *) (e + 0x58);
                sp40.p4c = *(u32 *) (e + 0x5C);
            } else {
                *(u8 *) (e + 0x7F) = 0;
                kind = fn_801651D0(e, sp20, arg1, sp10, sp0c, sp08);
                if (kind != 4) {
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, kind,
                                sp10);
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                sp40.p40 = *(u32 *) (e + 0x58);
                sp40.w44 = *(u32 *) (e + 0x5C);
                sp40.p4c = (u32) fn_80169BE8(&sp40.p48);
                if (sp40.p4c != 0) {
                    ld = 3;
                    st = 5;
                } else {
                    ld = 2;
                    st = 1;
                }
            }
            switch (kind) {
            case 2:
            case 3:
                fn_80176A14(&sp40, ld, st, -f31);
                break;
            case 4:
                break;
            default:
                if (lbl_80386A6C != 0) {
                    fn_80176990(&sp40, ld, st);
                } else switch ((s32) lbl_80386A68) {
                case 0:
                    if ((*(u32 *) (e + 0x10) & 8) != 0) {
                        fn_80176990(&sp40, ld, st);
                    } else {
                        f0 = *(f32 *) (e + 0x4C) * farg0;
                        t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                        if (t < 0xFF ||
                            *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                            fn_80176A14(&sp40, ld, st, -f31);
                        } else {
                            fn_80176834(&sp40, ld, st, -f31);
                        }
                    }
                    break;
                case 1:
                    fn_80176990(&sp40, ld, st);
                    break;
                case 2:
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                    if (t < 0xFF ||
                        *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                        fn_80176B70(&sp40, ld, st);
                    } else {
                        fn_80176834(&sp40, ld, st, lbl_80386944);
                    }
                    break;
                }
                break;
            }
        }
    }
    if (lbl_80386A6C == 0 && lbl_80386A68 == 2) {
        fn_80176BF0(lbl_80386944);
    }
}

void fn_80163878(u8 *arg0, u8 *arg1, u32 arg2, f32 farg0, f32 farg1) {
    u32 sp0c;
    u32 sp08;
    u8 sp10[0x10];
    Rec sp40;
    u8 sp20[0x20];
    f32 sp58[16];
    u8 *p;
    u8 *e;
    u8 *q2;
    u16 cnt;
    u32 t;
    s32 i;
    s32 res;
    u32 hit;
    u32 kind;
    s32 st;
    s32 ld;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f31;

    p = arg0;
    if (*(u8 *) (p + 8) < 4) {
        t = *(u32 *) (p + 0xC);
        if (t != 0) {
            p = (u8 *) t;
        }
    }
    if (lbl_802FA0B0.m[0][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][3] == lbl_8038AC60) {
        res = -1;
    } else {
        fn_8015CE60(&lbl_802FA2B0, &lbl_802FA0B0, &lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(&lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(&lbl_802FA0F0, &lbl_802FA3C0, &lbl_802FA380);
        res = 0;
    }
    if (res != 0) {
        return;
    }
    cnt = *(u16 *) (p + 0xA);
    e = p + 0x20;
    q2 = arg1 + 0x20;
    for (i = 0; i < cnt; i++, e += 0x80, q2 += 0x80) {
        f31 = lbl_802FA3C0.m[3][2] +
              ((lbl_802FA3C0.m[2][2] * *(f32 *) (e + 8)) +
               ((lbl_802FA3C0.m[0][2] * *(f32 *) (e + 0)) +
                (lbl_802FA3C0.m[1][2] * *(f32 *) (e + 4))));
        if (lbl_80385938 == 1) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_8038AC60) {
                hit = 1;
                goto hit_done;
            }
        } else if (lbl_80385938 == 2) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_803868F4) {
                hit = 1;
                goto hit_done;
            } else if (f31 + *(f32 *) (e + 0xC) <= lbl_803868F0) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][0] +
                        ((lbl_802FA380.m[2][0] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][0] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][0] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][2] +
                        ((lbl_802FA380.m[2][2] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][2] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][2] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][1] +
                        ((lbl_802FA380.m[2][1] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][1] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][1] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][3] +
                        ((lbl_802FA380.m[2][3] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][3] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][3] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            }
        }
        hit = 0;
    hit_done:
        if (!hit) {
            s32 n;
            u8 *q;
            u8 *r;

            fn_80165798(e, q2, &sp0c, &sp08, farg0);
            n = *(u8 *) (e + 0x1B);
            q = *(u8 **) (e + 0x20);
            while (n != 0) {
                switch (*(s32 *) q & 0x0FFFFF00) {
                case 0x200:
                case 0x300:
                case 0x500:
                    r = *(u8 **) (e + 0x1C) + (*(u8 *) (q + 0x19) << 3);
                    *(u16 *) (r + 4) = *(u16 *) (e + 0x64);
                    *(u32 *) r = fn_8017528C();
                    fn_80175298(*(u32 *) r +
                                *(u8 *) (r + 7) *
                                    (*(u16 *) (r + 4) *
                                     (fn_801656FC(*(u8 *) (r + 6) & 0xF) &
                                      0xFFFF)));
                    fn_801818A4();
                    break;
                }
                n--;
                q += 0x20;
            }
            sp40.time = fn_8017528C();
            fn_80189934();
            if (lbl_802FA1F0.m[3][3] != lbl_8038AC60) {
                fn_801884DC(&lbl_802FA1F0, 1);
            } else if ((*(u32 *) (e + 0x10) & 0xF0000000) != 0) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f2 = sp58[11];
                sp58[11] = f2 -
                           (lbl_8038AC64 * -f2) *
                               (f32) (*(u32 *) (e + 0x10) >> 28);
                fn_801884DC(sp58, 0);
            } else if (arg2 == 2) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f1 = sp58[11];
                sp58[11] = f1 - lbl_8038AC68 * (lbl_8038AC64 * -f1);
                fn_801884DC(sp58, 0);
            } else {
                fn_801884DC(&lbl_802FA1F0, 0);
            }
            fn_801695A4(e);
            fn_8016265C();
            fn_8018898C(&lbl_802FA3C0, 0);
            fn_80188B60(&lbl_802FA400, 0);
            if (lbl_80386A6C != 0) {
                fn_8018507C(0, 0, 0);
            } else {
                fn_8018507C(1, 3, lbl_8038594C & 0xFF);
            }
            fn_80189950((u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
            if (arg2 == 0 && *(u8 *) (e + 0x19) != 0 && farg0 >= lbl_8038AC6C &&
                fn_801624D4(e) != 0) {
                fn_80182178(9, sp0c,
                            (u8) (*(u8 *) (e + 0x67) *
                                  fn_801656FC(*(u8 *) (e + 0x66) & 0xF)));
                if (*(u16 *) (e + 0x6C) != 0) {
                    fn_80182178(0xA, sp08,
                                (u8) (*(u8 *) (e + 0x6F) *
                                      fn_801656FC(*(u8 *) (e + 0x6E) & 0xF)));
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                if (!(*(u8 *) (e + 0x7F) != 0 && *(u8 *) (e + 0x18) == 2)) {
                    if (*(u8 *) (e + 0x1B) > 8) {
                        fn_801F75F0(lbl_80215D18);
                        for (;;) {
                        }
                    }
                    *(u8 *) (e + 0x18) = 2;
                    fn_80181810(*(u32 *) (e + 0x78), 0x1000);
                    fn_801651D0(e, sp20, 0, 0, 0, 0);
                    f0 = *(f32 *) (e + 0x4C) * farg1;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, 0, 0);
                    *(u16 *) (e + 0x7C) = (u16) fn_80181854();
                    *(u8 *) (e + 0x7F) = 1;
                    DCFlushRange(*(u32 *) (e + 0x78), *(u16 *) (e + 0x7C));
                }
                ld = 3;
                kind = 0;
                st = 1;
                sp40.p40 = *(u32 *) (e + 0x78);
                sp40.w44 = *(u16 *) (e + 0x7C);
                sp40.p48 = *(u32 *) (e + 0x58);
                sp40.p4c = *(u32 *) (e + 0x5C);
            } else {
                *(u8 *) (e + 0x7F) = 0;
                kind = fn_801651D0(e, sp20, arg2, sp10, sp0c, sp08);
                if (kind != 4) {
                    f0 = *(f32 *) (e + 0x4C) * farg1;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, kind,
                                sp10);
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                sp40.p40 = *(u32 *) (e + 0x58);
                sp40.w44 = *(u32 *) (e + 0x5C);
                sp40.p4c = (u32) fn_80169BE8(&sp40.p48);
                if (sp40.p4c != 0) {
                    ld = 3;
                    st = 5;
                } else {
                    ld = 2;
                    st = 1;
                }
            }
            switch (kind) {
            case 2:
            case 3:
                fn_80176A14(&sp40, ld, st, -f31);
                break;
            case 4:
                break;
            default:
                if (lbl_80386A6C != 0) {
                    fn_80176990(&sp40, ld, st);
                } else switch ((s32) lbl_80386A68) {
                case 0:
                    if ((*(u32 *) (e + 0x10) & 8) != 0) {
                        fn_80176990(&sp40, ld, st);
                    } else {
                        f0 = *(f32 *) (e + 0x4C) * farg1;
                        t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                        if (t < 0xFF ||
                            *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                            fn_80176A14(&sp40, ld, st, -f31);
                        } else {
                            fn_80176834(&sp40, ld, st, -f31);
                        }
                    }
                    break;
                case 1:
                    fn_80176990(&sp40, ld, st);
                    break;
                case 2:
                    f0 = *(f32 *) (e + 0x4C) * farg1;
                    t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                    if (t < 0xFF ||
                        *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                        fn_80176B70(&sp40, ld, st);
                    } else {
                        fn_80176834(&sp40, ld, st, lbl_80386944);
                    }
                    break;
                }
                break;
            }
        }
    }
    if (lbl_80386A6C == 0 && lbl_80386A68 == 2) {
        fn_80176BF0(lbl_80386944);
    }
}

void fn_80164184(u8 *arg0, u32 arg1, u32 *arg2, u32 arg3, u32 arg4,
                 u8 *arg5, u8 *arg6, f32 farg0) {
    u32 sp0c;
    u32 sp08;
    u8 sp10[0x10];
    Rec sp40;
    u8 sp20[0x20];
    f32 sp58[16];
    u8 *p;
    u8 *e;
    u32 *q2;
    u8 *q3;
    u8 *q4;
    s32 k;
    u16 cnt;
    u32 t;
    s32 i;
    s32 res;
    u32 hit;
    u32 kind;
    s32 st;
    s32 ld;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f31;

    p = arg0;
    if (*(u8 *) (p + 8) < 4) {
        return;
    }
    if (lbl_802FA0B0.m[0][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][3] == lbl_8038AC60) {
        res = -1;
    } else {
        fn_8015CE60(&lbl_802FA2B0, &lbl_802FA0B0, &lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(&lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(&lbl_802FA0F0, &lbl_802FA3C0, &lbl_802FA380);
        res = 0;
    }
    if (res != 0) {
        return;
    }
    cnt = *(u16 *) (p + 0xA);
    {
        u32 *a2 = (u32 *)((u8 *)arg2);
        u8 *a5 = arg5;
        u8 *a6 = arg6;
        q2 = a2;
        q3 = a5;
        q4 = a6;
    }
    e = p + 0x20;
    for (i = 0; i < cnt; i++, e += 0x80) {
        f31 = lbl_802FA3C0.m[3][2] +
              ((lbl_802FA3C0.m[2][2] * *(f32 *) (e + 8)) +
               ((lbl_802FA3C0.m[0][2] * *(f32 *) (e + 0)) +
                (lbl_802FA3C0.m[1][2] * *(f32 *) (e + 4))));
        if (lbl_80385938 == 1) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_8038AC60) {
                hit = 1;
                goto hit_done;
            }
        } else if (lbl_80385938 == 2) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_803868F4) {
                hit = 1;
                goto hit_done;
            } else if (f31 + *(f32 *) (e + 0xC) <= lbl_803868F0) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][0] +
                        ((lbl_802FA380.m[2][0] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][0] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][0] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][2] +
                        ((lbl_802FA380.m[2][2] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][2] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][2] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][1] +
                        ((lbl_802FA380.m[2][1] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][1] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][1] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][3] +
                        ((lbl_802FA380.m[2][3] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][3] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][3] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            }
        }
        hit = 0;
    hit_done:
        if (!hit) {
            s32 n;
            u8 *q;
            u8 *r;

            fn_801658B0(e, arg1, q2, arg3, &sp0c, &sp08, q3, q4);
            for (k = 0; k < arg1; k++) {
                q2[k] += 0x80;
            }
            if (q3 != 0) {
                q3 += (*(u16 *) (e + 0x64) * *(u8 *) (e + 0x67)) << 2;
                if (*(u16 *) (e + 0x6C) != 0) {
                    q4 += (*(u16 *) (e + 0x6C) * *(u8 *) (e + 0x6F)) << 2;
                }
            }
            n = *(u8 *) (e + 0x1B);
            q = *(u8 **) (e + 0x20);
            while (n != 0) {
                switch (*(s32 *) q & 0x0FFFFF00) {
                case 0x200:
                case 0x300:
                case 0x500:
                    r = *(u8 **) (e + 0x1C) + (*(u8 *) (q + 0x19) << 3);
                    *(u16 *) (r + 4) = *(u16 *) (e + 0x64);
                    *(u32 *) r = fn_8017528C();
                    fn_80175298(*(u32 *) r +
                                *(u8 *) (r + 7) *
                                    (*(u16 *) (r + 4) *
                                     (fn_801656FC(*(u8 *) (r + 6) & 0xF) &
                                      0xFFFF)));
                    fn_801818A4();
                    break;
                }
                n--;
                q += 0x20;
            }
            sp40.time = fn_8017528C();
            fn_80189934();
            if (lbl_802FA1F0.m[3][3] != lbl_8038AC60) {
                fn_801884DC(&lbl_802FA1F0, 1);
            } else if ((*(u32 *) (e + 0x10) & 0xF0000000) != 0) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f2 = sp58[11];
                sp58[11] = f2 -
                           (lbl_8038AC64 * -f2) *
                               (f32) (*(u32 *) (e + 0x10) >> 28);
                fn_801884DC(sp58, 0);
            } else if (arg4 == 2) {
                memcpy(sp58, lbl_802FA1F0.m, 0x40);
                f1 = sp58[11];
                sp58[11] = f1 - lbl_8038AC68 * (lbl_8038AC64 * -f1);
                fn_801884DC(sp58, 0);
            } else {
                fn_801884DC(&lbl_802FA1F0, 0);
            }
            fn_801695A4(e);
            fn_8016265C();
            fn_8018898C(&lbl_802FA3C0, 0);
            fn_80188B60(&lbl_802FA400, 0);
            if (lbl_80386A6C != 0) {
                fn_8018507C(0, 0, 0);
            } else {
                fn_8018507C(1, 3, lbl_8038594C & 0xFF);
            }
            fn_80189950((u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
            if (arg4 == 0 && *(u8 *) (e + 0x19) != 0 && farg0 >= lbl_8038AC6C &&
                fn_801624D4(e) != 0) {
                fn_80182178(9, sp0c,
                            (u8) (*(u8 *) (e + 0x67) *
                                  fn_801656FC(*(u8 *) (e + 0x66) & 0xF)));
                if (*(u16 *) (e + 0x6C) != 0) {
                    fn_80182178(0xA, sp08,
                                (u8) (*(u8 *) (e + 0x6F) *
                                      fn_801656FC(*(u8 *) (e + 0x6E) & 0xF)));
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                if (!(*(u8 *) (e + 0x7F) != 0 && *(u8 *) (e + 0x18) == 1)) {
                    *(u8 *) (e + 0x18) = 3;
                    fn_80181810(*(u32 *) (e + 0x78), 0x1000);
                    fn_801651D0(e, sp20, 0, 0, 0, 0);
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, 0, 0);
                    *(u16 *) (e + 0x7C) = (u16) fn_80181854();
                    *(u8 *) (e + 0x7F) = 1;
                    DCFlushRange(*(u32 *) (e + 0x78), *(u16 *) (e + 0x7C));
                }
                ld = 3;
                kind = 0;
                st = 1;
                sp40.p40 = *(u32 *) (e + 0x78);
                sp40.w44 = *(u16 *) (e + 0x7C);
                sp40.p48 = *(u32 *) (e + 0x58);
                sp40.p4c = *(u32 *) (e + 0x5C);
            } else {
                *(u8 *) (e + 0x7F) = 0;
                kind = fn_801651D0(e, sp20, arg4, sp10, sp0c, sp08);
                if (kind != 4) {
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    fn_80169C44(e, fn_801EFB1C(lbl_8038AC70 * f0), sp20, kind,
                                sp10);
                }
                fn_801818A4();
                sp40.delta = (u32) fn_8017528C() - sp40.time;
                sp40.p40 = *(u32 *) (e + 0x58);
                sp40.w44 = *(u32 *) (e + 0x5C);
                sp40.p4c = (u32) fn_80169BE8(&sp40.p48);
                if (sp40.p4c != 0) {
                    ld = 3;
                    st = 5;
                } else {
                    ld = 2;
                    st = 1;
                }
            }
            switch (kind) {
            case 2:
            case 3:
                fn_80176A14(&sp40, ld, st, -f31);
                break;
            case 4:
                break;
            default:
                if (lbl_80386A6C != 0) {
                    fn_80176990(&sp40, ld, st);
                } else switch ((s32) lbl_80386A68) {
                case 0:
                    if ((*(u32 *) (e + 0x10) & 8) != 0) {
                        fn_80176990(&sp40, ld, st);
                    } else {
                        f0 = *(f32 *) (e + 0x4C) * farg0;
                        t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                        if (t < 0xFF ||
                            *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                            fn_80176A14(&sp40, ld, st, -f31);
                        } else {
                            fn_80176834(&sp40, ld, st, -f31);
                        }
                    }
                    break;
                case 1:
                    fn_80176990(&sp40, ld, st);
                    break;
                case 2:
                    f0 = *(f32 *) (e + 0x4C) * farg0;
                    t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                    if (t < 0xFF ||
                        *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                        fn_80176B70(&sp40, ld, st);
                    } else {
                        fn_80176834(&sp40, ld, st, lbl_80386944);
                    }
                    break;
                }
                break;
            }
        }
    }
    if (lbl_80386A6C == 0 && lbl_80386A68 == 2) {
        fn_80176BF0(lbl_80386944);
    }
}

void fn_80164B70(u8 *arg0, u32 *arg1) {
    u8 sp08[0x10];
    f32 sp18[16];
    struct { Rec rec; u8 pad[0x10]; } sp58;
    u8 *p;
    u8 *e;
    u16 cnt;
    u32 t;
    s32 i;
    s32 n;
    s32 res;
    u32 hit;
    f32 f0;
    f32 f31;

    p = arg0;
    if (*(u8 *) (p + 8) < 4) {
        t = *(u32 *) (p + 0xC);
        if (t != 0) {
            p = (u8 *) t;
        }
    }
    if (lbl_802FA0B0.m[0][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[0][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[1][3] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][0] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][1] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][2] == lbl_8038AC60 &&
        lbl_802FA0B0.m[2][3] == lbl_8038AC60) {
        res = -1;
    } else {
        fn_8015CE60(&lbl_802FA2B0, &lbl_802FA0B0, &lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(&lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(&lbl_802FA0F0, &lbl_802FA3C0, &lbl_802FA380);
        res = 0;
    }
    if (res != 0) {
        return;
    }
    cnt = *(u16 *) (p + 0xA);
    e = p + 0x20;
    for (i = 0; i < cnt; i++, e += 0x80) {
        f31 = lbl_802FA3C0.m[3][2] +
              ((lbl_802FA3C0.m[2][2] * *(f32 *) (e + 8)) +
               ((lbl_802FA3C0.m[0][2] * *(f32 *) (e + 0)) +
                (lbl_802FA3C0.m[1][2] * *(f32 *) (e + 4))));
        if (lbl_80385938 == 1) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_8038AC60) {
                hit = 1;
                goto hit_done;
            }
        } else if (lbl_80385938 == 2) {
            if (f31 - *(f32 *) (e + 0xC) >= lbl_803868F4) {
                hit = 1;
                goto hit_done;
            } else if (f31 + *(f32 *) (e + 0xC) <= lbl_803868F0) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][0] +
                        ((lbl_802FA380.m[2][0] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][0] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][0] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][2] +
                        ((lbl_802FA380.m[2][2] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][2] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][2] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][1] +
                        ((lbl_802FA380.m[2][1] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][1] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][1] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            } else if ((lbl_802FA380.m[3][3] +
                        ((lbl_802FA380.m[2][3] * *(f32 *) (e + 8)) +
                         ((lbl_802FA380.m[0][3] * *(f32 *) (e + 0)) +
                          (lbl_802FA380.m[1][3] * *(f32 *) (e + 4))))) >=
                       *(f32 *) (e + 0xC)) {
                hit = 1;
                goto hit_done;
            }
        }
        hit = 0;
    hit_done:
        if (!hit) {
            u8 *q;
            u8 *r2;

            n = *(u8 *) (e + 0x1B);
            q = *(u8 **) (e + 0x20);
            while (n != 0) {
                switch (*(s32 *) q & 0x0FFFFF00) {
                case 0x200:
                case 0x300:
                case 0x500:
                    r2 = *(u8 **) (e + 0x1C) + (*(u8 *) (q + 0x19) << 3);
                    *(u16 *) (r2 + 4) = *(u16 *) (e + 0x64);
                    *(u32 *) r2 = fn_8017528C();
                    fn_80175298(*(u32 *) r2 +
                                *(u8 *) (r2 + 7) *
                                    (*(u16 *) (r2 + 4) *
                                     (fn_801656FC(*(u8 *) (r2 + 6) & 0xF) &
                                      0xFFFF)));
                    fn_801818A4();
                    break;
                }
                n--;
                q += 0x20;
            }
            sp58.rec.time = fn_8017528C();
            if (lbl_802FA1F0.m[3][3] != lbl_8038AC60) {
                fn_801884DC(&lbl_802FA1F0, 1);
            } else if ((*(u32 *) (e + 0x10) & 0xF0000000) != 0) {
                memcpy(sp18, lbl_802FA1F0.m, 0x40);
                f0 = sp18[11];
                sp18[11] = f0 -
                           (lbl_8038AC64 * -f0) *
                               (f32) (*(u32 *) (e + 0x10) >> 28);
                fn_801884DC(sp18, 0);
            } else {
                fn_801884DC(&lbl_802FA1F0, 0);
            }
            fn_8018898C(&lbl_802FA3C0, 0);
            fn_80188B60(&lbl_802FA400, 0);
            if (lbl_80386A6C != 0) {
                fn_8018507C(0, 0, 0);
            } else {
                fn_8018507C(1, 3, lbl_8038594C & 0xFF);
            }
            fn_80189950((u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
            fn_801651D0(e, 0, -1, 0, *(u32 *) (e + 0x60), *(u32 *) (e + 0x68));
            *(Q4 *) sp08 = *(Q4 *) arg1;
            fn_8016EBDC(sp08);
            fn_801818A4();
            sp58.rec.delta = (u32) fn_8017528C() - sp58.rec.time;
            sp58.rec.p40 = *(u32 *) (e + 0x58);
            sp58.rec.w44 = *(u32 *) (e + 0x5C);
            if (lbl_80386A6C != 0) {
                fn_80176990(&sp58.rec, 2, 1);
            } else switch ((s32) lbl_80386A68) {
            case 0:
                if ((*(u32 *) (e + 0x10) & 8) != 0) {
                    fn_80176990(&sp58.rec, 2, 1);
                } else {
                    f0 = *(f32 *) (e + 0x4C) * lbl_8038AC6C;
                    t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                    if (t < 0xFF ||
                        *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                        fn_80176A14(&sp58.rec, 2, 1, -f31);
                    } else {
                        fn_80176834(&sp58.rec, 2, 1, -f31);
                    }
                }
                break;
            case 1:
                fn_80176990(&sp58.rec, 2, 1);
                break;
            case 2:
                f0 = *(f32 *) (e + 0x4C) * lbl_8038AC6C;
                t = (u32) fn_801EFB1C(lbl_8038AC70 * f0);
                if (t < 0xFF ||
                    *(u8 *) (*(u32 *) (e + 0x20) + 0x1E) <= 0xF) {
                    fn_80176B70(&sp58.rec, 2, 1);
                } else {
                    fn_80176834(&sp58.rec, 2, 1, lbl_80386944);
                }
                break;
            }
        }
    }
}
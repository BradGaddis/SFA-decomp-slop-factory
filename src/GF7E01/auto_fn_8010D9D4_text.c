#include "types.h"

typedef struct {
    s32 state;      /* 0x00 */
    u8 pad04[0xC];
    f32 x;          /* 0x10 */
    f32 y;          /* 0x14 */
    f32 z;          /* 0x18 */
    f32 w;          /* 0x1C */
    u32 extra;      /* 0x20 */
    u8 pad24[0xC];
} Ent;

typedef struct {
    u8 pad000[0x13D];
    u8 unk13D;      /* 0x13D */
    u8 pad13E[0x1];
    u8 unk13F;      /* 0x13F */
} Glob;

extern u8 lbl_802DCC50[];
extern Glob lbl_802A2B60;

extern const f32 lbl_8038A290;
extern const f32 lbl_8038A294;
extern const f32 lbl_8038A298;
extern const f32 lbl_8038A29C;
extern const f32 lbl_8038A2A0;
extern const f32 lbl_8038A2A4;
extern const f32 lbl_8038A2A8;
extern const f32 lbl_8038A2AC;
extern const f32 lbl_8038A2B0;
extern const f32 lbl_8038A2B4;
extern const f32 lbl_8038A2B8;
extern const f32 lbl_8038A2BC;
extern const f32 lbl_8038A2C0;
extern const f32 lbl_8038A2C4;

void fn_8015D1C4(void);
void fn_8015EB54(f32 *, f32 *);
void fn_8002045C(f32 *, void *);
void fn_8016F89C(void *);
void fn_800FADE0(void *, s32, u32, f32, f32, f32, f32, f32);
void fn_800FB3A0(void *, s32, s32, f32, f32, f32);

void fn_8010D9D4(u8 *arg0) {
    f32 v3[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 v1[4] __attribute__((aligned(16)));
    f32 v0[4] __attribute__((aligned(16)));
    f32 f0;
    f32 min;
    s32 i;
    Ent *e;
    u8 *base;

    base = lbl_802DCC50;
    e = (Ent *)(base + 0x560);
    for (i = 0; i < 8; i++, e++) {
        if (e->state != 0) {
            fn_8015D1C4();
            fn_8015EB54(v3, &e->x);
            if (!(v3[0] > lbl_8038A290)) goto reset1;
            if (!(v3[0] < lbl_8038A2A8)) goto reset1;
            if (!(v3[1] > lbl_8038A290)) goto reset1;
            if (!(v3[1] < lbl_8038A2AC)) goto reset1;
            if (!(v3[2] >= lbl_8038A290)) goto reset1;
            min = e->w;
            if (!(min > lbl_8038A290)) goto reset1;
            min = min <= lbl_8038A2B0 ? min : lbl_8038A2B0;
            fn_800FADE0(arg0 + 0xE0, 8, 0x100037EB, v3[0], v3[1],
                        lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
            *(f32 *)(arg0 + 0x11C) = min;
            fn_8016F89C(arg0 + 0xE0);
            if (e->state > 9) {
                f0 = lbl_8038A2A4;
            } else {
                f0 = lbl_8038A290;
            }
            fn_800FADE0(arg0 + 0x130, 2, 0x100037EB,
                        v3[0] + f0, v3[1],
                        lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
            *(f32 *)(arg0 + 0x16C) = min;
            fn_800FB3A0(arg0 + 0x130, e->state, 2, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            goto next1;
reset1:
            e->x = lbl_8038A290;
            e->y = lbl_8038A290;
            e->z = lbl_8038A290;
            e->state = 0;
            e->w = lbl_8038A290;
        }
next1:;
    }

    if (lbl_802A2B60.unk13D == 0 && lbl_802A2B60.unk13F != 1) {
        e = (Ent *)(base + 0x260);
        for (i = 0; i < 8; i++, e++) {
            if (e->state != 0) {
                fn_8015D1C4();
                fn_8015EB54(v2, &e->x);
                if (!(v2[0] > lbl_8038A290)) goto reset2;
                if (!(v2[0] < lbl_8038A2A8)) goto reset2;
                if (!(v2[1] > lbl_8038A290)) goto reset2;
                if (!(v2[1] < lbl_8038A2AC)) goto reset2;
                if (!(v2[2] >= lbl_8038A290)) goto reset2;
                min = e->w;
                if (!(min > lbl_8038A290)) goto reset2;
                min = min <= lbl_8038A2B0 ? min : lbl_8038A2B0;
                fn_800FADE0(arg0 + 0x40, 4, 0x100037EC, v2[0], v2[1],
                            lbl_8038A2B4, lbl_8038A29C, lbl_8038A29C);
                *(f32 *)(arg0 + 0x7C) = min;
                fn_8016F89C(arg0 + 0x40);
                if (e->state > 9) {
                    f0 = lbl_8038A2A4;
                } else {
                    f0 = lbl_8038A290;
                }
                fn_800FADE0(arg0 + 0xE0, 6, 0x100037EB,
                            (lbl_8038A2B8 + v2[0]) - f0, v2[1],
                            lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
                *(f32 *)(arg0 + 0x11C) = min;
                fn_8016F89C(arg0 + 0xE0);
                fn_800FADE0(arg0 + 0x130, 0, 0x100037EB,
                            v2[0] - lbl_8038A2A0, v2[1] - lbl_8038A2BC,
                            lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                *(f32 *)(arg0 + 0x16C) = min;
                fn_800FB3A0(arg0 + 0x130, e->state, 3, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
                fn_800FADE0(arg0 + 0x130, 0, 0x100037EB,
                            lbl_8038A2B8 + v2[0], v2[1],
                            lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                *(f32 *)(arg0 + 0x16C) = min;
                fn_800FB3A0(arg0 + 0x130, e->extra, 2, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
                goto next2;
reset2:
                e->x = lbl_8038A290;
                e->y = lbl_8038A290;
                e->z = lbl_8038A290;
                e->state = 0;
                e->w = lbl_8038A290;
                e->extra = 0;
            }
next2:;
        }
        return;
    }

    e = (Ent *)(base + 0x260);
    for (i = 0; i < 8; i++, e++) {
        if (e->state != 0) {
            fn_8002045C(v1, &e->x);
            if (!(v1[0] > lbl_8038A290)) goto reset3;
            if (!(v1[0] < lbl_8038A2A8)) goto reset3;
            if (!(v1[1] > lbl_8038A290)) goto reset3;
            if (!(v1[1] < lbl_8038A2AC)) goto reset3;
            if (!(v1[2] >= lbl_8038A290)) goto reset3;
            min = e->w;
            min = min <= lbl_8038A2B0 ? min : lbl_8038A2B0;
            fn_800FADE0(arg0 + 0x40, 5, 0x10003147,
                        v1[0], v1[1] - lbl_8038A2C0,
                        lbl_8038A2B4, lbl_8038A294, lbl_8038A298);
            *(f32 *)(arg0 + 0x7C) = min;
            fn_8016F89C(arg0 + 0x40);
            fn_800FADE0(arg0 + 0xE0, 6, 0x100037EB,
                        lbl_8038A2C4 + v1[0], v1[1] - lbl_8038A2C0,
                        lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
            *(f32 *)(arg0 + 0x11C) = min;
            fn_8016F89C(arg0 + 0xE0);
            if (e->state > 9) {
                f0 = lbl_8038A2A4;
            } else {
                f0 = lbl_8038A290;
            }
            fn_800FADE0(arg0 + 0x130, 0, 0x100037EB,
                        lbl_8038A2C4 + (v1[0] + f0),
                        v1[1] - lbl_8038A2C0,
                        lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
            *(f32 *)(arg0 + 0x16C) = min;
            fn_800FB3A0(arg0 + 0x130, e->state, 2, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            goto next3;
reset3:
            e->x = lbl_8038A290;
            e->y = lbl_8038A290;
            e->z = lbl_8038A290;
            e->state = 0;
        }
next3:;
    }

    e = (Ent *)(base + 0x3E0);
    for (i = 0; i < 8; i++, e++) {
        if (e->state != 0) {
            fn_8015D1C4();
            fn_8015EB54(v0, &e->x);
            if (!(v0[0] > lbl_8038A290)) goto reset4;
            if (!(v0[0] < lbl_8038A2A8)) goto reset4;
            if (!(v0[1] > lbl_8038A290)) goto reset4;
            if (!(v0[1] < lbl_8038A2AC)) goto reset4;
            if (!(v0[2] >= lbl_8038A290)) goto reset4;
            min = e->w;
            min = min <= lbl_8038A2B0 ? min : lbl_8038A2B0;
            fn_800FADE0(arg0 + 0x90, 5, 0x10003146,
                        v0[0], lbl_8038A2C0 + v0[1],
                        lbl_8038A2B4, lbl_8038A294, lbl_8038A298);
            *(f32 *)(arg0 + 0xCC) = min;
            fn_8016F89C(arg0 + 0x90);
            fn_800FADE0(arg0 + 0xE0, 6, 0x100037EB,
                        lbl_8038A2C4 + v0[0], lbl_8038A2C0 + v0[1],
                        lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
            *(f32 *)(arg0 + 0x11C) = min;
            fn_8016F89C(arg0 + 0xE0);
            if (e->state > 9) {
                f0 = lbl_8038A2A4;
            } else {
                f0 = lbl_8038A290;
            }
            fn_800FADE0(arg0 + 0x130, 0, 0x100037EB,
                        lbl_8038A2C4 + (v0[0] + f0),
                        lbl_8038A2C0 + v0[1],
                        lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
            *(f32 *)(arg0 + 0x16C) = min;
            fn_800FB3A0(arg0 + 0x130, e->state, 2, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            goto next4;
reset4:
            e->x = lbl_8038A290;
            e->y = lbl_8038A290;
            e->z = lbl_8038A290;
            e->state = 0;
        }
next4:;
    }
}

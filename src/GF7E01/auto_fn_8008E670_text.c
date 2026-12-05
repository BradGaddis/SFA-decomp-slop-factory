#include "types.h"

typedef struct Obj {
    u8   unk00[0x08];
    u16  f08;
    u8   unk0A[0x0E];
    void *f18;
    u8   unk1C[0x1C];
    s16  f38;
    u8   unk3A[0x2D2];
    void *f30C;
} Obj;

typedef struct Cam {
    u8   unk00[0x24];
    f32  f24;
    f32  f28;
    f32  f2C;
} Cam;

typedef struct Hit {
    f32  f00;
    f32  f04;
    f32  f08;
    f32  f0C;
    f32  f10;
} Hit;

typedef struct Spawn {
    f32  pos[9];
    f32  unk24;
    f32  f28;
    f32  unk2C;
    f32  f30;
    f32  f34;
    u16  f38;
    u16  unk3A;
} Spawn;

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_8020B3D0;
extern s32 lbl_80385DE4;
extern s32 lbl_80385F0C;
extern const f32 lbl_80388578;
extern const f32 lbl_8038857C;
extern const f32 lbl_80388580;
extern const f32 lbl_80388584;
extern const f32 lbl_80388588;
extern const f32 lbl_8038858C;
extern const f32 lbl_80388590;
extern const f32 lbl_80388594;
extern const f32 lbl_80388598;
extern const f32 lbl_8038859C;
extern const f32 lbl_803885A0;
extern const f32 lbl_803885A4;
extern const f32 lbl_803885A8;
extern const f32 lbl_803885AC;
extern const f32 lbl_803885B0;
extern const f32 lbl_803885B4;

extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void fn_8001475C(void *, void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_80160E14(s32, s32, void *);
extern void fn_8008E480(void);
extern void fn_8008E498(void);
extern void fn_8008E5B0(void);
extern void fn_8008E610(void);
extern s32 fn_8008E670(Obj *, s32, Cam *);

s32 fn_8008E670(Obj *a, s32 b, Cam *c) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define sp0 (*(f32 *) (sp_frame + 0x00))
#define sp1 (*(f32 *) (sp_frame + 0x04))
#define sp2 (*(f32 *) (sp_frame + 0x08))
#define sp3 (*(f32 *) (sp_frame + 0x0C))
    Hit *hit;
    Spawn *sp;
    u8 *p;
    f32 f31;
    f32 f29;
    f32 f30;
    f32 f28;
    f32 f27;
    f32 f26;
    f32 f4;
    f32 f3;

    if (a == NULL) {
        return -1;
    }
    f4 = c->f24;
    f3 = c->f2C;
    for (hit = (Hit *) a->f30C; hit->f10 > lbl_80388578; hit++) {
        f32 dx = f3 - hit->f08;
        f32 dy = f4 - hit->f00;
        f32 d2 = dy * dy + dx * dx;
        if (d2 >= hit->f0C * hit->f0C) {
            if (d2 <= hit->f10 * hit->f10) {
                f31 = hit->f04;
                goto found;
            }
        }
    }
    f31 = lbl_8038857C;
found:
    if (f31 <= lbl_8038857C) {
        return 0;
    }
    if (a->f38 < 0xC) {
        f29 = (c->f28 - f31) / lbl_80388584;
        f30 = lbl_80388580 * __fres(f29 * f29 + lbl_80388588);
        f28 = lbl_80388598 * fn_8015F068((lbl_80385DE4 >> 1) +
                                         (s32) (lbl_8038858C * c->f24 +
                                                lbl_80388590 * c->f2C)) +
              lbl_80388594;
        f27 = lbl_803885A0 * fn_8015F068((lbl_80385DE4 >> 1) +
                                         (s32) (lbl_803885A4 * c->f24 -
                                                lbl_803885A8 * c->f2C)) +
              lbl_8038859C;
        f26 = lbl_80388598 * fn_8015EFD0((lbl_80385DE4 >> 1) +
                                         (s32) (lbl_803885AC * c->f24 -
                                                lbl_803885B0 * c->f2C)) +
              lbl_80388594;
        if (f30 > lbl_803885B4) {
            sp = (Spawn *) ((u8 *) a + a->f38 * 0x3C + 0x3C);
            fn_8001475C(sp, c);
            sp->pos[0] = sp->pos[0] * f28;
            sp->pos[1] = sp->pos[1] * f27;
            sp->pos[2] = sp->pos[2] * f26;
            sp->pos[3] = sp->pos[3] * f28;
            sp->pos[4] = sp->pos[4] * f27;
            sp->pos[5] = sp->pos[5] * f26;
            sp->pos[6] = sp->pos[6] * f28;
            sp->pos[7] = sp->pos[7] * f27;
            sp->pos[8] = sp->pos[8] * f26;
            sp->f28 = f31 - f29;
            sp->f30 = f30;
            sp->f38 = (u16) b;
            sp0 = lbl_80388578;
            sp1 = lbl_80388578;
            sp2 = lbl_80388578;
            sp3 = lbl_80388588;
            fn_80160E14(b, -1, sp_frame);
            sp->f34 = sp3;
            a->f38 = (s16) (a->f38 + 1);
        }
        return 0;
    }
    if (a->f08 != 0) {
        lbl_80385F0C = lbl_80385F0C + 1;
        return fn_8008E670((Obj *) a->f18, b, c);
    }
    if (lbl_80385F0C >= 0x10) {
        return -1;
    }
    lbl_80385F0C = lbl_80385F0C + 1;
    p = (u8 *) a->f30C;
    sp = (Spawn *) fn_8003D1D4(&lbl_802B2900, a, -1, 0x400);
    if (sp != NULL) {
        *(u16 *) ((u8 *) sp + 0x0E) = 0x310;
        *(void **) ((u8 *) sp + 0x1C) = &lbl_8020B3D0;
        *(void **) ((u8 *) sp + 0x20) = (void *) fn_8008E610;
        *(void **) ((u8 *) sp + 0x24) = (void *) fn_8008E5B0;
        *(void **) ((u8 *) sp + 0x2C) = (void *) fn_8008E498;
        *(void **) ((u8 *) sp + 0x28) = (void *) fn_8008E480;
        *(u16 *) ((u8 *) sp + 0x06) = *(u16 *) ((u8 *) sp + 0x06) | 1;
        sp->f38 = 0;
        *(void **) ((u8 *) sp + 0x30C) = p;
    }
    return fn_8008E670((Obj *) sp, b, c);
}

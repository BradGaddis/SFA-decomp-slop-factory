#include "types.h"

typedef struct Emit {
    f32  f00;
    f32  ang;
    f32  f08;
} Emit;

typedef struct Vtbl {
    u8   unk00[0x0C];
    u32  (*fn3)(void *);
} Vtbl;

typedef struct Obj {
    Vtbl *vtbl;
    void  *f04;
    u8     unk08[0x08];
    f32    f10;
    f32    f14;
    f32    f18;
    f32    f1C;
    f32    f20;
    f32    f24;
    f32    f28;
    u8     unk2C[0x04];
    f32    f30;
    u8     unk34[0x04];
    f32    f38;
    u8     unk3C[0x04];
    u8     f40[0x3C];
} Obj;

typedef struct Game {
    u8   unk000[0x153];
    u8   f153;
} Game;

extern Game lbl_802A2B60;
extern Emit lbl_802D2D40[60];
extern f32 lbl_803861BC;
extern const f32 lbl_80389864;
extern const f32 lbl_8038986C;
extern const f32 lbl_80389878;
extern f32 lbl_8038987C;
extern const f32 lbl_8038988C;
extern const f32 lbl_803898B4;
extern const f32 lbl_803898BC;
extern const f32 lbl_803898CC;
extern const f32 lbl_803898D0;
extern f32 lbl_803898D4;
extern const f32 lbl_803898D8;
extern const f32 lbl_803898DC;
extern const f32 lbl_803898E0;
extern f32 lbl_803898E4;
extern const f32 lbl_803898E8;

extern u32 fn_800D38E4(void *);
extern s32 fn_801F9500(void);
extern f32 fn_8015F068(s32);

#define EMIT(rec, idx)                                          \
    do {                                                        \
        f32 v_;                                                 \
        (rec)->ang = (rec)->ang - f5;                           \
        if ((rec)->ang < lbl_80389864) {                        \
            (rec)->ang = (rec)->ang + lbl_8038987C;             \
        }                                                       \
        v_ = (rec)->ang;                                        \
        if (v_ < lbl_803898E0) {                                \
        } else if (v_ > lbl_803898E4) {                         \
            v_ = lbl_8038987C - v_;                             \
        } else {                                                \
            v_ = lbl_803898E0;                                  \
        }                                                       \
        if (v_ > lbl_80389864) {                                \
            v_ = v_ / *(volatile f32 *) &lbl_803898E0;          \
        } else {                                                \
            v_ = lbl_80389864;                                  \
        }                                                       \
        a->f40[idx] = (u8) (s32) (lbl_803898E8 * v_);           \
    } while (0)

void fn_800EDA60(Obj *a) {
    Emit *e;
    s32 i;
    s32 n;
    f32 f31;
    f32 f30;
    f32 f5;
    f32 t;

    if (fn_800D38E4(a->f04) != 0) {
        a->f10 = lbl_8038988C;
    }
    if (a->vtbl->fn3(a) == 0) {
        return;
    }
    f31 = lbl_803861BC * a->f14;
    a->f18 = a->f18 - f31;
    if (a->f18 < lbl_80389864) {
        n = 0x3C;
        if (lbl_802A2B60.f153 >= 4) {
            n = 0x1E;
        }
        a->f18 = lbl_803898CC +
                 (lbl_803898D0 * (f32) fn_801F9500()) / lbl_80389878;
        f30 = (lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878;
        t = (lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878 + f30;
        {
            f32 prod = (f32) n * (t * t * t);
            a->f1C = (prod - a->f28) / a->f18;
        }
    }
    a->f28 = a->f28 + a->f1C * f31;
    if (a->f28 < lbl_80389864) {
        a->f28 = lbl_80389864;
    }
    if (a->f28 > lbl_8038986C) {
        a->f28 = lbl_8038986C;
    }
    a->f20 = a->f20 + a->f24 * lbl_803861BC;
    t = fn_8015F068((s32) (lbl_803898B4 * a->f20));
    a->f38 = lbl_803898D4 * (lbl_803898D8 * (lbl_803898BC + t));
    a->f30 = lbl_803898DC;
    f5 = a->f30 * lbl_803861BC;
    for (i = 0; i < 0x3C; i++) {
        EMIT(&lbl_802D2D40[i], i);
    }
}

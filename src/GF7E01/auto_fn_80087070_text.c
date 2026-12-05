#include "types.h"

extern const f32 lbl_8038839C;
extern f32 lbl_803883A0;
extern const f64 lbl_803883B0;
extern f32 lbl_803883C8;
extern const f32 lbl_803883CC;
extern const f32 lbl_803883D0;
extern const f32 lbl_803883D4;
extern const f32 lbl_803883D8;
extern const f32 lbl_803883DC;
extern const f32 lbl_803883E0;

s16 fn_8015F1BC(f32, f32);
f32 fn_8015F068(s32);
s32 fn_80015AFC(s32);
void fn_80086B24(void *);

void fn_80087070(void *arg0) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 len2;
    f32 num;
    f64 inv;
    f64 inv2;
    s16 t0;
    s16 t1;
    s16 t2;
    void *p;

    p = M2C_FIELD(arg0, void **, 0x88);
    if (p == NULL) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
        return;
    }
    dx = M2C_FIELD(p, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x3C);
    dy = M2C_FIELD(p, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x40);
    dz = M2C_FIELD(p, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x44);
    dx = dx + M2C_FIELD(arg0, f32 *, 0x8C);
    dy = dy + M2C_FIELD(arg0, f32 *, 0x90);
    dz = dz + M2C_FIELD(arg0, f32 *, 0x94);
    dx2 = dx * dx;
    len2 = dy * dy + dx2;
    dz2 = dz * dz;
    len2 = dz2 + len2;
    if (lbl_8038839C == len2) {
        inv = lbl_803883B0;
    } else {
        inv = (f64) len2 * __frsqrte(len2);
    }
    num = dx2 + dz2;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) inv;
    if (lbl_8038839C == num) {
        inv2 = lbl_803883B0;
    } else {
        inv2 = (f64) num * __frsqrte(num);
    }
    M2C_FIELD(arg0, s16 *, 0xA0) = fn_8015F1BC(-dy, (f32) inv2);
    M2C_FIELD(arg0, s16 *, 0xA2) = fn_8015F1BC(dx, dz);
    M2C_FIELD(arg0, s16 *, 0xA4) = 0;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0);
    fn_80086B24(arg0);
    M2C_FIELD(arg0, s16 *, 0x5C) = (s16) (lbl_803883C8 * (f32) (s16) (-M2C_FIELD(arg0, s16 *, 0x48)));
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x56) = 0xC0;
    t0 = (s16) (M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A));
    if (t0 < -0x4000) {
        M2C_FIELD(arg0, s16 *, 0x5A) = 0xC0;
    } else {
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883CC * (f32) t0);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xD6) != 0) {
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883C8 * (f32) (s16) ((fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xC0), M2C_FIELD(arg0, f32 *, 0xC8)) + 0x4000) - M2C_FIELD(arg0, s16 *, 0x4A)));
        M2C_FIELD(arg0, s16 *, 0x56) = (s16) (lbl_803883D0 * M2C_FIELD(arg0, f32 *, 0xCC) * lbl_803883D4);
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883D0 * (M2C_FIELD(arg0, f32 *, 0xCC) - lbl_803883D8) * lbl_803883D4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xEE) != 0) {
        t1 = (s16) ((fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xD8), M2C_FIELD(arg0, f32 *, 0xE0)) - 0x8000) - M2C_FIELD(arg0, s16 *, 0x4A));
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883D4 * (lbl_803883DC * (lbl_803883A0 - fn_8015F068(t1))));
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883E0 * fn_8015F068(t1));
        M2C_FIELD(arg0, s16 *, 0x56) = (s16) (lbl_803883D0 * M2C_FIELD(arg0, f32 *, 0xE4) * lbl_803883D4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xBE) != 0) {
        M2C_FIELD(arg0, s16 *, 0x5A) = -0xC0;
        t2 = (s16) ((fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xA8), M2C_FIELD(arg0, f32 *, 0xB0)) + 0x8000) - M2C_FIELD(arg0, s16 *, 0x4A));
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883E0 * fn_8015F068(t2));
        M2C_FIELD(arg0, s16 *, 0x56) = 0;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xBE) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xBF) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x56) = 0;
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0xD7) == 0) {
                M2C_FIELD(arg0, s16 *, 0x5A) = 0xC0;
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x5A) = -0xC0;
        }
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xD6) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xD7) != 0)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0) {
            M2C_FIELD(arg0, s16 *, 0x58) = 0;
        } else {
            M2C_FIELD(arg0, s16 *, 0x58) = -0x80;
        }
    } else if (((s8) M2C_FIELD(arg0, u8 *, 0xEE) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x58) = 0x80;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xBE) != 0) && (fn_80015AFC(0) < 6)) {
        M2C_FIELD(arg0, s8 *, 0x61) = 1;
        M2C_FIELD(arg0, s8 *, 0x60) = (s8) (fn_80015AFC(0) >> 4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < 0) {
        if (fn_80015AFC(0) < 0x80) {
            M2C_FIELD(arg0, s16 *, 0x54) = 2;
        } else {
            M2C_FIELD(arg0, u8 *, 0x108) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x108));
        }
    }
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5FC;
extern const f32 lbl_8038A610;
extern const f32 lbl_8038A62C;
extern const f32 lbl_8038A670;
extern const f32 lbl_8038A678;
extern const f32 lbl_8038A698;
extern const f32 lbl_8038A6A8;
extern const f32 lbl_8038A6AC;
extern const f32 lbl_8038A6B0;
extern const f32 lbl_8038A6B4;

extern u32 fn_800312A0(u32, u32, f32 *, u32, f32, f32, f32, f32);
extern u32 fn_8003CFD0(M2C_UNK *, u32);

u32 fn_8011A564(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 v[3] __attribute__((aligned(16)));
    f32 t;
    f32 u;
    s32 v34;
    u32 r;

    v[0] = lbl_8038A5D8;
    v[2] = lbl_8038A5D8;
    t = lbl_8038A5D8 * lbl_80385B08;
    v[1] = -(lbl_8038A62C * lbl_80385B08);
    u = v[1] * lbl_80385B08;
    M2C_FIELD(self, f32 *, 0x80) = M2C_FIELD(self, f32 *, 0x80) + t;
    M2C_FIELD(self, f32 *, 0x84) = M2C_FIELD(self, f32 *, 0x84) + u;
    M2C_FIELD(self, f32 *, 0x88) = M2C_FIELD(self, f32 *, 0x88) + t;
    r = fn_800312A0((u32)(self + 0x110), (u32)(self + 0x80), v, (u32)self, lbl_8038A670, u, t, lbl_80385B08);
    if (M2C_FIELD(self, u16 *, 8) == 0) {
        M2C_FIELD(self, f32 *, 0xC8) = M2C_FIELD(self, f32 *, 0xC8) - (lbl_8038A5E8 * lbl_80385B08);
    } else {
        if (M2C_FIELD(self, f32 *, 0xC4) >= lbl_8038A5D4) {
            v34 = M2C_FIELD(self, s32 *, 0x34);
            if (v34 == 0) {
                M2C_FIELD(self, s32 *, 0x34) = v34 + 1;
            }
        }
        if (M2C_FIELD(self, f32 *, 0xC4) <= lbl_8038A5D4) {
            if (M2C_FIELD(self, s32 *, 0x13C) < 0x888) {
                M2C_FIELD(self, s32 *, 0x13C) = M2C_FIELD(self, s32 *, 0x13C) + (s32)(lbl_8038A5F4 * ((lbl_8038A610 * lbl_80385B08) / lbl_8038A5FC));
            } else {
                M2C_FIELD(self, s32 *, 0x13C) = 0x888;
            }
            if (M2C_FIELD(self, s32 *, 0x140) < 0x438E) {
                M2C_FIELD(self, s32 *, 0x140) = M2C_FIELD(self, s32 *, 0x140) + (s32)(lbl_8038A5F4 * ((lbl_8038A6A8 * lbl_80385B08) / lbl_8038A5FC));
            } else {
                M2C_FIELD(self, s32 *, 0x140) = 0x438E;
            }
            if (M2C_FIELD(self, f32 *, 0x130) > lbl_8038A6AC) {
                M2C_FIELD(self, f32 *, 0x130) = M2C_FIELD(self, f32 *, 0x130) - (lbl_8038A6B0 * lbl_80385B08);
            } else {
                M2C_FIELD(self, f32 *, 0x130) = lbl_8038A6AC;
            }
            if (M2C_FIELD(self, f32 *, 0x138) < lbl_8038A678) {
                M2C_FIELD(self, f32 *, 0x138) = (lbl_8038A678 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x138);
            } else {
                M2C_FIELD(self, f32 *, 0x138) = lbl_8038A678;
            }
            if (M2C_FIELD(self, f32 *, 0x134) > lbl_8038A698) {
                M2C_FIELD(self, f32 *, 0x134) = M2C_FIELD(self, f32 *, 0x134) - (lbl_8038A6B4 * lbl_80385B08);
            } else {
                M2C_FIELD(self, f32 *, 0x134) = lbl_8038A698;
            }
            M2C_FIELD(self, f32 *, 0xC4) = M2C_FIELD(self, f32 *, 0xC4) + lbl_80385B08;
        }
    }
    if (M2C_FIELD(self, f32 *, 0xC8) <= lbl_8038A5D8) {
        M2C_FIELD(self, f32 *, 0xC8) = lbl_8038A5D8;
        r = fn_8003CFD0(&lbl_802B2900, (u32)self);
    }
    return r;
}

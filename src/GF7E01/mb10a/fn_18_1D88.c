#include "types.h"

typedef struct T_fn_18_1D88 T_fn_18_1D88;

struct T_fn_18_1D88 {
    u8 pad_000[0xC8];
    f32 f_0C8;
    f32 f_0CC;
    f32 f_0D0;
    u8 pad_0D4[0x13];
    u8 f_0E7;
    u8 f_0E8;
    u8 pad_0E9[0x17];
    f32 f_100;
    u8 pad_104[0x4];
    u8 f_108;
};

typedef struct P_fn_18_1D88 {
    f32 f_00;
    f32 f_04;
    f32 f_08;
} P_fn_18_1D88;

typedef struct PV_fn_18_1D88 {
    s32 f_00;
    s32 f_04;
    f32 f_08;
} PV_fn_18_1D88;

typedef struct HND_fn_18_1D88 {
    u8 *p;
    s32 n;
} HND_fn_18_1D88;

typedef struct S_fn_18_1D88 {
    u8 pad_000[0x38];
    T_fn_18_1D88 *f_038;
    P_fn_18_1D88 f_03C;
    P_fn_18_1D88 f_048;
    P_fn_18_1D88 f_pos[20];
    f32 f_144;
    u8 *f_148;
    u8 f_14C;
    u8 f_14D;
    u8 pad_14E[0x2];
    u8 *f_150;
    s32 f_154;
    s16 f_158;
} S_fn_18_1D88;

extern s32 fn_8003C8FC();
extern u32 fn_8003C9A4(u32, u32);
extern void fn_8003C754(void *, void *);
extern f32 fn_8003C7E8(f32);
extern f32 fn_8003C844(f32);
extern s32 fn_8015F1BC(f32, f32);
extern void fn_800D32DC(void *, u32, f32, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern u32 fn_8003D1D4(u32, s32, s32, u32);
extern u32 fn_8009145C(s32, void *, s32, void *, f32, f32);
extern s32 fn_80091020(s32, f32);
extern void fn_18_22AC(u8 *, f32, f32, f32);

extern const f32 lbl_18_rodata_70;
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_7C;
extern const f32 lbl_18_rodata_8C[];
extern const f32 lbl_18_rodata_90;
extern const f32 lbl_18_rodata_98[];
extern const f32 lbl_18_rodata_AC;
extern const f32 lbl_18_rodata_B0;
extern const f32 lbl_18_rodata_D8;
extern const f32 lbl_18_rodata_DC;
extern const f32 lbl_18_rodata_E0[];
extern const f32 lbl_18_rodata_E4;
extern const f32 lbl_18_rodata_E8;
extern u8 lbl_802B2900[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

#define ANGLE(s)                                                                    \
    fn_8003C7E8(((f32)fn_8015F1BC((s)->f_038->f_0C8, (s)->f_038->f_0D0) /           \
                 lbl_18_rodata_90) -                                                \
                fn_8003C844((s)->f_038->f_100))

void fn_18_1D88(S_fn_18_1D88 *self) {
    PV_fn_18_1D88 v;
    u8 dest[8];
    HND_fn_18_1D88 h;
    f32 f30;
    f32 ang2;
    P_fn_18_1D88 *ptr;
    u8 *obj;
    u8 *p;
    s32 i;
    s16 ang;
    s32 t;
    u8 b;

    v.f_00 = (s32) (lbl_18_rodata_90 * self->f_038->f_100);
    v.f_04 = 0;
    v.f_08 = lbl_18_rodata_D8;
    fn_8003C754(&self->f_03C, &v);
    self->f_03C.f_04 = lbl_18_rodata_DC;
    if (self->f_038->f_0E7 != 0) {
        if (self->f_14D == 0) {
            b = 0;
            if (self->f_150 != NULL) {
                if (*(u32 *) self->f_150 == (u32) self->f_154) {
                    b = 1;
                }
            }
            if (b == 0) {
                fn_800D335C(dest, &self->f_150, self, 0x26A, &self->f_03C, 0, 0, 1,
                            lbl_18_rodata_E0[0]);
                self->f_14D = 1;
            }
        }
    } else if (self->f_14D != 0) {
        h.p = self->f_150;
        h.n = self->f_154;
        fn_800D32DC(&h, 0, lbl_18_rodata_74, lbl_18_rodata_8C[0]);
        self->f_14D = 0;
    }
    if (self->f_038->f_0E8 != 0 && self->f_038->f_108 == 0) {
        self->f_148 = self->f_148 + ((lbl_80385AFC << 10) >> 8);
        ang2 = (ANGLE(self) < lbl_18_rodata_74) ? -ANGLE(self) : ANGLE(self);
        if (ang2 < lbl_18_rodata_70) {
            ptr = &self->f_048;
            self->f_048.f_00 = self->f_038->f_0C8;
            self->f_048.f_04 = self->f_038->f_0CC;
            self->f_048.f_08 = self->f_038->f_0D0;
        } else {
            v.f_08 = lbl_18_rodata_E4;
            v.f_00 += (s32) (lbl_18_rodata_90 *
                             (lbl_18_rodata_70 * fn_8015F068((s32) self->f_148)));
            fn_8003C754(&self->f_pos[self->f_14C], &v);
            self->f_pos[self->f_14C].f_04 = self->f_038->f_0CC;
            ptr = &self->f_pos[self->f_14C];
        }
        self->f_144 = self->f_144 - lbl_80385B08;
        if (self->f_144 <= lbl_18_rodata_74) {
            obj = (u8 *) fn_8003D1D4((u32) lbl_802B2900, (s32) self, -1, 0x134);
            if (obj != NULL) {
                *(f32 *) (obj + 0x40) = lbl_18_rodata_74;
                *(f32 *) (obj + 0x44) = lbl_18_rodata_98[0];
                *(u8 **) (obj + 0x4C) = (u8 *) &self->f_03C;
                *(P_fn_18_1D88 **) (obj + 0x50) = ptr;
                p = obj;
                ang = (s16) fn_8003C9A4(0, 0xFFFFu);
                i = 0;
                do {
                    f30 = lbl_18_rodata_E8 * fn_8015F068(((i + 1) << 15) / 9);
                    *(f32 *) (p + 0x64) = f30 * fn_8015F068(ang);
                    *(f32 *) (p + 0x68) = f30 * fn_8015EFD0(ang);
                    t = fn_8003C8FC();
                    i++;
                    p += 8;
                    ang = (s16) (ang + fn_8003C9A4(0x2000, 0x6000) * t);
                } while (i < 8);
                *(void **) (obj + 0x20) = (void *) fn_18_22AC;
            }
            self->f_144 = lbl_18_rodata_AC;
            self->f_14C = self->f_14C + 1;
            if (self->f_14C >= 0x14) {
                self->f_14C = 0;
            }
        }
        if (self->f_158 < 0) {
            self->f_158 = (s16) fn_8009145C(0x71, &self->f_03C, 0, self,
                                            lbl_18_rodata_7C, lbl_18_rodata_74);
        }
    } else {
        self->f_144 = lbl_18_rodata_74;
        self->f_148 = NULL;
        self->f_14C = 0;
        self->f_158 = (s16) fn_80091020(self->f_158, lbl_18_rodata_B0);
    }
}

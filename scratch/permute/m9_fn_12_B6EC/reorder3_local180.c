#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern u8 lbl_802B2900[];
extern const f32 lbl_80223CE8[];
extern f32 lbl_80385B08;
extern const f32 lbl_12_rodata_518[];
extern const f32 lbl_12_rodata_578[];
extern const f32 lbl_12_rodata_594[];
extern const f32 lbl_12_rodata_598[];
extern const f32 lbl_12_rodata_5A0[];
extern const f32 lbl_12_rodata_5B0[];
extern const f32 lbl_12_rodata_5B4[];
extern const f32 lbl_12_rodata_5B8[];
extern const f32 lbl_12_rodata_5BC[];
extern const f32 lbl_12_rodata_5C0[];

extern void fn_8003CFD0(void *, void *);
extern void fn_8001DA20(s32, void *);
extern void fn_8008C92C(void *, void *, void *, void *, void *, s32, s32);
extern void fn_8008E61C(void *, void *);
extern void fn_80106FBC(void *);
extern void fn_80121A08(void *, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8012270C(void *, void *);
extern void fn_80122B14(void *);
extern void fn_80123D9C(void *, s32, s32, s32);
extern void fn_80123F20(void *, void *);
extern s32 fn_80124060(void *, void *, f32, s32);
extern void fn_801243BC(void *);
extern void fn_8015E874(void *, void *, void *);
extern void fn_8015E8A8(void *, void *, void *);
extern f32 fn_8015E8DC(void *, void *, f32);
extern void fn_8015E904(void *, void *);
extern f32 fn_8015ECBC(void *, void *);
extern f32 fn_8015F068(s32);

void fn_12_B6EC(u8 *self) {
    f32 v50[32] __attribute__((aligned(16)));
    Vec3 v40 __attribute__((aligned(16)));
    Vec3 v30 __attribute__((aligned(16)));
    Vec3 v20 __attribute__((aligned(16)));
    Vec3 v10 __attribute__((aligned(16)));
    u16 flags;
    f32 t;

    fn_8008E61C(*(void **) (self + 0xA8), self + 0x40);

    flags = *(u16 *) (self + 0x100);
    if (flags & 0x4000) {
        *(u16 *) (self + 6) &= ~2;
    } else if ((flags & 0x100) && (flags & 0x1000)) {
        *(u16 *) (self + 6) |= 2;
    } else {
        *(u16 *) (self + 6) &= ~2;
    }

    fn_80106FBC(v50);

    *(s16 *) (self + 0x1DE) = (s16) ((f32) *(s16 *) (self + 0x1DE) +
                                     lbl_12_rodata_5B0[0] * lbl_80385B08);

    switch (*(u8 *) (self + 0x1FC)) {
    case 0:
    default:
        fn_80122B14(self);
        if (*(u16 *) (self + 0x100) & 0x800) {
            *(f32 *) (self + 0x180) = lbl_12_rodata_594[0];
            *(f32 *) (self + 0x1F0) = lbl_12_rodata_5B4[0];
            *(u8 *) (self + 0x1FC) = 1;
            *(f32 *) (self + 0x15C) = v50[0];
            *(f32 *) (self + 0x160) = v50[1];
            *(f32 *) (self + 0x164) = v50[2];
        }
        break;
    case 1:
        fn_801243BC(self + 0xE8);
        v40.x = v50[0] - *(f32 *) (self + 0x15C);
        v40.y = v50[1] - *(f32 *) (self + 0x160);
        v40.z = v50[2] - *(f32 *) (self + 0x164);
        fn_8015E874(self + 0x80, self + 0x80, &v40);
        *(f32 *) (self + 0x15C) = v50[0];
        *(f32 *) (self + 0x160) = v50[1];
        *(f32 *) (self + 0x164) = v50[2];
        if (*(f32 *) (self + 0x1F0) > lbl_12_rodata_594[0]) {
            fn_8001DA20(0, &v30);
            fn_8015E8A8(&v30, &v30, self + 0x80);
            fn_8015E904(&v30, &v30);
            *(f32 *) (self + 0x110) =
                (lbl_12_rodata_598[0] * lbl_80385B08) *
                    (v30.x - *(f32 *) (self + 0x110)) + *(f32 *) (self + 0x110);
            *(f32 *) (self + 0x114) =
                (lbl_12_rodata_598[0] * lbl_80385B08) *
                    (v30.y - *(f32 *) (self + 0x114)) + *(f32 *) (self + 0x114);
            *(f32 *) (self + 0x118) =
                (lbl_12_rodata_598[0] * lbl_80385B08) *
                    (v30.z - *(f32 *) (self + 0x118)) + *(f32 *) (self + 0x118);
            fn_8015E904(self + 0x110, self + 0x110);
            v20 = *(const Vec3 *) lbl_12_rodata_518;
            fn_8012270C(self, &v20);
            fn_80123F20(self + 0x90, self + 0x110);
            *(f32 *) (self + 0x1F0) -= lbl_80385B08;
        } else {
            *(f32 *) (self + 0x11C) = lbl_12_rodata_5B4[0];
            *(u8 *) (self + 0x1FC) = 2;
        }
        break;
    case 2:
        fn_801243BC(self + 0xE8);
        if (!(*(u16 *) (self + 0x100) & 0x4000)) {
            fn_8001DA20(0, &v10);
            if (*(f32 *) (self + 0x11C) > lbl_12_rodata_594[0]) {
                *(f32 *) (self + 0x11C) -= lbl_80385B08;
                fn_8015E8A8(&v10, &v10, self + 0x80);
                fn_8015E904(&v10, &v10);
                if (fn_8015ECBC(self + 0x110, &v10) < lbl_12_rodata_5B8[0]) {
                    *(f32 *) (self + 0x110) =
                        (lbl_12_rodata_598[0] * lbl_80385B08) *
                            (v10.x - *(f32 *) (self + 0x110)) +
                        *(f32 *) (self + 0x110);
                    *(f32 *) (self + 0x114) =
                        (lbl_12_rodata_598[0] * lbl_80385B08) *
                            (v10.y - *(f32 *) (self + 0x114)) +
                        *(f32 *) (self + 0x114);
                    *(f32 *) (self + 0x118) =
                        (lbl_12_rodata_598[0] * lbl_80385B08) *
                            (v10.z - *(f32 *) (self + 0x118)) +
                        *(f32 *) (self + 0x118);
                    fn_8015E904(self + 0x110, self + 0x110);
                    {
                        f32 t1 = *(f32 *) (self + 0x180) - lbl_80385B08;
                        *(f32 *) (self + 0x180) = t1;
                        if (t1 < lbl_12_rodata_5BC[0]) {
                            *(f32 *) (self + 0x180) = lbl_12_rodata_5BC[0];
                        }
                    }
                } else if (*(f32 *) (self + 0x180) < lbl_12_rodata_5C0[0]) {
                    *(f32 *) (self + 0x180) += lbl_80385B08;
                }
                fn_8015E8DC(&v10, self + 0x110, *(f32 *) (self + 0x180));
                fn_8015E874(self + 0x80, self + 0x80, &v10);
                fn_80123F20(self + 0x90, self + 0x110);
                *(s16 *) (self + 0x1DE) =
                    (s16) ((f32) *(s16 *) (self + 0x1DE) +
                           lbl_12_rodata_578[0] * (lbl_80385B08 *
                               *(f32 *) (self + 0x180)));
                fn_8008C92C(self + 0x80, self + 0x1A0, self + 0x1B8,
                            self + 0x190, self, 6, 0);
            } else {
                *(u16 *) (self + 0x100) |= 0x6000;
            }
        }
        break;
    }

    t = lbl_12_rodata_5A0[0] * fn_8015F068(*(s32 *) (self + 0x1F8));
    *(s32 *) (self + 0x1F8) = (s32) ((f32) *(s32 *) (self + 0x1F8) +
                                     lbl_12_rodata_578[0] * lbl_80385B08);
    if (*(s8 *) (self + 0x1FD) == 0) {
        *(f32 *) (self + 0x84) += t - *(f32 *) (self + 0x1F4);
    } else {
        *(f32 *) (self + 0x80) += t - *(f32 *) (self + 0x1F4);
    }
    *(f32 *) (self + 0x1F4) = t;

    if ((*(s8 *) (self + 0xFE) == 1) && !(*(u16 *) (self + 0x100) & 0x4000)) {
        if (fn_80124060(self, self + 0x80, lbl_80223CE8[0x306], 0x3F)) {
            if (*(u8 *) (self + 0x1FC) == 2) {
                *(u16 *) (self + 0x100) |= 0x6000;
            }
        }
    }

    flags = *(u16 *) (self + 0x100);
    if (flags & 0x4000) {
        if (flags & 0x2000) {
            fn_80123D9C(self + 0x80, *(s32 *) (self + 0xA8), 0x39, 0x230);
            fn_80121C0C(self + 0x80, self + 0x110, 2);
            *(u16 *) (self + 0x100) &= ~0x2000;
            if ((*(s8 *) (self + 0x1FD) != 0) && (*(s16 *) (self + 0xDE) <= 0)) {
                fn_80121A08(self + 0x80, 0x18);
            }
        } else {
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}

#include "types.h"

extern u8 lbl_15_data_44[];
extern s16 lbl_15_data_80[];
extern const f32 lbl_15_rodata_108;
extern const f32 lbl_15_rodata_120;
extern const f32 lbl_15_rodata_128;
extern const f32 lbl_15_rodata_12C;
extern const f32 lbl_15_rodata_130;
extern const f32 lbl_15_rodata_174;
extern const f32 lbl_15_rodata_18C;
extern const f64 lbl_15_rodata_190;
extern const f64 lbl_15_rodata_198;
extern const f32 lbl_15_rodata_1A0;
extern const f32 lbl_15_rodata_1A4;
extern const f32 lbl_15_rodata_1A8;
extern const f32 lbl_15_rodata_1AC;
extern const f32 lbl_15_rodata_1B0;
extern const f32 lbl_15_rodata_C0;
extern const f64 lbl_15_rodata_E0;
extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_F8;
extern u8 lbl_80230734[];
extern f32 lbl_80385AA8;
extern s32 lbl_80385AFC;
extern const f32 lbl_80385B00;
extern const f32 lbl_80385B08;

extern void fn_8001FDE0(void *);
extern void fn_8005E394(void *, s32, f32);
extern void fn_8005E430(void *, s32);
extern void fn_80094B80(void *, s32, f32);
extern void fn_80094D18(void *, s32);
extern s32 fn_800911D4(s32, void *, s32, void *, f32, f32);
extern f32 fn_8005E0F0(void *, f32);
extern void fn_800940CC(u32, void *, void *, f32);
extern void fn_80094654(void *, f32);
extern s32 fn_8015F1BC(f32, f32);
extern s32 fn_801F6038(s32);
extern s32 fn_8003BF68(s32, s32, s32, f32);
extern f32 fn_8003C180(s32, f32, f32, f32);
extern s32 fn_8003C9A4(s32, s32);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void fn_800D32DC(void *, s32, f32, f32);
extern s32 fn_80091020(s32, f32);

typedef struct {
    u32 a;
    u32 b;
} Pair;

void fn_15_2D18(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0x10);
    f32 sp8;
    Pair buf1;
    Pair buf2;
    f32 v;
    f32 w;
    f32 maxv;
    s32 r29;
    s32 a;
    s16 d;
    s16 t16;
    u32 bits;
    s32 flag;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f31;
    f32 f30;
    f32 f29;
    f64 rsq;
    u8 *pp;
    s32 off;
    s32 ang;

    if (*(u8 *)(arg0 + 0x16C) != 0) {
        *(f32 *)(arg0 + 0xE8) = lbl_15_rodata_EC;
        *(u8 *)(arg0 + 0x16C) = 0;
    }
    fn_8001FDE0(arg0);
    if (*(s32 *)(arg0 + 0x104) != *(s32 *)(s + 0xC4)) {
        *(s32 *)(arg0 + 0x104) = *(s32 *)(s + 0xC4) & 0x7FFF;
        fn_8005E394(arg0 + 0x138,
                    *(s16 *)(lbl_15_data_44 + *(s32 *)(arg0 + 0x104) * 6 + 2),
                    lbl_15_rodata_18C);
        fn_80094B80(arg0 + 0x108,
                    *(s16 *)(lbl_15_data_44 + *(s32 *)(arg0 + 0x104) * 6),
                    lbl_15_rodata_108);
        *(s32 *)(s + 0xC4) = *(s32 *)(arg0 + 0x104);
        t16 = lbl_15_data_80[*(s32 *)(arg0 + 0x104)];
        if (t16 >= 0) {
            fn_800911D4(t16, arg0 + 0x80, 0, 0, lbl_15_rodata_EC, lbl_15_rodata_C0);
        }
    } else if (*(s8 *)(arg0 + 0x128) != 0) {
        *(s32 *)(arg0 + 0x104) = *(s16 *)(lbl_15_data_44 + *(s32 *)(arg0 + 0x104) * 6 + 4);
        fn_8005E430(arg0 + 0x138,
                    *(s16 *)(lbl_15_data_44 + *(s32 *)(arg0 + 0x104) * 6 + 2));
        fn_80094D18(arg0 + 0x108,
                    *(s16 *)(lbl_15_data_44 + *(s32 *)(arg0 + 0x104) * 6));
        *(s32 *)(s + 0xC4) = *(s32 *)(arg0 + 0x104);
        t16 = lbl_15_data_80[*(s32 *)(arg0 + 0x104)];
        if (t16 >= 0) {
            fn_800911D4(t16, arg0 + 0x80, 0, 0, lbl_15_rodata_EC, lbl_15_rodata_C0);
        }
    }
    f1 = fn_8005E0F0(arg0 + 0x138, lbl_80385B00);
    *(f32 *)(arg0 + 0x80) = *(f32 *)(arg0 + 0x148);
    *(f32 *)(arg0 + 0x84) = *(f32 *)(arg0 + 0x14C);
    *(f32 *)(arg0 + 0x88) = *(f32 *)(arg0 + 0x150);
    fn_800940CC(*(u32 *)(arg0 + 0x134), arg0 + 0x108, (void *) (&lbl_80230734[0x128]), f1);
    fn_80094654(arg0 + 0x108, *(f32 *)(arg0 + 0x12C));
    if (*(u8 *)(s + 0x127) == 0) {
        r29 = (lbl_80385AFC << 7) >> 8;
        if (*(u8 *)(s + 0x12A) != 0) {
            f31 = *(f32 *)(arg0 + 0x70) - *(f32 *)(s + 0xD0);
            f29 = *(f32 *)(arg0 + 0x78) - *(f32 *)(s + 0xD8);
            f30 = *(f32 *)(arg0 + 0x74) - *(f32 *)(s + 0xD4);
            a = (s16)fn_8015F1BC(-f31, f29);
            d = (s16)(a / 2 - (s16) * (s32 *)(arg0 + 0x94));
            if (fn_801F6038(d) > r29) {
                if (d > 0) {
                    *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) + r29;
                } else {
                    *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) - r29;
                }
            }
            f2 = f29 * f29 + f31 * f31;
            if (f2 > lbl_15_rodata_C0) {
                rsq = __frsqrte(f2);
                rsq = lbl_15_rodata_190 * rsq
                      * -((f64) f2 * (rsq * rsq) - lbl_15_rodata_198);
                rsq = lbl_15_rodata_190 * rsq
                      * -((f64) f2 * (rsq * rsq) - lbl_15_rodata_198);
                rsq = lbl_15_rodata_190 * rsq
                      * -((f64) f2 * (rsq * rsq) - lbl_15_rodata_198);
                f2 = (f32) ((f64) f2 * rsq);
            } else if (f2 < lbl_15_rodata_C0) {
                f2 = lbl_80385AA8;
            } else {
                sp8 = f2;
                bits = *(u32 *)&sp8;
                switch (bits & 0x7F800000) {
                case 0x7F800000:
                    if (bits & 0x7FFFFF) {
                        flag = 1;
                    } else {
                        flag = 2;
                    }
                    break;
                case 0x0:
                    if (bits & 0x7FFFFF) {
                        flag = 5;
                    } else {
                        flag = 3;
                    }
                    break;
                default:
                    flag = 4;
                    break;
                }
                if (flag == 1) {
                    f2 = lbl_80385AA8;
                }
            }
            d = (s16)((s16)fn_8015F1BC(f30, f2) - (s16) * (s32 *)(arg0 + 0x90));
            if (fn_801F6038(d) > r29) {
                if (d > 0) {
                    *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) + r29;
                } else {
                    *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) - r29;
                }
            }
        } else {
            if (*(s32 *)(arg0 + 0x90) >= r29) {
                *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) - r29;
            }
            if (*(s32 *)(arg0 + 0x90) <= -r29) {
                *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) + r29;
            }
            if (*(s32 *)(arg0 + 0x94) >= r29) {
                *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) - r29;
            }
            if (*(s32 *)(arg0 + 0x94) <= -r29) {
                *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) + r29;
            }
        }
    } else {
        *(u8 *)(s + 0x12A) = 0;
        switch (*(u8 *)(arg0 + 0x16D)) {
        case 0:
            *(s32 *)(arg0 + 0x18C) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(arg0 + 0x190) = *(s32 *)(arg0 + 0x94);
            *(f32 *)(arg0 + 0x168) = lbl_15_rodata_C0;
            *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
            break;
        case 1:
            *(f32 *)(arg0 + 0x168) =
                *(f32 *)(arg0 + 0x168) + (lbl_80385B08 / lbl_15_rodata_128);
            *(s32 *)(arg0 + 0x90) =
                fn_8003BF68(*(s32 *)(arg0 + 0x18C), 0, 1, *(f32 *)(arg0 + 0x168));
            *(s32 *)(arg0 + 0x94) =
                (s32) fn_8003C180(1, (f32) * (s32 *)(arg0 + 0x190), lbl_15_rodata_C0,
                                  *(f32 *)(arg0 + 0x168));
            if (*(f32 *)(arg0 + 0x168) >= lbl_15_rodata_EC) {
                *(f32 *)(arg0 + 0x168) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x16F) = 1;
                *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
            }
            break;
        case 2:
            *(f32 *)(arg0 + 0x168) = *(f32 *)(arg0 + 0x168) + lbl_80385B08;
            if (*(f32 *)(arg0 + 0x168) >= lbl_15_rodata_F8) {
                *(u8 *)(arg0 + 0x16E) = 0;
                *(u8 *)(arg0 + 0x170) = 1;
                *(f32 *)(arg0 + 0x168) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
            }
            break;
        case 3:
            *(f32 *)(arg0 + 0x168) = *(f32 *)(arg0 + 0x168) + lbl_80385B08;
            if (*(f32 *)(arg0 + 0x168) >= lbl_15_rodata_174) {
                f3 = *(f32 *)(s + 0xD4);
                f2 = *(f32 *)(s + 0xD0);
                if (f2 * f2 + f3 * f3 < lbl_15_rodata_120) {
                    *(s16 *)(arg0 + 0x174) = fn_8003C9A4(0, 0xFFFF);
                } else {
                    *(s16 *)(arg0 + 0x174) = fn_8015F1BC(-f3, f2);
                }
                *(f32 *)(arg0 + 0x178) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
            }
            break;
        case 4:
            *(f32 *)(arg0 + 0x178) =
                *(f32 *)(arg0 + 0x178) + (lbl_80385B08 / lbl_15_rodata_1A0);
            v = *(f32 *)(arg0 + 0x178);
            maxv = (v > lbl_15_rodata_EC) ? lbl_15_rodata_EC : v;
            *(f32 *)(arg0 + 0x178) = maxv;
            *(s32 *)(arg0 + 0x90) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, lbl_15_rodata_C0,
                                   fn_8015F068(*(s16 *)(arg0 + 0x174)),
                                   *(f32 *)(arg0 + 0x178)));
            *(s32 *)(arg0 + 0x94) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, lbl_15_rodata_C0,
                                   fn_8015EFD0(*(s16 *)(arg0 + 0x174)),
                                   *(f32 *)(arg0 + 0x178)));
            if (*(f32 *)(arg0 + 0x178) >= lbl_15_rodata_EC) {
                *(s16 *)(arg0 + 0x172) = *(s16 *)(arg0 + 0x174) + 0x2000;
                *(f32 *)(arg0 + 0x178) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x170) = 0;
                *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
                pp = arg0 + 0x1A4 + *(s32 *)(arg0 + 0x194) * 0xB0;
                buf1 = *(Pair *)pp;
                fn_800D32DC(&buf1, 0, lbl_15_rodata_12C, lbl_15_rodata_1A8);
                *(s32 *)(arg0 + 0x194) = (*(s32 *)(arg0 + 0x194) + 1) % 2;
                *(u8 *)(s + 0x147) = 1;
            }
            break;
        case 5:
            *(f32 *)(arg0 + 0x178) =
                *(f32 *)(arg0 + 0x178) + (lbl_80385B08 / lbl_15_rodata_130);
            v = *(f32 *)(arg0 + 0x178);
            maxv = (v > lbl_15_rodata_EC) ? lbl_15_rodata_EC : v;
            *(f32 *)(arg0 + 0x178) = maxv;
            f31 = fn_8015F068(*(s16 *)(arg0 + 0x172));
            *(s32 *)(arg0 + 0x90) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, fn_8015F068(*(s16 *)(arg0 + 0x174)), f31,
                                   *(f32 *)(arg0 + 0x178)));
            f31 = fn_8015EFD0(*(s16 *)(arg0 + 0x172));
            *(s32 *)(arg0 + 0x94) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, fn_8015EFD0(*(s16 *)(arg0 + 0x174)), f31,
                                   *(f32 *)(arg0 + 0x178)));
            if (*(f32 *)(arg0 + 0x178) >= lbl_15_rodata_EC) {
                ang = *(s16 *)(arg0 + 0x172) + fn_8003C9A4(0, 0x2000);
                *(s16 *)(arg0 + 0x174) = ang + 0x7000;
                *(f32 *)(arg0 + 0x178) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x170) = 1;
                *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
            }
            break;
        case 6:
            *(f32 *)(arg0 + 0x178) =
                *(f32 *)(arg0 + 0x178) + (lbl_80385B08 / lbl_15_rodata_1AC);
            v = *(f32 *)(arg0 + 0x178);
            maxv = (v > lbl_15_rodata_EC) ? lbl_15_rodata_EC : v;
            *(f32 *)(arg0 + 0x178) = maxv;
            f31 = fn_8015F068(*(s16 *)(arg0 + 0x174));
            *(s32 *)(arg0 + 0x90) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(0, fn_8015F068(*(s16 *)(arg0 + 0x172)), f31,
                                   *(f32 *)(arg0 + 0x178)));
            f31 = fn_8015EFD0(*(s16 *)(arg0 + 0x174));
            *(s32 *)(arg0 + 0x94) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(0, fn_8015EFD0(*(s16 *)(arg0 + 0x172)), f31,
                                   *(f32 *)(arg0 + 0x178)));
            if (*(f32 *)(arg0 + 0x178) >= lbl_15_rodata_EC) {
                *(s16 *)(arg0 + 0x172) = *(s16 *)(arg0 + 0x174) + 0x2000;
                *(f32 *)(arg0 + 0x178) = lbl_15_rodata_C0;
                *(u8 *)(arg0 + 0x170) = 0;
                *(u8 *)(arg0 + 0x16E) = *(u8 *)(arg0 + 0x16E) + 1;
                pp = arg0 + 0x1A4 + *(s32 *)(arg0 + 0x194) * 0xB0;
                buf2 = *(Pair *)pp;
                fn_800D32DC(&buf2, 0, lbl_15_rodata_12C, lbl_15_rodata_1A8);
                *(s32 *)(arg0 + 0x194) = (*(s32 *)(arg0 + 0x194) + 1) % 2;
                if (*(u8 *)(arg0 + 0x16E) >= 4 || *(u8 *)(s + 0x12B) != 0) {
                    *(u8 *)(arg0 + 0x16F) = 2;
                    *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) + 1;
                } else {
                    *(u8 *)(arg0 + 0x16D) = *(u8 *)(arg0 + 0x16D) - 1;
                }
            }
            break;
        case 7:
            *(f32 *)(arg0 + 0x178) =
                *(f32 *)(arg0 + 0x178) + (lbl_80385B08 / lbl_15_rodata_130);
            v = *(f32 *)(arg0 + 0x178);
            maxv = (v > lbl_15_rodata_EC) ? lbl_15_rodata_EC : v;
            *(f32 *)(arg0 + 0x178) = maxv;
            *(s32 *)(arg0 + 0x90) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, fn_8015F068(*(s16 *)(arg0 + 0x174)),
                                   lbl_15_rodata_C0, *(f32 *)(arg0 + 0x178)));
            *(s32 *)(arg0 + 0x94) =
                (s32) (lbl_15_rodata_1A4 *
                       fn_8003C180(1, fn_8015EFD0(*(s16 *)(arg0 + 0x174)),
                                   lbl_15_rodata_C0, *(f32 *)(arg0 + 0x178)));
            if (*(f32 *)(arg0 + 0x178) >= lbl_15_rodata_EC) {
                *(u8 *)(arg0 + 0x16D) = 0;
                *(u8 *)(s + 0x127) = 0;
            }
            break;
        }
    }
    if (*(u8 *)(arg0 + 0x170) != 0) {
        if (*(s16 *)(arg0 + 0x17C) < 0) {
            *(s16 *)(arg0 + 0x17C) =
                fn_800911D4(0x54, arg0 + 0x180, 0, arg0, lbl_15_rodata_EC,
                            lbl_15_rodata_EC);
        }
    } else {
        if (*(s16 *)(arg0 + 0x17C) >= 0) {
            *(s16 *)(arg0 + 0x17C) =
                fn_80091020(*(s16 *)(arg0 + 0x17C), lbl_15_rodata_1B0);
        }
    }
}
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad_00[0xC];
    f32 f_0C;
    f32 f_10;
    f32 f_14;
    f32 f_18;
    u8 pad_1C[0x4];
    s32 f_20;
    s32 f_24;
    s32 f_28;
} Sub;

typedef struct {
    f32 f_00;
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    f32 f_10;
    f32 f_14;
    f32 f_18;
    f32 f_1C;
    f32 f_20;
    f32 f_24;
    f32 f_28;
    f32 f_2C;
    u8 pad_30[0x28];
} Entry;

typedef struct {
    u8 pad_000[0x34];
    s32 f_034;
    u8 pad_038[0x48];
    u8 f_080[1];
    u8 pad_081[0x1FB];
    f32 f_27C;
    f32 f_280;
    u8 pad_284[0x2C];
    Sub *f_2B0;
    f32 f_2B4;
    f32 f_2B8;
    u8 pad_2BC[0x4];
    f32 f_2C0;
    f32 f_2C4;
    u8 pad_2C8[0x4];
    f32 f_2CC;
    f32 f_2D0;
    u8 pad_2D4[0x4];
    f32 f_2D8;
    f32 f_2DC;
    f32 f_2E0;
    f32 f_2E4;
    u8 pad_2E8[0x5];
    u8 f_2ED;
    u8 pad_2EE[0x2];
    f32 f_2F0;
    f32 f_2F4;
    u8 pad_2F8[0x10];
    f32 f_308;
    f32 f_30C;
    s32 f_310;
    u8 f_314;
    u8 pad_315[0xB];
    s16 f_320;
    s16 f_322;
    f32 f_324;
    f32 f_328;
    f32 f_32C;
    f32 f_330;
    f32 f_334;
    u8 pad_338[0x28];
    f32 f_360;
    u8 pad_364[0xC];
    s16 f_370;
    u8 f_372;
    u8 pad_373[0x1];
    f32 f_374;
    u8 pad_378[0x4];
    f32 f_37C;
    u8 pad_380[0x10];
    f32 f_390;
    u8 pad_394[0x4];
    u8 f_398;
} Obj;

extern s32 fn_801147F4();
extern f32 fn_8003C180(u32, f32, f32, f32);
extern f32 fn_8003C370(f32, f32, f32, f32, f32);
extern f32 fn_8015F068(u32);
extern f32 fn_8015EFD0(s32);
extern s32 fn_8003C9A4(s32, s32);
extern void fn_8001295C(void *, void *, u32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_80032148(f32 *, f32 *, f32 *);
extern f32 fn_8015ECBC(f32 *, f32 *);
extern f32 fn_8015ECE4(f32 *);
extern void fn_8015E904(f32 *, f32 *);
extern void fn_8015E8DC(f32 *, f32 *, f32);
extern f32 fn_80061F84(u8 *, f32 *, f32 *, Obj *, u32, f32, f32);

extern Entry lbl_80227AC8[];
extern s32 lbl_80385D60;
extern const f32 lbl_80385B00;
extern const f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387924;
extern const f32 lbl_80387928;
extern const f32 lbl_80387934;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387964;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387970;
extern const f32 lbl_803879AC;
extern const f32 lbl_803879B0;
extern const f32 lbl_803879B4;
extern const f32 lbl_803879B8;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

void fn_80053628(Obj *arg0) {
    Vec box[5];
    f32 mtx[9];
    f32 buf[13];
    f32 vec[3];
    f32 v40[3];
    f32 v34[3];
    f32 v28[3];
    f32 v1C[3];
    f32 out[3];
    s16 ang[3];
    s32 best;
    s32 i;
    s32 j;
    u32 step;
    f32 zero;
    f32 s30;
    f32 s29;
    f32 c4;
    f32 lo;
    f32 xv;
    f32 c1;
    f32 yv;
    f32 f23;
    f32 f22;
    f32 zz;
    f32 cx;
    f32 cy;
    f32 p18;
    f32 p14;

    lo = (s8) fn_801147F4() ? lbl_80387964 : lbl_80387934;
    c4 = arg0->f_2B0->f_18 + lbl_80227AC8[lbl_80385D60].f_24;
    c1 = arg0->f_2B0->f_14 - lbl_80227AC8[lbl_80385D60].f_24;
    if (c4 > c1) {
        arg0->f_2B8 = (c4 + c1) * lbl_80387948;
    }
    yv = arg0->f_2B8;
    if (arg0->f_314 != 0) {
        arg0->f_334 = (arg0->f_30C * arg0->f_27C) / arg0->f_280;
    } else {
        if (arg0->f_034 == 2) {
            arg0->f_334 = lo * (-arg0->f_2D8 * lbl_80227AC8[lbl_80385D60].f_04);
        } else {
            arg0->f_334 = lo * (-arg0->f_2D8 * lbl_80227AC8[lbl_80385D60].f_00);
        }
        arg0->f_334 = MIN(MAX(-lbl_80227AC8[lbl_80385D60].f_08, arg0->f_334), lbl_80227AC8[lbl_80385D60].f_08);
    }
    yv += arg0->f_334 * lbl_80385B00;
    if (yv < c4) {
        yv -= fn_8003C370(lbl_80387918, lbl_80227AC8[lbl_80385D60].f_24, lbl_80227AC8[lbl_80385D60].f_2C, lbl_80227AC8[lbl_80385D60].f_2C, yv - c4);
    } else if (yv > c1) {
        yv -= fn_8003C370(lbl_80387918, lbl_80227AC8[lbl_80385D60].f_24, lbl_80227AC8[lbl_80385D60].f_2C, lbl_80227AC8[lbl_80385D60].f_2C, yv - c1);
    }
    arg0->f_2B8 = yv;
    arg0->f_2D0 = lbl_8038795C * ((arg0->f_2B8 - arg0->f_2B0->f_18) / (arg0->f_2B0->f_14 - arg0->f_2B0->f_18)) - lbl_80387934;
    p18 = arg0->f_2B0->f_18;
    p14 = arg0->f_2B0->f_14;
    f22 = fn_8003C180(arg0->f_398, lbl_80227AC8[lbl_80385D60].f_18, lbl_80387918, arg0->f_390);
    zz = fn_8003C180(arg0->f_398, lbl_80227AC8[lbl_80385D60].f_14, lbl_80387918, arg0->f_390);
    c4 = p18 + f22;
    c1 = p14 - zz;
    if (c4 > c1) {
        arg0->f_2C4 = (c4 + c1) * lbl_80387948;
    } else {
        yv -= arg0->f_2D8 * lbl_80227AC8[lbl_80385D60].f_20;
        arg0->f_2C4 = (c1 - c4) * ((yv - p18) / (p14 - p18)) + c4;
    }
    if ((arg0->f_034 == 1) && (arg0->f_370 == 1)) {
        if (arg0->f_372 != 0) {
            arg0->f_2C4 += fn_8003C180(1U, arg0->f_37C, lbl_80387918, arg0->f_360);
        } else {
            arg0->f_37C = arg0->f_374 * ((lbl_80387948 * -fn_8015EFD0((s32)(lbl_8038796C * ((arg0->f_360 - lbl_80387970) / lbl_803879AC)))) + lbl_80387948);
            arg0->f_2C4 += arg0->f_37C;
        }
    }
    c4 = arg0->f_2B0->f_0C + lbl_80227AC8[lbl_80385D60].f_28;
    c1 = arg0->f_2B0->f_10 - lbl_80227AC8[lbl_80385D60].f_28;
    if (c4 > c1) {
        arg0->f_2B4 = lbl_80387948 * (c4 + c1);
    }
    xv = arg0->f_2B4;
    if (arg0->f_314 != 0) {
        arg0->f_330 = (arg0->f_308 * arg0->f_27C) / arg0->f_280;
    } else {
        if ((arg0->f_2E4 > lbl_80387918) && (arg0->f_034 != 2) && (((arg0->f_2DC > lbl_80387918) && (arg0->f_2E0 > lbl_80387918)) || ((arg0->f_2DC < lbl_80387918) && (arg0->f_2E0 < lbl_80387918)))) {
            arg0->f_330 = lo * (arg0->f_2DC * lbl_80227AC8[lbl_80385D60].f_0C);
            arg0->f_330 = MIN(MAX(-lbl_80227AC8[lbl_80385D60].f_10, arg0->f_330), lbl_80227AC8[lbl_80385D60].f_10);
        } else {
            if (arg0->f_034 == 2) {
                arg0->f_330 = lo * (arg0->f_2DC * lbl_80227AC8[lbl_80385D60].f_04);
            } else {
                arg0->f_330 = lo * (arg0->f_2DC * lbl_80227AC8[lbl_80385D60].f_00);
            }
            arg0->f_330 = MIN(MAX(-lbl_80227AC8[lbl_80385D60].f_10, arg0->f_330), lbl_80227AC8[lbl_80385D60].f_10);
        }
        if (arg0->f_034 == 1) {
            if (arg0->f_360 > lbl_803879B4) {
                arg0->f_330 *= fn_8003C180(1U, lbl_803879B0, lbl_80387934, (arg0->f_360 - lbl_803879B4) / lbl_80387944);
            } else {
                arg0->f_330 *= lbl_803879B0;
            }
        }
    }
    xv += arg0->f_330 * lbl_80385B00;
    if (xv < c4) {
        xv -= fn_8003C370(lbl_80387918, lbl_80227AC8[lbl_80385D60].f_28, lbl_80227AC8[lbl_80385D60].f_2C, lbl_80227AC8[lbl_80385D60].f_2C, xv - c4);
    } else if (xv > c1) {
        xv -= fn_8003C370(lbl_80387918, lbl_80227AC8[lbl_80385D60].f_28, lbl_80227AC8[lbl_80385D60].f_2C, lbl_80227AC8[lbl_80385D60].f_2C, xv - c1);
    }
    arg0->f_2B4 = xv;
    arg0->f_2CC = lbl_8038795C * ((arg0->f_2B4 - arg0->f_2B0->f_0C) / (arg0->f_2B0->f_10 - arg0->f_2B0->f_0C)) - lbl_80387934;
    p18 = arg0->f_2B0->f_0C;
    p14 = arg0->f_2B0->f_10;
    f22 = fn_8003C180(arg0->f_398, lbl_80227AC8[lbl_80385D60].f_1C, lbl_80387918, arg0->f_390);
    c4 = p18 + f22;
    c1 = p14 - f22;
    if (c4 > c1) {
        arg0->f_2C0 = (c4 + c1) * lbl_80387948;
    } else {
        xv += arg0->f_2DC * lbl_80227AC8[lbl_80385D60].f_20;
        arg0->f_2C0 = (c1 - c4) * ((xv - p18) / (p14 - p18)) + c4;
    }
    best = -1;
    {
        f32 x0 = arg0->f_2B0->f_0C - lbl_80387924;
        f32 y0 = arg0->f_2B0->f_14 - lbl_80387924;
        f32 x1 = arg0->f_2B0->f_10 + lbl_80387924;
        f32 y1 = arg0->f_2B0->f_18 + lbl_80387924;
        c4 = arg0->f_2B4;
        c1 = arg0->f_2B8;
        box[0].x = x0;
        box[0].y = y0;
        box[0].z = lbl_80387918;
        box[1].x = x1;
        box[1].y = y0;
        box[1].z = lbl_80387918;
        box[2].x = x1;
        box[2].y = y1;
        box[2].z = lbl_80387918;
        box[3].x = x0;
        box[3].y = y1;
        box[3].z = lbl_80387918;
        box[4].x = x0;
        box[4].y = y0;
        box[4].z = lbl_80387918;
    }
    ang[0] = arg0->f_2B0->f_20;
    ang[1] = arg0->f_2B0->f_24;
    ang[2] = arg0->f_2B0->f_28;
    fn_8001295C(mtx, ang, 4);
    f23 = lbl_803879B8;
    i = 0;
    zero = lbl_80387918;
    step = 0;
    s29 = f23;
    s30 = f23;
    zz = zero + zero;
    for (; i < 8; i++) {
        f32 r = lbl_803879B8;
        f32 a;
        f32 b;
        vec[0] = s29 * fn_8015F068(step);
        vec[1] = s30 * fn_8015EFD0(step);
        vec[2] = zero;
        cx = c4 + vec[0];
        cy = c1 + vec[1];
        for (j = 0; j < 4; j++) {
            v34[0] = box[j].x - c4;
            v34[1] = box[j].y - c1;
            v34[2] = box[j].z - zero;
            fn_80032148(v28, vec, v34);
            v34[0] = box[j + 1].x - c4;
            v34[1] = box[j + 1].y - c1;
            v34[2] = box[j + 1].z - zero;
            fn_80032148(v1C, vec, v34);
            if (fn_8015ECBC(v28, v1C) <= zero) {
                v40[0] = box[j + 1].x - box[j].x;
                v40[1] = box[j + 1].y - box[j].y;
                v40[2] = box[j + 1].z - box[j].z;
                v34[0] = c4 - box[j].x;
                v34[1] = c1 - box[j].y;
                v34[2] = zero - box[j].z;
                fn_80032148(v28, v40, v34);
                v34[0] = cx - box[j].x;
                v34[1] = cy - box[j].y;
                v34[2] = zz - box[j].z;
                fn_80032148(v1C, v40, v34);
                if (fn_8015ECBC(v28, v1C) <= zero) {
                    f32 den = fn_8015ECE4(v40);
                    a = fn_8015ECE4(v28) / den;
                    b = fn_8015ECE4(v1C) / den;
                    r *= a / (a + b);
                    break;
                }
            }
        }
        if (r > zero) {
            fn_8015E904(vec, vec);
            fn_800131C4(out, vec, mtx);
            a = fn_80061F84((u8 *)arg0 + 0x80, out, buf, arg0, 0x4002, lbl_80387934, r);
            if ((a >= lbl_80387918) && ((buf[2] * out[2] + buf[0] * out[0] + buf[1] * out[1]) > lbl_80387918)) {
                b = r - a;
                if (f23 > b) {
                    best = i;
                    f23 = b;
                }
            }
        }
        fn_8015E8DC(vec, vec, r);
    }
    if (best >= 0) {
        if ((arg0->f_320 < 0) || (arg0->f_320 == best)) {
            arg0->f_322 = arg0->f_322 + 1;
            if (arg0->f_322 > 3) {
                step = best << 13;
                arg0->f_32C = lbl_80387928;
                arg0->f_324 = fn_8015F068(step);
                arg0->f_328 = fn_8015EFD0(step);
            }
        } else {
            arg0->f_322 = 0;
        }
        arg0->f_320 = best;
    } else {
        arg0->f_322 = 0;
    }
    if (arg0->f_32C > lbl_80387918) {
        arg0->f_2B4 += lbl_80385B00 * (arg0->f_324 * arg0->f_32C);
        arg0->f_2B8 += lbl_80385B00 * (arg0->f_328 * arg0->f_32C);
        arg0->f_32C -= lbl_80387944;
        if (arg0->f_32C <= lbl_80387918) {
            arg0->f_320 = -1;
        }
    }
    if (arg0->f_2F0 > lbl_80387918) {
        f22 = arg0->f_2F0 / arg0->f_2F4;
        arg0->f_310 = fn_8003C9A4(0, 0x6000) + arg0->f_310 + 0x2000;
        switch (arg0->f_2ED) {
        case 0:
            arg0->f_2B4 += lbl_8038795C * (f22 * fn_8015F068(arg0->f_310));
            arg0->f_2B8 += lbl_8038795C * (f22 * fn_8015EFD0(arg0->f_310));
            break;
        case 1:
            arg0->f_2B4 += f22 * fn_8015F068(arg0->f_310);
            arg0->f_2B8 += f22 * fn_8015EFD0(arg0->f_310);
            break;
        default:
            break;
        }
        arg0->f_2F0 -= lbl_80385B08;
    }
}

#include "types.h"

typedef struct {
    void *p;
    u32 id;
} Entry;

typedef struct {
    f32 x, y, z;
} Vec3;

extern s32 fn_80122B14(void);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_80123F20(u32, u32);
extern void fn_80124194(void *, void *, void *, void *);
extern void fn_800D1834(void *, void *, u32, void *);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern u8 *fn_80025BE4(void *);
extern void fn_800D335C(void *, void *, void *, u32, void *, void *, u32, u32, f32);
extern void fn_800D2044(void *, u32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_800D2D78(void *, void *);
extern void fn_800D23DC(void *, f32);
extern void fn_800D2718(void *, f32);
extern s32 fn_801F9500(void);
extern void fn_800EFBD0(void *, u8, f32, f32);
extern void fn_800EF1A0(void *, s32, void *, s32, s32, f32);
extern void fn_800EF830(void *, s32, f32, f32);
extern f32 fn_8015EFD0(s32);
extern void fn_80106FBC(void *);
extern void fn_8001295C(void *, void *, u32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_8015D840(f32, f32, f32);
extern void *fn_8011497C(void);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_800D1B50(void *, u32, void *, u32, u32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, u32, f32, f32);
extern void fn_800D31D8(void *, u32, f32);

extern const f32 lbl_12_rodata_234;
extern const f32 lbl_12_rodata_238;
extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_244;
extern const f32 lbl_12_rodata_250;
extern const f32 lbl_12_rodata_254;
extern const f32 lbl_12_rodata_258;
extern const f32 lbl_12_rodata_25C;
extern const f32 lbl_12_rodata_260;
extern const f32 lbl_12_rodata_264;
extern const f32 lbl_12_rodata_268;
extern const f32 lbl_12_rodata_26C;
extern const f32 lbl_12_rodata_270;
extern const f32 lbl_12_rodata_274;
extern const f32 lbl_12_rodata_278;
extern const f32 lbl_12_rodata_27C;
extern const f32 lbl_12_rodata_280;
extern const f32 lbl_12_rodata_284;
extern const f32 lbl_12_rodata_288;
extern const f32 lbl_12_rodata_28C;
extern const f32 lbl_12_rodata_290;
extern const f32 lbl_12_rodata_294;
extern const f64 lbl_12_rodata_298;

extern u8 lbl_12_data_310[];
extern u8 lbl_12_data_330[];
extern u8 lbl_12_rodata_1FC[];
extern u8 lbl_12_rodata_214[];
extern u8 lbl_12_rodata_21C[];
extern u8 lbl_802B2900[];
extern u8 lbl_80386170[];
extern f32 lbl_80385B08;
extern s32 lbl_80385AE0;

void fn_12_11BC(u8 *arg0)
{
    u8 frame[0x250] __attribute__((aligned(16)));
    u32 *g;
    f32 *s;
    u8 ok1;
    u8 okx;
    s32 i;
    s32 mask;
    s32 state;
    f32 t31;
    f32 r2;

    u8 *ret = (u8 *)fn_80122B14();

    fn_8015E8DC(arg0 + 0x110, arg0 + 0x110, lbl_12_rodata_250);
    fn_80123F20((u32)(arg0 + 0x90), (u32)(arg0 + 0x110));

    if (ret == 0) {
        goto cleanup2;
    }

    ok1 = 0;
    if ((M2C_FIELD(arg0, u32 **, 0x204) != 0) &&
        (*(u32 *)M2C_FIELD(arg0, u32 **, 0x204) ==
         M2C_FIELD(arg0, u32 *, 0x208))) {
        ok1 = 1;
    }
    if (ok1) {
        if ((s8)M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
            M2C_FIELD(arg0, s32 *, 0x220) = M2C_FIELD(arg0, s32 *, 0x90);
            M2C_FIELD(arg0, s32 *, 0x224) = M2C_FIELD(arg0, s32 *, 0x94);
            M2C_FIELD(arg0, s32 *, 0x228) = M2C_FIELD(arg0, s32 *, 0x98);
        }
        fn_80124194(arg0 + 0x210, lbl_12_data_330, arg0 + 0x80, arg0 + 0x220);
        *(f32 *)(arg0 + 0x22C) = (lbl_12_rodata_254 * lbl_80385B08) + *(f32 *)(arg0 + 0x22C);
        if (*(f32 *)(arg0 + 0x22C) >= lbl_12_rodata_254) {
            *(f32 *)(arg0 + 0x22C) = lbl_12_rodata_234;
        }
        {
            f32 f1 = *(f32 *)(arg0 + 0x22C);
            f32 f2 = lbl_12_rodata_240;
            if (f1 > f2) {
                M2C_FIELD(arg0, s8 *, 0x233) =
                    (s8)(lbl_12_rodata_258 * (f2 - (f1 - f2)));
            } else {
                M2C_FIELD(arg0, s8 *, 0x233) = (s8)(lbl_12_rodata_258 * f1);
            }
        }
        M2C_FIELD(frame, s32 *, 0x0) = M2C_FIELD(arg0, s32 *, 0x230);
        M2C_FIELD(frame, u32 *, 0x4) = (u32)M2C_FIELD(arg0, u32 *, 0x204);
        M2C_FIELD(frame, u32 *, 0x8) = M2C_FIELD(arg0, u32 *, 0x208);
        fn_800D1834(frame + 0x4, frame + 0x0, 0xFF,
                    (void *)M2C_FIELD(arg0, u32 *, 0x204));
    }

    if ((s8)M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto end;
    }

    mask = 0;
    for (i = 0; i < 2; i++) {
        if (((((Entry *)(arg0 + 0x234))[i].p) != 0) && (*(u32 *)(((Entry *)(arg0 + 0x234))[i].p) == (((Entry *)(arg0 + 0x234))[i].id))) {
            mask |= 1 << i;
        }
    }

    if ((mask == 0) && ((s8)M2C_FIELD(arg0, u8 *, 0x1F0) < 6)) {
        M2C_FIELD(arg0, u8 *, 0x1F0) = 6;
    }

    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x2000) {
        if (mask != 0) {
            for (i = 0; i < 2; i++) {
                if (mask & (1 << i)) {
                    Entry *e = &((Entry *)(arg0 + 0x234))[i];
                    if (M2C_FIELD(e->p, s32 *, 0x34) < 7) {
                        M2C_FIELD(e->p, s32 *, 0x34) = 7;
                    }
                }
            }
            fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 1);
        } else {
            u8 *p;
            fn_8009145C(0x47, arg0 + 0x80, 0, 0, lbl_12_rodata_240, lbl_12_rodata_234);
            p = fn_80025BE4(arg0);
            fn_800D335C(frame + 0x94, 0, 0, 0x225,
                        p ? p + 0x40 : arg0 + 0x70, 0, 0, 1,
                        lbl_12_rodata_244);
            M2C_FIELD(frame, u32 *, 0xB4) = M2C_FIELD(frame, u32 *, 0x94);
            M2C_FIELD(frame, u32 *, 0xB8) = M2C_FIELD(frame, u32 *, 0x98);
            M2C_FIELD(frame, u32 *, 0x8C) = M2C_FIELD(frame, u32 *, 0x94);
            M2C_FIELD(frame, u32 *, 0x90) = M2C_FIELD(frame, u32 *, 0x98);
            fn_800D2044(frame + 0x8C, 1);
            M2C_FIELD(arg0, u16 *, 0x100) = M2C_FIELD(arg0, u16 *, 0x100) & ~0x2000;
            *(f32 *)(arg0 + 0x180) = lbl_12_rodata_234;
            M2C_FIELD(arg0, u8 *, 0x1F0) = 7;
            fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 1);
        }
    }

    state = (s8)M2C_FIELD(arg0, u8 *, 0x1F0);
    switch (state) {
    case 0:
        fn_800D335C(frame + 0x84, lbl_80386170, arg0, 0x11B, 0, 0, 0, 1,
                    lbl_12_rodata_25C);
        M2C_FIELD(frame, s32 *, 0x7C) = M2C_FIELD(lbl_80386170, s32 *, 0);
        M2C_FIELD(frame, s32 *, 0x80) = M2C_FIELD(lbl_80386170, s32 *, 4);
        fn_800D2D78(frame + 0x7C, arg0 + 0x210);
        M2C_FIELD(frame, s32 *, 0x74) = M2C_FIELD(lbl_80386170, s32 *, 0);
        M2C_FIELD(frame, s32 *, 0x78) = M2C_FIELD(lbl_80386170, s32 *, 4);
        fn_800D23DC(frame + 0x74, lbl_12_rodata_244);
        {
        g = (u32 *)lbl_80386170;
        s = (f32 *)&lbl_12_rodata_240;
        for (i = 0; i < 3; i++) {
            u8 *o;
            u8 *q;
            u8 ok;
            fn_800D335C(frame + 0x6C, g, arg0, 0x2A0, 0, 0, 0, 1, *s);
            q = (u8 *)g[0];
            ok = 0;
            if ((q != 0) && (*(u32 *)q == g[1])) {
                ok = 1;
            }
            if (!ok) {
                continue;
            }
            M2C_FIELD(frame, s32 *, 0x64) = M2C_FIELD(lbl_80386170, s32 *, 0);
            M2C_FIELD(frame, s32 *, 0x68) = M2C_FIELD(lbl_80386170, s32 *, 4);
            fn_800D2D78(frame + 0x64, arg0 + 0x210);
            {
                f32 t3 = (lbl_12_rodata_260 * (f32)fn_801F9500()) /
                         lbl_12_rodata_264;
                M2C_FIELD(frame, s32 *, 0x5C) = M2C_FIELD(lbl_80386170, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0x60) = M2C_FIELD(lbl_80386170, s32 *, 4);
                fn_800D2718(frame + 0x5C,
                            (lbl_12_rodata_260 * (f32)i + lbl_12_rodata_268) +
                                (lbl_12_rodata_234 + t3));
            }
            M2C_FIELD(frame, s32 *, 0xEC) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 0);
            M2C_FIELD(frame, s32 *, 0xF0) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 4);
            M2C_FIELD(frame, s32 *, 0xF4) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 8);
            M2C_FIELD(frame, s32 *, 0xF8) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 0xC);
            M2C_FIELD(frame, s32 *, 0xFC) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 0x10);
            M2C_FIELD(frame, s32 *, 0x100) = M2C_FIELD(lbl_12_rodata_1FC, s32 *, 0x14);
            r2 = (*(f32 *)(&lbl_12_rodata_234)) +
                 (lbl_12_rodata_25C * (f32)fn_801F9500()) / lbl_12_rodata_264;
            t31 = lbl_12_rodata_270 * (f32)(i * i) + lbl_12_rodata_26C;
            *(f32 *)(frame + 0xEC) = -(t31 + r2);
            *(f32 *)(frame + 0xF8) = t31 + (lbl_12_rodata_234 +
                (lbl_12_rodata_25C * (f32)fn_801F9500()) / lbl_12_rodata_264);
            q = (u8 *)g[0];
            ok = 0;
            if ((q != 0) && (*(u32 *)q == g[1])) {
                ok = 1;
            }
            q = ok ? q : 0;
            o = (u8 *)M2C_FIELD(q, u32 *, 0x1D8);
            fn_800EFBD0(o, 3, lbl_12_rodata_238, lbl_12_rodata_274);
            fn_800EF1A0(o, 2, frame + 0xEC, 7, 1, lbl_12_rodata_26C);
            fn_800EF830(o, 3, lbl_12_rodata_254, lbl_12_rodata_278);
            M2C_FIELD(*(u8 **)o, void (**)(void *, s32, s32, s32, s32), 0x1C)
                (o, 0xFF, 0xFF, 0x6E, 0xFF);
        }
        }
        M2C_FIELD(arg0, u8 *, 0x1F0) = 1;
        M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3A4) = 1;
        M2C_FIELD(arg0, u8 *, 0x3A5) = 0;
        {
            u8 *p5 = arg0;
            u8 *p6 = arg0;
            u8 *p7 = arg0;
            for (i = 0; i < 8; i++) {
                *(f32 *)(p5 + 0x244) = *(f32 *)(arg0 + 0x80);
                *(f32 *)(p5 + 0x248) = *(f32 *)(arg0 + 0x84);
                *(f32 *)(p5 + 0x24C) = *(f32 *)(arg0 + 0x88);
                *(s16 *)(p6 + 0x304) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
                *(s16 *)(p6 + 0x306) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
                *(s16 *)(p6 + 0x308) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
                *(f32 *)(p7 + 0x364) = *(f32 *)(arg0 + 0x184);
                *(f32 *)(p5 + 0x250) = *(f32 *)(arg0 + 0x80);
                *(f32 *)(p5 + 0x254) = *(f32 *)(arg0 + 0x84);
                *(f32 *)(p5 + 0x258) = *(f32 *)(arg0 + 0x88);
                p5 += 0x18;
                *(s16 *)(p6 + 0x30A) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
                *(s16 *)(p6 + 0x30C) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
                *(s16 *)(p6 + 0x30E) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
                p6 += 0xC;
                *(f32 *)(p7 + 0x368) = *(f32 *)(arg0 + 0x184);
                p7 += 8;
            }
        }
        M2C_FIELD(arg0, u16 *, 0x100) = M2C_FIELD(arg0, u16 *, 0x100) | 0x1000;
        goto end;

    case 1:
        if (M2C_FIELD(arg0, s32 *, 0x1F8) < 0x4000) {
            *(f32 *)(arg0 + 0x244) = *(f32 *)(arg0 + 0x80);
            *(f32 *)(arg0 + 0x248) = *(f32 *)(arg0 + 0x84);
            *(f32 *)(arg0 + 0x24C) = *(f32 *)(arg0 + 0x88);
            *(s16 *)(arg0 + 0x304) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
            *(s16 *)(arg0 + 0x306) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
            *(s16 *)(arg0 + 0x308) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
            M2C_FIELD(arg0, s32 *, 0x1F8) =
                (s32)(lbl_12_rodata_27C * (lbl_12_rodata_280 * lbl_80385B08) +
                      (f32)M2C_FIELD(arg0, s32 *, 0x1F8));
            *(f32 *)(arg0 + 0x1F4) = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x1F8));
            fn_80106FBC(frame + 0x1D0);
            *(s16 *)(frame + 0xAC) = (s16)M2C_FIELD(frame, s32 *, 0x1F0);
            *(s16 *)(frame + 0xAE) = (s16)M2C_FIELD(frame, s32 *, 0x1F4);
            *(s16 *)(frame + 0xB0) = (s16)M2C_FIELD(frame, s32 *, 0x1F8);
            *(s16 *)(frame + 0xB0) =
                (s16)((s16)M2C_FIELD(frame, s32 *, 0x1F8) +
                      M2C_FIELD(arg0, s32 *, 0x1F8));
            {
                f32 k = lbl_12_rodata_284 * *(f32 *)(arg0 + 0x1F4);
                s32 sgn = 1;
                if (lbl_80385AE0 & 1) {
                    sgn = -1;
                }
                *(f32 *)(frame + 0xCC) = *(f32 *)(&lbl_12_rodata_234);
                *(f32 *)(frame + 0xD0) = *(f32 *)(&lbl_12_rodata_234);
                *(f32 *)(frame + 0xC8) = k * (f32)sgn;
            }
            fn_8001295C(frame + 0x128, frame + 0xAC, 4);
            fn_800131C4(frame + 0xC8, frame + 0xC8, frame + 0x128);
            fn_8015D840(*(f32 *)(frame + 0xC8), *(f32 *)(frame + 0xCC),
                        *(f32 *)(frame + 0xD0));
            *(f32 *)(frame + 0xCC) = lbl_12_rodata_234;
            *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0xC8);
            *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0xCC);
            *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0xD0);
            {
                u8 *o = fn_8011497C();
                if (o != 0) {
                    fn_8015E8DC(arg0 + 0x3B0, o,
                                lbl_12_rodata_254 * lbl_80385B08);
                }
            }
            {
                u8 *p = arg0;
                for (i = 0; i < 2; i++) {
                    *(f32 *)(p + 0x244) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x248) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x24C) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x250) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x254) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x258) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x25C) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x260) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x264) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x268) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x26C) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x270) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x274) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x278) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x27C) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x280) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x284) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x288) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x28C) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x290) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x294) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x298) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x29C) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x2A0) += *(f32 *)(arg0 + 0x3B8);
                    p += 0x60;
                }
            }
            if ((s8)M2C_FIELD(arg0, u8 *, 0x3A5) > 1) {
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].x =
                    *(f32 *)(arg0 + 0x80);
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].y =
                    *(f32 *)(arg0 + 0x84);
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].z =
                    *(f32 *)(arg0 + 0x88);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][0] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x90);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][1] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x94);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][2] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x98);
                ((f32 *)(arg0 + 0x364))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)] =
                    *(f32 *)(arg0 + 0x184);
                M2C_FIELD(arg0, u8 *, 0x3A4) =
                    M2C_FIELD(arg0, u8 *, 0x3A4) + 1;
                if ((s8)M2C_FIELD(arg0, u8 *, 0x3A4) >= 0x10) {
                    M2C_FIELD(arg0, u8 *, 0x3A4) = 1;
                }
                M2C_FIELD(arg0, u8 *, 0x3A5) = 0;
            } else {
                M2C_FIELD(arg0, u8 *, 0x3A5) =
                    M2C_FIELD(arg0, u8 *, 0x3A5) + 1;
            }
            *(f32 *)(arg0 + 0x184) = lbl_12_rodata_240 - *(f32 *)(arg0 + 0x1F4);
            *(f32 *)(arg0 + 0x364) += lbl_12_rodata_280 * lbl_80385B08;
            if (*(f32 *)(arg0 + 0x364) > lbl_12_rodata_288) {
                *(f32 *)(arg0 + 0x364) = lbl_12_rodata_288;
            }
        } else {
            *(f32 *)(arg0 + 0x184) = lbl_12_rodata_240;
            M2C_FIELD(arg0, s32 *, 0x1F8) = 0x4000;
            *(f32 *)(arg0 + 0x1F4) = lbl_12_rodata_234;
            M2C_FIELD(arg0, u8 *, 0x1F0) = 2;
            M2C_FIELD(arg0, u16 *, 6) = M2C_FIELD(arg0, u16 *, 6) | 2;
            if (mask != 0) {
                for (i = 0; i < 2; i++) {
                    if (mask & (1 << i)) {
                        M2C_FIELD((((Entry *)(arg0 + 0x234))[i].p), u16 *, 6) =
                            M2C_FIELD((((Entry *)(arg0 + 0x234))[i].p), u16 *, 6) | 2;
                    }
                }
            }
            M2C_FIELD(frame, s32 *, 0xA4) = M2C_FIELD(lbl_12_rodata_214, s32 *, 0);
            M2C_FIELD(frame, u16 *, 0xA8) =
                M2C_FIELD(lbl_12_rodata_214, u16 *, 4);
            fn_800D335C(frame + 0x54, arg0 + 0x1FC, arg0, 0x111, 0, frame + 0xA4,
                        0, 1, lbl_12_rodata_28C);
            M2C_FIELD(frame, s32 *, 0x4C) = M2C_FIELD(arg0, s32 *, 0x1FC);
            M2C_FIELD(frame, s32 *, 0x50) = M2C_FIELD(arg0, s32 *, 0x200);
            fn_800D1B50(frame + 0x4C, 2, lbl_12_data_310, 0, 0);
            M2C_FIELD(frame, s32 *, 0x44) = M2C_FIELD(arg0, s32 *, 0x1FC);
            M2C_FIELD(frame, s32 *, 0x48) = M2C_FIELD(arg0, s32 *, 0x200);
            fn_800D2EF8(frame + 0x44, arg0 + 0x40);
            M2C_FIELD(frame, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x1FC);
            M2C_FIELD(frame, s32 *, 0x40) = M2C_FIELD(arg0, s32 *, 0x200);
            fn_800D32DC(frame + 0x3C, 1, lbl_12_rodata_234, lbl_12_rodata_234);
        }
        goto end;

    case 2:
        *(f32 *)(arg0 + 0x180) += lbl_12_rodata_238 * (lbl_12_rodata_290 *
                                                       lbl_80385B08);
        if (*(f32 *)(arg0 + 0x180) > lbl_12_rodata_290) {
            *(f32 *)(arg0 + 0x180) = lbl_12_rodata_234;
            M2C_FIELD(arg0, u8 *, 0x1F0) = 3;
            M2C_FIELD(((Entry *)(arg0 + 0x234))[1].p, s32 *, 0x34) = 1;
            M2C_FIELD(((Entry *)(arg0 + 0x234))[0].p, s32 *, 0x34) = 1;
        }
        goto end;

    case 3:
        if (M2C_FIELD(((Entry *)(arg0 + 0x234))[(mask & 1) ^ 1].p, s32 *, 0x34) ==
            3) {
            M2C_FIELD(arg0, u8 *, 0x1F0) = 5;
            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_234;
            M2C_FIELD(arg0, u8 *, 0x1F1) = 6;
        }
        goto end;

    case 4:
        *(f32 *)(arg0 + 0x180) = lbl_12_rodata_234;
        *(f32 *)(arg0 + 0x11C) += lbl_80385B08;
        if (*(f32 *)(arg0 + 0x11C) > lbl_12_rodata_240) {
            M2C_FIELD(arg0, u8 *, 0x1F1) = M2C_FIELD(arg0, u8 *, 0x1F1) - 1;
            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_234;
        }
        if ((s8)M2C_FIELD(arg0, u8 *, 0x1F1) <= 0) {
            M2C_FIELD(arg0, u8 *, 0x1F0) = 6;
        }
        goto end;

    case 5:
        *(f32 *)(arg0 + 0x180) = lbl_12_rodata_234;
        *(f32 *)(arg0 + 0x11C) -= lbl_80385B08;
        if (*(f32 *)(arg0 + 0x11C) <= lbl_12_rodata_234) {
            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_234;
            if (mask != 0) {
                for (i = 0; i < 2; i++) {
                    if (mask & (1 << i)) {
                        u8 *o = (((Entry *)(arg0 + 0x234))[i].p);
                        s32 v = M2C_FIELD(o, s32 *, 0x34);
                        if (v == 3) {
                            M2C_FIELD(o, s32 *, 0x34) = 5;
                            M2C_FIELD(arg0, u8 *, 0x1F1) =
                                M2C_FIELD(arg0, u8 *, 0x1F1) - 1;
                        } else if (v == 6) {
                            M2C_FIELD(o, s32 *, 0x34) = 3;
                            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_254;
                            if ((s8)M2C_FIELD(arg0, u8 *, 0x1F1) <= 0) {
                                M2C_FIELD(arg0, u8 *, 0x1F0) = 6;
                            }
                        }
                    }
                }
            }
        }
        goto end;

    case 6:
        *(f32 *)(arg0 + 0x180) += lbl_12_rodata_238 * (lbl_12_rodata_290 *
                                                       lbl_80385B08);
        if (*(f32 *)(arg0 + 0x180) > lbl_12_rodata_294) {
            fn_800D335C(frame + 0x34, lbl_80386170, arg0, 0x11B, 0, 0, 0, 1,
                        lbl_12_rodata_25C);
            M2C_FIELD(frame, s32 *, 0x2C) = M2C_FIELD(lbl_80386170, s32 *, 0);
            M2C_FIELD(frame, s32 *, 0x30) = M2C_FIELD(lbl_80386170, s32 *, 4);
            fn_800D2D78(frame + 0x2C, arg0 + 0x210);
            M2C_FIELD(frame, s32 *, 0x24) = M2C_FIELD(lbl_80386170, s32 *, 0);
            M2C_FIELD(frame, s32 *, 0x28) = M2C_FIELD(lbl_80386170, s32 *, 4);
            fn_800D23DC(frame + 0x24, lbl_12_rodata_244);
            {
            g = (u32 *)lbl_80386170;
            s = (f32 *)&lbl_12_rodata_240;
            for (i = 0; i < 3; i++) {
                u8 *o;
                u8 *q;
                u8 ok;
                fn_800D335C(frame + 0x1C, g, arg0, 0x2A0, 0, 0, 0, 1,
                            *s);
                q = (u8 *)g[0];
                ok = 0;
                if ((q != 0) &&
                    (*(u32 *)q == g[1])) {
                    ok = 1;
                }
                if (!ok) {
                    continue;
                }
                M2C_FIELD(frame, s32 *, 0x14) = M2C_FIELD(lbl_80386170, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0x18) = M2C_FIELD(lbl_80386170, s32 *, 4);
                fn_800D2D78(frame + 0x14, arg0 + 0x210);
                {
                    f32 t3 = (lbl_12_rodata_260 * (f32)fn_801F9500()) /
                             lbl_12_rodata_264;
                    M2C_FIELD(frame, s32 *, 0xC) =
                        M2C_FIELD(lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0x10) =
                        M2C_FIELD(lbl_80386170, s32 *, 4);
                    fn_800D2718(frame + 0xC,
                                (lbl_12_rodata_260 * (f32)i + lbl_12_rodata_268) +
                                    (lbl_12_rodata_234 + t3));
                }
                M2C_FIELD(frame, s32 *, 0xD4) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0xD8) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 4);
                M2C_FIELD(frame, s32 *, 0xDC) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 8);
                M2C_FIELD(frame, s32 *, 0xE0) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 0xC);
                M2C_FIELD(frame, s32 *, 0xE4) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 0x10);
                M2C_FIELD(frame, s32 *, 0xE8) =
                    M2C_FIELD(lbl_12_rodata_21C, s32 *, 0x14);
                r2 = (*(f32 *)(&lbl_12_rodata_234)) +
                     (lbl_12_rodata_25C * (f32)fn_801F9500()) /
                         lbl_12_rodata_264;
                t31 = lbl_12_rodata_270 * (f32)(i * i) + lbl_12_rodata_26C;
                *(f32 *)(frame + 0xD4) = -(t31 + r2);
                *(f32 *)(frame + 0xE0) = t31 + (lbl_12_rodata_234 +
                    (lbl_12_rodata_25C * (f32)fn_801F9500()) /
                        lbl_12_rodata_264);
                q = (u8 *)g[0];
                ok = 0;
                if ((q != 0) &&
                    (*(u32 *)q == g[1])) {
                    ok = 1;
                }
                q = ok ? q : 0;
                o = (u8 *)M2C_FIELD(q, u32 *, 0x1D8);
                fn_800EFBD0(o, 3, lbl_12_rodata_238, lbl_12_rodata_274);
                fn_800EF1A0(o, 2, frame + 0xD4, 7, 1, lbl_12_rodata_26C);
                fn_800EF830(o, 3, lbl_12_rodata_254, lbl_12_rodata_278);
                M2C_FIELD(*(u8 **)o, void (**)(void *, s32, s32, s32, s32),
                          0x1C)(o, 0xFF, 0xFF, 0x6E, 0xFF);
            }
            }
            M2C_FIELD(arg0, u8 *, 0x1F0) = 9;
            M2C_FIELD(arg0, s32 *, 0x1F8) = 0x4000;
            M2C_FIELD(arg0, u8 *, 0x3A4) = 1;
            M2C_FIELD(arg0, u8 *, 0x3A5) = 0;
            {
                u8 *p5 = arg0;
                u8 *p6 = arg0;
                u8 *p7 = arg0;
                for (i = 0; i < 8; i++) {
                    *(f32 *)(p5 + 0x244) = *(f32 *)(arg0 + 0x80);
                    *(f32 *)(p5 + 0x248) = *(f32 *)(arg0 + 0x84);
                    *(f32 *)(p5 + 0x24C) = *(f32 *)(arg0 + 0x88);
                    *(s16 *)(p6 + 0x304) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
                    *(s16 *)(p6 + 0x306) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
                    *(s16 *)(p6 + 0x308) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
                    *(f32 *)(p7 + 0x364) = *(f32 *)(arg0 + 0x184);
                    *(f32 *)(p5 + 0x250) = *(f32 *)(arg0 + 0x80);
                    *(f32 *)(p5 + 0x254) = *(f32 *)(arg0 + 0x84);
                    *(f32 *)(p5 + 0x258) = *(f32 *)(arg0 + 0x88);
                    p5 += 0x18;
                    *(s16 *)(p6 + 0x30A) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
                    *(s16 *)(p6 + 0x30C) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
                    *(s16 *)(p6 + 0x30E) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
                    p6 += 0xC;
                    *(f32 *)(p7 + 0x368) = *(f32 *)(arg0 + 0x184);
                    p7 += 8;
                }
            }
            *(f32 *)(arg0 + 0x364) = lbl_12_rodata_240;
            M2C_FIELD(arg0, u16 *, 6) = M2C_FIELD(arg0, u16 *, 6) & ~2;
            if (mask != 0) {
                for (i = 0; i < 2; i++) {
                    if (mask & (1 << i)) {
                        M2C_FIELD((((Entry *)(arg0 + 0x234))[i].p), u16 *, 6) =
                            M2C_FIELD((((Entry *)(arg0 + 0x234))[i].p), u16 *, 6) & ~2;
                    }
                }
            }
            okx = 0;
            if ((M2C_FIELD(arg0, u32 **, 0x1FC) != 0) &&
                (*(u32 *)M2C_FIELD(arg0, u32 **, 0x1FC) ==
                 M2C_FIELD(arg0, u32 *, 0x200))) {
                okx = 1;
            }
            if (okx) {
                fn_800D31D8(arg0 + 0x1FC, 1, lbl_12_rodata_250);
            }
        }
        goto end;

    case 7:
        if (M2C_FIELD(arg0, u16 *, 8) == 0) {
            M2C_FIELD(arg0, u8 *, 0x1F0) = 8;
        }
        goto end;


    case 9:
        *(f32 *)(arg0 + 0x180) -= lbl_12_rodata_290 * lbl_80385B08;
        if (*(f32 *)(arg0 + 0x180) <= lbl_12_rodata_234) {
            *(f32 *)(arg0 + 0x180) = lbl_12_rodata_234;
        }
        if (M2C_FIELD(arg0, s32 *, 0x1F8) > 0) {
            *(f32 *)(arg0 + 0x244) = *(f32 *)(arg0 + 0x80);
            *(f32 *)(arg0 + 0x248) = *(f32 *)(arg0 + 0x84);
            *(f32 *)(arg0 + 0x24C) = *(f32 *)(arg0 + 0x88);
            *(s16 *)(arg0 + 0x304) = (s16)M2C_FIELD(arg0, s32 *, 0x90);
            *(s16 *)(arg0 + 0x306) = (s16)M2C_FIELD(arg0, s32 *, 0x94);
            *(s16 *)(arg0 + 0x308) = (s16)M2C_FIELD(arg0, s32 *, 0x98);
            M2C_FIELD(arg0, s32 *, 0x1F8) =
                (s32)((f32)M2C_FIELD(arg0, s32 *, 0x1F8) -
                      lbl_12_rodata_27C * (lbl_12_rodata_280 * lbl_80385B08));
            if (M2C_FIELD(arg0, s32 *, 0x1F8) < 0) {
                M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
            }
            *(f32 *)(arg0 + 0x1F4) = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x1F8));
            fn_80106FBC(frame + 0x150);
            *(s16 *)(frame + 0x9C) = (s16)M2C_FIELD(frame, s32 *, 0x170);
            *(s16 *)(frame + 0x9E) = (s16)M2C_FIELD(frame, s32 *, 0x174);
            *(s16 *)(frame + 0xA0) = (s16)M2C_FIELD(frame, s32 *, 0x178);
            *(s16 *)(frame + 0xA0) =
                (s16)((s16)M2C_FIELD(frame, s32 *, 0x178) -
                      M2C_FIELD(arg0, s32 *, 0x1F8));
            {
                f32 k = lbl_12_rodata_284 * *(f32 *)(arg0 + 0x1F4);
                s32 sgn = 1;
                if (lbl_80385AE0 & 1) {
                    sgn = -1;
                }
                *(f32 *)(frame + 0xC0) = *(f32 *)(&lbl_12_rodata_234);
                *(f32 *)(frame + 0xC4) = *(f32 *)(&lbl_12_rodata_234);
                *(f32 *)(frame + 0xBC) = k * (f32)sgn;
            }
            fn_8001295C(frame + 0x104, frame + 0x9C, 4);
            fn_800131C4(frame + 0xBC, frame + 0xBC, frame + 0x104);
            fn_8015D840(*(f32 *)(frame + 0xBC), *(f32 *)(frame + 0xC0),
                        *(f32 *)(frame + 0xC4));
            *(f32 *)(frame + 0xC0) = lbl_12_rodata_234;
            *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0xBC);
            *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0xC0);
            *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0xC4);
            {
                u8 *o = fn_8011497C();
                if (o != 0) {
                    fn_8015E8DC(arg0 + 0x3B0, o,
                                lbl_12_rodata_254 * lbl_80385B08);
                }
            }
            {
                u8 *p = arg0;
                for (i = 0; i < 2; i++) {
                    *(f32 *)(p + 0x244) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x248) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x24C) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x250) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x254) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x258) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x25C) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x260) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x264) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x268) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x26C) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x270) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x274) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x278) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x27C) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x280) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x284) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x288) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x28C) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x290) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x294) += *(f32 *)(arg0 + 0x3B8);
                    *(f32 *)(p + 0x298) += *(f32 *)(arg0 + 0x3B0);
                    *(f32 *)(p + 0x29C) += *(f32 *)(arg0 + 0x3B4);
                    *(f32 *)(p + 0x2A0) += *(f32 *)(arg0 + 0x3B8);
                    p += 0x60;
                }
            }
            if ((s8)M2C_FIELD(arg0, u8 *, 0x3A5) > 1) {
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].x =
                    *(f32 *)(arg0 + 0x80);
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].y =
                    *(f32 *)(arg0 + 0x84);
                ((Vec3 *)(arg0 + 0x244))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)].z =
                    *(f32 *)(arg0 + 0x88);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][0] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x90);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][1] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x94);
                ((s16(*)[3])(arg0 + 0x304))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)][2] =
                    (s16)M2C_FIELD(arg0, s32 *, 0x98);
                ((f32 *)(arg0 + 0x364))[(s8)M2C_FIELD(arg0, u8 *, 0x3A4)] =
                    *(f32 *)(arg0 + 0x184);
                M2C_FIELD(arg0, u8 *, 0x3A4) =
                    M2C_FIELD(arg0, u8 *, 0x3A4) + 1;
                if ((s8)M2C_FIELD(arg0, u8 *, 0x3A4) >= 0x10) {
                    M2C_FIELD(arg0, u8 *, 0x3A4) = 1;
                }
                M2C_FIELD(arg0, u8 *, 0x3A5) = 0;
            } else {
                M2C_FIELD(arg0, u8 *, 0x3A5) =
                    M2C_FIELD(arg0, u8 *, 0x3A5) + 1;
            }
            *(f32 *)(arg0 + 0x184) = lbl_12_rodata_240 - *(f32 *)(arg0 + 0x1F4);
            *(f32 *)(arg0 + 0x364) -= lbl_12_rodata_280 * lbl_80385B08;
            if (*(f32 *)(arg0 + 0x364) > *(f32 *)(arg0 + 0x184)) {
                *(f32 *)(arg0 + 0x364) = *(f32 *)(arg0 + 0x184);
            }
            if (*(f32 *)(arg0 + 0x364) < lbl_12_rodata_234) {
                *(f32 *)(arg0 + 0x364) = lbl_12_rodata_234;
            }
        } else {
            M2C_FIELD(arg0, u8 *, 0x1F0) = 8;
            M2C_FIELD(arg0, u16 *, 0x100) =
                M2C_FIELD(arg0, u16 *, 0x100) | 0x4000;
        }
        goto end;

    default:
        goto cleanup;
    }

cleanup:
    if (M2C_FIELD(arg0, u16 *, 8) != 0) {
        fn_8003CE84(lbl_802B2900, arg0);
    }
    fn_8003CFD0(lbl_802B2900, arg0);
    goto done;

cleanup2:
    if (M2C_FIELD(arg0, u16 *, 8) != 0) {
        fn_8003CE84(lbl_802B2900, arg0);
    }
    fn_8003CFD0(lbl_802B2900, arg0);
    goto done;

end:
    fn_8015E8DC(arg0 + 0x110, arg0 + 0x110, lbl_12_rodata_250);
done:
    ;
}

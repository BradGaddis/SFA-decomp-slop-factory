#include "types.h"

extern "C" {
extern u8 lbl_8029B2F0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B8A00[];
extern s32 lbl_80385194;
extern f32 lbl_80385B00;
extern s32 lbl_80385C00;
extern s16 lbl_80385DC8;
extern s32 lbl_80385DCC;
extern u8 *lbl_80385DD0;
extern f32 lbl_80385D94;
extern s16 lbl_80385D98;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DE0;
extern f32 lbl_80385DE8;
extern s32 lbl_80385E3C;
extern s32 lbl_80385E40;
extern s16 lbl_80385E68;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DFC;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E28;
extern const f64 lbl_80387E30;
extern const f64 lbl_80387E38;
extern const f32 lbl_80387E44;
extern const f32 lbl_80387EB8;
extern const f32 lbl_80387F4C;
extern const f32 lbl_80387FBC;
extern const f32 lbl_80387FC0;
extern const f32 lbl_80387FC4;

void fn_80067EA4(void);
s32 fn_80067DF4(s32, u32, s32);
void fn_800139B8(s32, s32, s32, s32);
void fn_80014854(void *);
f32 fn_8015F068(s32);
void fn_80074800(s32);
void fn_80077084(f32, f32, f32, f32, f32);
void fn_80076DC0(s32, s32, f32, f32, f32, f32);
void fn_80071F6C(void);
}

extern "C" u32 fn_80071874(void) {
    u8 *base = lbl_802B8A00;
    u32 flags;
    u8 *p;
    s16 *tp;
    s32 i;
    s32 n;
    u8 *q;
    s32 off;

    if (lbl_80385DCC < 0 || lbl_80385DCC > 0x20) {
        return -1;
    }
    p = lbl_80385DD0;
    if (p == NULL) {
        return -1;
    }
    flags = 0;
    {
        s32 lo;
        s32 hi;
        s32 mode;

        if (lbl_802A2B60[0x13E] == 8) {
            lo = 2;
            hi = 4;
        } else {
            lo = 1;
            hi = 3;
        }
        mode = lbl_802A2B60[0x153];
        if (mode <= lo) {
            flags = flags | 0x100;
        } else {
            flags = flags | 0x200;
        }
        if (mode >= hi) {
            flags = flags | 0x40;
        }
        {
            s32 z;

            tp = (s16 *) (base + 0x45E0);
            for (z = 0; z < 0x40; z++) {
                tp[z] = 0;
            }
        }
        lbl_80385E3C = 0;
        fn_80067EA4();
        lbl_80385D94 = *(f32 *) (p + 0x34);
        lbl_80385D98 = *(s16 *) (p + 0x3C);
    }
    {
        s16 v = *(s16 *) (p + 0x3E);

        if (v >= 0) {
            fn_80067DF4(v, 0, 0x400);
        }
    }
    {
        u8 *rec = *(u8 **) (p + 0x10);

        while (*(s16 *) rec >= 0) {
            s16 id = *(s16 *) rec;

            if ((*(s16 *) (rec + 4) & flags) == 0) {
                fn_80067DF4(id, 0, *(s16 *) (rec + 2));
            }
            rec += 6;
        }
    }
    i = 0;
    q = *(u8 **) (p + 8);
    off = i;
    n = 0;
    while (*(s16 *) q >= 0 && i < 0x40) {
        *tp = n;
        if ((*(s16 *) (q + 8) & flags) == 0 && *(s16 *) (q + 0xA) >= 0
            && *(u32 *) (q + 0x14) != 0) {
            if (*(u32 *) (q + 0x18) != 0) {
                s32 cnt;
                s32 jo;
                s32 ko;
                u8 *row;

                row = base + 0x260;
                cnt = 0;
                row += off;
                while (cnt < *(s16 *) (q + 0x12) && n < 0x168) {
                    fn_800139B8((s32) row, (s32) (*(u32 *) (q + 0x18) + cnt * 6),
                                2, (s32) (*(u32 *) (q + 0x14) + cnt * 0xC));
                    if ((*(s16 *) (q + 8) & 0x1000) == 0) {
                        fn_80067DF4(*(s16 *) (q + 0xA), (u32) row,
                                    *(s16 *) (q + 0xC));
                    }
                    cnt += 1;
                    row += 0x30;
                    n += 1;
                    off += 0x30;
                }
            } else {
                s32 cnt;
                s32 jo;
                u8 *row;

                row = base + 0x260;
                cnt = 0;
                row += off;
                while (cnt < *(s16 *) (q + 0x12) && n < 0x168) {
                    fn_80014854(row);
                    *(f32 *) (row + 0x24) =
                        *(f32 *) (*(u32 *) (q + 0x14) + cnt * 0xC);
                    *(f32 *) (row + 0x28) =
                        *(f32 *) (*(u32 *) (q + 0x14) + cnt * 0xC + 4);
                    *(f32 *) (row + 0x2C) =
                        *(f32 *) (*(u32 *) (q + 0x14) + cnt * 0xC + 8);
                    fn_80067DF4(*(s16 *) (q + 0xA), (u32) row,
                                *(s16 *) (q + 0xC));
                    cnt += 1;
                    row += 0x30;
                    n += 1;
                    off += 0x30;
                }
            }
        }
        tp += 1;
        i += 1;
        q += 0x30;
    }
    lbl_80385DC8 = n;
    {
        f32 *pa;
        f32 *pb;
        u8 *tbl;
        s32 i2;
        s32 idx;
        f32 f0;
        f32 f1;
        f32 f2;
        f32 f29;
        f32 f30;
        f32 f31;
        f32 f26;
        f32 f27;
        f32 f28;
        f64 f24;
        f64 f25;
        f32 rcp;

        f30 = lbl_80387E28;
        tbl = lbl_8029B2F0;
        f31 = lbl_80387DE8;
        pa = (f32 *) (base + 0x4660);
        f24 = lbl_80387E38;
        pb = (f32 *) (base + 0x4680);
        f25 = lbl_80387E30;
        i2 = 0;
        f26 = lbl_80387E14;
        f27 = lbl_80387DFC;
        f28 = lbl_80387DEC;
        do {
            f29 = *(f32 *) (lbl_80385DD0 + 0x2C);
            if (i2 >= 0 && i2 < 4) {
                idx = lbl_80385194 - 1;
            } else {
                idx = 0;
            }
            f1 = lbl_80385B00 - f31;
            f2 = *(f32 *) (lbl_80385DD0 + 0x40 + (idx & 3) * 4);
            f0 = lbl_80385DE0;
            f29 = f29 * f2;
            f1 = f30 * f1 + f31;
            f29 = f29 * f1;
            f29 = f29 * f0;
            f1 = fn_8015F068(*(s16 *) (tbl + 0x14) >> 1);
            rcp = __fres((f32) (f24 * (f64) __fabs(f1) + f25));
            f1 = fn_8015F068(0xE38);
            *pa++ = f29 * (rcp * (f26 * f1 + f27));
            if (i2 >= 0 && i2 < 4) {
                idx = lbl_80385194 - 1;
            } else {
                idx = 0;
            }
            f0 = *(f32 *) (tbl + 4) - *(f32 *) (lbl_80385DD0 + 0x38);
            if (f0 < f28) {
                f0 = f28;
            }
            i2 += 1;
            tbl += 0xBC;
            *pb++ = f0 * *(f32 *) (lbl_80385DD0 + 0x30)
                        * *(f32 *) (lbl_80385DD0 + 0x40 + (idx & 3) * 4)
                        * lbl_80385DE0;
        } while (i2 < 8);
        lbl_80385DD4 = *(f32 *) (base + 0x4660 + lbl_80385C00 * 4);
        lbl_80385DD8 = *(f32 *) (base + 0x4680 + lbl_80385C00 * 4);
    }
    lbl_80385DE0 = lbl_80387DE8;
    fn_80074800(lbl_80385DCC);
    switch (lbl_80385DCC) {
    case 8:
        fn_80077084(lbl_80387FBC, lbl_80387FBC, lbl_80387DE8, lbl_80387F4C,
                    lbl_80387EB8);
        break;
    case 7:
        fn_80076DC0(8, 4, lbl_80387FC0, lbl_80387FC4, lbl_80387E44,
                    lbl_80387EB8);
        break;
    }
    p = *(u8 **) (p + 0x1C);
    lbl_80385E40 = 0;
    lbl_80385DE8 = -*(f32 *) (p + 0x30);
    fn_80071F6C();
    lbl_80385E68 = (lbl_802A2B60[0x13F] == 0) ? 1 : 0;
    return 0;
}

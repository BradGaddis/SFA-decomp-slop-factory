#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
} Ent;

extern u8 lbl_6_data_0[];
extern s16 lbl_8022BE10[];
extern u8 lbl_8022BE28[];

extern void fn_800A7208(s32);
extern u32 fn_8015FFD4(u32);
extern void fn_8_7CDC(void *, u32);
extern s32 fn_8009F84C(u32);
extern u32 fn_8009F818(u32, u32);
extern void fn_8017AF20(u32, s32, s32, s32);
extern void fn_80160A74(u32, s32, s32);
extern void fn_8018CF2C(u32, u32, void *);
extern void *fn_8_68C8(u32);
extern void fn_8_4D70(void *, void *);
extern void fn_8_4E04(void *);
extern void fn_8_4E54(void *, u32);
extern void fn_800A8D5C(s32);
extern void fn_800A6ECC(s32);
extern void fn_800A16B4(s32);
extern void fn_6_D27C(void);

void fn_6_CF40(u8 *p) {
    Ent *e = (Ent *) (p + 0x1D8);
    s32 n;
    s32 i;
    s32 k;
    u32 tmp;
    u8 *b = lbl_6_data_0;

    fn_800A7208(0);
    *(u32 *) (p + 0x40) = fn_8015FFD4(0x5000);
    fn_8_7CDC((void *) *(u32 *) (p + 0x40), 0x5000);
    n = fn_8009F84C(*(u32 *) (p + 0x48));

    for (i = 0; i < n; i++, e = (Ent *) ((u8 *) e + 0x14)) {
        *(u32 *) (p + 0x134) = fn_8009F818(*(u32 *) (p + 0x48), i);
        if (i == 0) {
            u32 /* add `extern f32 fn_8009F818(s32);` at file scope if retail shows a bare `bl` with no conversion */
 v = fn_8009F818(*(u32 *) (p + 0x134), 0);

            if (v > 1) {
                *(u32 *) (p + 0x2AC) = v;
                *(u32 *) (p + 0x2A0) = *(u32 *) (p + 0x48) + 0x500000;
                *(u32 *) (p + 0x2A4) = *(u32 *) (p + 0x2A0) + 0x2000;
                *(u32 *) (p + 0x2A8) = *(u32 *) (p + 0x2A4) + 0x4000;
                fn_8017AF20(fn_8009F818(*(u32 *) (p + 0x2AC), 0), 0, 0, 0xFA);
                {
                    s32 a = 2;
                    s32 b = 3;
                    s16 *pa = lbl_8022BE10;
                    s16 *pb = (s16 *) (lbl_8022BE28 + 0x18);

                    for (k = 0; k < 6; k++, a += 2, b += 2, pa += 2, pb += 2) {
                        fn_80160A74(fn_8009F818(*(u32 *) (p + 0x2AC), a), *pa, 0);
                        fn_80160A74(fn_8009F818(*(u32 *) (p + 0x2AC), b), *pb, 0);
                    }
                }
                fn_80160A74(fn_8009F818(*(u32 *) (p + 0x2AC), 1), 0x10064, 0);
            }
            if (fn_8009F818(*(u32 *) (p + 0x134), 1) > 1) {
                fn_8018CF2C(fn_8009F818(*(u32 *) (p + 0x134), 1),
                            fn_8009F818(*(u32 *) (p + 0x134), 2), &tmp);
            }
        } else {
            e->f4 = fn_8009F818(*(u32 *) (p + 0x134), 0);
            e->f0 = (u32) fn_8_68C8(e->f4);
            fn_8_4D70((void *) e->f0, (void *) fn_6_D27C);
            fn_8_4E04((void *) e->f0);
            fn_8_4E54((void *) e->f0, e->f8);
        }
        switch (i) {
        case 1:
            e->f10 = (u32) (b + 0x6C);
            e->fC = 10;
            break;
        case 2:
            e->f10 = (u32) (b + 0x1CC);
            e->fC = 3;
            break;
        case 3:
            e->f10 = (u32) (b + 0x10C);
            e->fC = 9;
            break;
        case 4:
            e->f10 = (u32) (b + 0x19C);
            e->fC = 3;
            break;
        case 5:
            e->f10 = (u32) (b + 0x1FC);
            e->fC = 5;
            break;
        case 6:
            e->f10 = (u32) (b + 0x24C);
            e->fC = 2;
            break;
        case 7:
            e->f10 = (u32) (b + 0x26C);
            e->fC = 0xD;
            break;
        case 8:
            e->f10 = (u32) (b + 0x33C);
            e->fC = 4;
            break;
        case 9:
            e->f10 = (u32) (b + 0x37C);
            e->fC = 0x1E;
            break;
        }
    }
    fn_800A8D5C(0);
    fn_800A6ECC(0);
    fn_800A16B4(0);
}

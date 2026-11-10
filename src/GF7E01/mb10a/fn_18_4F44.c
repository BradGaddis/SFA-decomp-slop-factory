#include "types.h"

extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void fn_8003D75C();
extern void *fn_8003D1D4();
extern void fn_8002010C();
extern s32 fn_80067D2C();

typedef struct {
    s32 kind0;   /* 0x00 */
    s32 mode0;   /* 0x04 */
    f32 x0;      /* 0x08 */
    f32 y0;      /* 0x0C */
    f32 z0;      /* 0x10 */
    u8 pad[0x28 - 0x14];
    s32 kind1;   /* 0x28 */
    s32 mode1;   /* 0x2C */
    f32 x1;      /* 0x30 */
    f32 y1;      /* 0x34 */
    f32 z1;      /* 0x38 */
} Cfg;

typedef struct {
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} Bit8;

__declspec(section ".data") extern Cfg lbl_18_data_14;
extern u8 lbl_802B2900;

void fn_18_4F44(s32 arg0) {
    u8 *p;
    Cfg *d;
    s32 k, m;

    p = (u8 *) fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x100);
    if (p != NULL) {
        fn_8002010C(p, 4, 0);
        d = &lbl_18_data_14;
        *(void **) (p + 0x24) = (void *) fn_8003D75C;
        *(void **) (p + 0x2C) = (void *) fn_18_5DA8;
        k = d->kind0;
        if (k >= 0) {
            *(s32 *) (p + 0xA8) = k;
        } else {
            *(s32 *) (p + 0xA8) = 0;
            *(void **) (p + 0x2C) = NULL;
            *(u16 *) (p + 6) &= 0xFFFE;
        }
        *(f32 *) (p + 0x80) = d->x0;
        *(f32 *) (p + 0x84) = d->y0;
        *(f32 *) (p + 0x88) = d->z0;
        *(s32 *) (p + 0x98) = 0;
        *(s32 *) (p + 0x94) = 0;
        *(s32 *) (p + 0x90) = 0;
        ((Bit8 *) (p + 0xB0))->b7 = 1;
        m = d->mode0;
        if (m < 0) {
            goto neg0;
        }
        if (m == 0x20D) {
            *(s16 *) (p + 0xDC) = fn_80067D2C(m, p, 0, p + 0x40, 0x1002);
        } else {
            *(s16 *) (p + 0xDC) = fn_80067D2C(m, p, 0, p + 0x40, 0x19FF);
            *(u16 *) (p + 0xC8) |= 0x2000;
        }
        *(void **) (p + 0x28) = (void *) fn_18_5E3C;
        goto after0;
    neg0:
        *(s16 *) (p + 0xDC) = -1;
    after0:
        *(void **) (p + 0xC4) = (void *) fn_18_5DF4;
        *(s8 *) (p + 0xCC) = 0x11;
    }
    if (p != NULL) {
        p = (u8 *) fn_8003D1D4(&lbl_802B2900, p, -1, 0x100);
        if (p != NULL) {
            fn_8002010C(p, 4, 0);
            d = &lbl_18_data_14;
            *(void **) (p + 0x24) = (void *) fn_8003D75C;
            *(void **) (p + 0x2C) = (void *) fn_18_5DA8;
            k = d->kind1;
            if (k >= 0) {
                *(s32 *) (p + 0xA8) = k;
            } else {
                *(s32 *) (p + 0xA8) = 0;
                *(void **) (p + 0x2C) = NULL;
                *(u16 *) (p + 6) &= 0xFFFE;
            }
            *(f32 *) (p + 0x80) = d->x1;
            *(f32 *) (p + 0x84) = d->y1;
            *(f32 *) (p + 0x88) = d->z1;
            *(s32 *) (p + 0x98) = 0;
            *(s32 *) (p + 0x94) = 0;
            *(s32 *) (p + 0x90) = 0;
            ((Bit8 *) (p + 0xB0))->b7 = 1;
            m = d->mode1;
            if (m < 0) {
                goto neg1;
            }
            if (m == 0x20D) {
                *(s16 *) (p + 0xDC) = fn_80067D2C(m, p, 0, p + 0x40, 0x1002);
            } else {
                *(s16 *) (p + 0xDC) = fn_80067D2C(m, p, 0, p + 0x40, 0x19FF);
                *(u16 *) (p + 0xC8) |= 0x2000;
            }
            *(void **) (p + 0x28) = (void *) fn_18_5E3C;
            goto after1;
        neg1:
            *(s16 *) (p + 0xDC) = -1;
        after1:
            *(void **) (p + 0xC4) = (void *) fn_18_5DF4;
            *(s8 *) (p + 0xCC) = 0x11;
        }
    }
}

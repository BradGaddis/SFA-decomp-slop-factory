#include "types.h"

typedef struct { u8 hi : 1; u8 lo : 7; } B0;

extern u8 lbl_802B2900[];
extern u8 lbl_12_data_220[];
extern u8 lbl_12_data_240[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_80067A14(s32);
extern void *fn_12_58E4(void *, s32, f32 *, s32, s32);
extern void fn_12_4114(void);
extern void fn_12_5544(void);
extern void fn_12_55B0(void);
extern void fn_12_53A4(void);

void *fn_12_3F10(s32 arg0) {
    u8 *p = (u8 *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x380);

    if (p != 0) {
        u8 *q;
        u8 *a;
        u8 *b;
        u8 *r;
        s32 i;
        u32 k;
        s32 t;
        f32 d[3];

        q = p;
        fn_8002010C(p, 1, 0);
        *(u32 *) (p + 0x20) = (u32) fn_12_4114;
        *(u32 *) (p + 0x24) = (u32) fn_12_55B0;
        *(u32 *) (p + 0x28) = (u32) fn_12_5544;
        *(u32 *) (p + 0x2C) = (u32) fn_12_53A4;
        a = lbl_12_data_220;
        i = 0;
        ((B0 *) (p + 0xB0))->hi = 1;
        *(u8 *) (p + 0xAC) = 2;
        *(u32 *) (p + 0x34) = 0xFFFFFFFF;
        *(u8 *) (p + 0x378) = 2;
        while (i < *(s8 *) (p + 0x378)) {
            memcpy(q, p, 0xC0);
            i++;
            *(u32 *) (q + 0xA8) = *(s16 *) a;
            *(f32 *) (q + 0x80) = *(f32 *) (a + 4);
            *(f32 *) (q + 0x84) = *(f32 *) (a + 8);
            *(f32 *) (q + 0x88) = *(f32 *) (a + 0xC);
            a += 0x10;
            q += 0xC0;
        }
        *(u32 *) (p + 0x34) = (u32) fn_80067D2C(0x226, p, 0, p + 0x40, 0x1801);
        t = *(s32 *) (p + 0x34);
        if (t >= 0) {
            fn_80067A14(t);
        }
        *(s32 *) (p + 0x368) = arg0;
        b = lbl_12_data_240;
        q = p;
        k = 0;
        *(u32 *) (p + 0x36C) = *(u32 *) arg0;
        a = lbl_12_data_220;
        do {
            d[0] = *(f32 *) (b + 4) - *(f32 *) (a + 4);
            d[1] = *(f32 *) (b + 8) - *(f32 *) (a + 8);
            d[2] = *(f32 *) (b + 0xC) - *(f32 *) (a + 0xC);
            *(u32 *) (q + 0x328) = (u32) fn_12_58E4(p, *(s16 *) b, d, 0, 0);
            r = *(u8 **) (q + 0x328);
            if (r != 0) {
                *(u32 *) (q + 0x32C) = *(u32 *) r;
            }
            *(u32 *) (q + 0x330) = (u32) fn_12_58E4(p, *(s16 *) b, d, 1, 0);
            r = *(u8 **) (q + 0x330);
            if (r != 0) {
                *(u32 *) (q + 0x334) = *(u32 *) r;
            }
            k++;
            q += 0x10;
            b += 0x10;
        } while (k < 4);
    }
    return p;
}

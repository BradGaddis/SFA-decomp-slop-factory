#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_12_data_190[];
extern u8 lbl_12_data_1B0[];
extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_250;

typedef struct {
    u8 hi : 1;
    u8 lo : 7;
} B0;

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_12_45A8(void);
extern void fn_12_55B0(void);
extern void fn_12_5544(void);
extern void fn_12_53A4(void);
extern void *memcpy(void *, void *, u32);
extern s32 fn_80067D2C(s32, void *, void *, s32, s32);
extern void fn_80067A14(s32);
extern void *fn_12_58E4(void *, s32, f32 *, s32, s32);

void *fn_12_4328(s32 arg0, s32 arg1) {
    u8 *p;
    u8 *q;
    u8 *n;
    u8 *m;
    u8 *t;
    f32 d[3];
    u32 i;
    s32 mask5;
    s32 mask4;

    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x380);
    if (p != 0) {
        q = p;
        fn_8002010C(p, 1, 0);
        *(u32 *) (p + 0x20) = (u32) fn_12_45A8;
        *(u32 *) (p + 0x24) = (u32) fn_12_55B0;
        *(u32 *) (p + 0x28) = (u32) fn_12_5544;
        *(u32 *) (p + 0x2C) = (u32) fn_12_53A4;
        ((B0 *) (p + 0xB0))->hi = 1;
        *(u8 *) (p + 0xAC) = 2;
        if (arg1 != 0) {
            if (arg1 & 1) {
                *(u32 *) (p + 0x94) += 0x8000;
            }
            if (arg1 & 2) {
                *(u32 *) (p + 0x90) += 0x8000;
            }
            if (arg1 & 4) {
                *(u32 *) (p + 0x98) += 0x8000;
            }
        }
        *(u32 *) (p + 0x34) = -1;
        n = lbl_12_data_190;
        mask5 = arg1 & 5;
        mask4 = arg1 & 4;
        *(u32 *) (p + 0x370) = *(u32 *) (p + 0x10) + 0x230;
        *(u8 *) (p + 0x378) = 2;
        i = 0;
        while ((s32) i < (s8) * (u8 *) (p + 0x378)) {
            memcpy(q, p, 0xC0);
            *(u32 *) (q + 0xA8) = *(s16 *) (n + 0);
            *(f32 *) (q + 0x80) = *(f32 *) (n + 4) *
                                  (mask5 ? lbl_12_rodata_250
                                         : lbl_12_rodata_240);
            *(f32 *) (q + 0x84) = *(f32 *) (n + 8) *
                                  (mask4 ? lbl_12_rodata_250
                                         : lbl_12_rodata_240);
            i++;
            *(f32 *) (q + 0x88) = *(f32 *) (n + 0xC);
            n += 0x10;
            q += 0xC0;
        }
        *(u32 *) (p + 0x34) = (u32) fn_80067D2C(0x228, p, p + 0x40, 0, 0x1801);
        if ((s32) *(u32 *) (p + 0x34) >= 0) {
            fn_80067A14(*(u32 *) (p + 0x34));
        }
        *(u32 *) (p + 0x368) = arg0;
        m = lbl_12_data_1B0;
        q = p;
        *(u32 *) (p + 0x36C) = *(u32 *) arg0;
        t = lbl_12_data_190;
        i = 0;
        do {
            d[0] = *(f32 *) (m + 4) - *(f32 *) (t + 4);
            d[1] = *(f32 *) (m + 8) - *(f32 *) (t + 8);
            d[2] = *(f32 *) (m + 0xC) - *(f32 *) (t + 0xC);
            *(u32 *) (q + 0x328) =
                (u32) fn_12_58E4(p, *(s16 *) (m + 0), d, 0, 0);
            if (*(u32 *) (q + 0x328) != 0) {
                *(u32 *) (q + 0x32C) = *(u32 *) *(u32 *) (q + 0x328);
            }
            i++;
            m += 0x10;
            q += 8;
        } while (i < 4);
    }
    return p;
}

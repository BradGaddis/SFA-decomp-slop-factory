#include "types.h"

typedef struct {
    u8 hi : 1;
    u8 lo : 7;
} B0;

extern u8 lbl_802B2900[];
extern u8 lbl_12_data_140[];
extern u8 lbl_12_data_180[];
extern const f32 lbl_12_rodata_234;
extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_250;
extern const f32 lbl_12_rodata_28C;
extern const f32 lbl_12_rodata_2E8;
extern const f32 lbl_12_rodata_2EC;

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void *memcpy(void *, void *, u32);
extern s32 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_80067A14(s32);
extern void fn_800D335C(void *, void *, void *, u32, void *, void *,
                         u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, u32, f32, f32);
extern void *fn_12_58E4(void *, s32, f32 *, s32, s32);
extern void fn_12_4CC4(void);
extern void fn_12_55B0(void);
extern void fn_12_5544(void);
extern void fn_12_53A4(void);

void *fn_12_4970(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    u8 *a;
    u8 *b;
    u8 *r;
    f32 fv[3];
    s16 sv[3];
    volatile u32 o[2];
    u32 out[2];
    u32 v[2];
    u32 w[2];
    f32 d[3];
    s32 sel;
    s32 i;
    s32 mask5;
    s32 mask4;
    s32 id;

    p = fn_8003D1D4(lbl_802B2900, (s32) arg0, -1, 0x380);
    if (p != 0) {
        q = p;
        fn_8002010C(p, 1, 0);
        *(u32 *) (p + 0x20) = (u32) fn_12_4CC4;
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
        *(u32 *) (p + 0x34) = 0xFFFFFFFF;
        a = lbl_12_data_140;
        mask5 = arg1 & 5;
        *(u8 *) (p + 0x37A) = (u8) arg2;
        mask4 = arg1 & 4;
        i = 0;
        *(u32 *) (p + 0x370) = *(u32 *) (p + 0x10) + 0x230;
        *(u8 *) (p + 0x378) = 4;
        while ((s32) i < (s8) * (u8 *) (p + 0x378)) {
            memcpy(q, p, 0xC0);
            *(u32 *) (q + 0xA8) = *(s16 *) a;
            *(f32 *) (q + 0x80) = *(f32 *) (a + 4) *
                                  (mask5 ? lbl_12_rodata_250
                                         : lbl_12_rodata_240);
            *(f32 *) (q + 0x84) = *(f32 *) (a + 8) *
                                  (mask4 ? lbl_12_rodata_250
                                         : lbl_12_rodata_240);
            *(f32 *) (q + 0x88) = *(f32 *) (a + 0xC);
            id = *(s16 *) a;
            if (id == 0x16A5 || id == 0x16A6) {
                if (id == 0x16A5) {
                    sel = 0x224;
                } else {
                    sel = 0x225;
                }
                *(u32 *) (q + 0x34) =
                    (u32) fn_80067D2C(sel, q, 0, q + 0x40, 0x1801);
                if (*(s32 *) (q + 0x34) >= 0) {
                    fn_80067A14(*(s32 *) (q + 0x34));
                }
            }
            if (*(s16 *) a == 0x16A6) {
                *(f32 *) (fv + 0) = lbl_12_rodata_2E8;
                *(f32 *) (fv + 1) = lbl_12_rodata_234;
                *(f32 *) (fv + 2) = lbl_12_rodata_2EC;
                *(s16 *) (sv + 0) = 0;
                *(s16 *) (sv + 1) = -0x8000;
                *(s16 *) (sv + 2) = 0;
                fn_800D335C(out, 0, p, 0x111, fv, sv, 0, 1,
                            lbl_12_rodata_28C);
                o[0] = out[0];
                o[1] = out[1];
                v[0] = out[0];
                v[1] = out[1];
                fn_800D2EF8(v, q + 0x40);
                w[0] = o[0];
                w[1] = o[1];
                fn_800D32DC(w, 1, lbl_12_rodata_234, lbl_12_rodata_234);
            }
            i++;
            q += 0xC0;
            a += 0x10;
        }
        *(u32 *) (p + 0x368) = (u32) arg0;
        b = lbl_12_data_180;
        *(u32 *) (p + 0x36C) = *(u32 *) arg0;
        *(f32 *) (d + 0) = *(f32 *) (b + 4) -
                                 *(f32 *) (lbl_12_data_140 + 4);
        *(f32 *) (d + 1) = *(f32 *) (b + 8) -
                                 *(f32 *) (lbl_12_data_140 + 8);
        *(f32 *) (d + 2) = *(f32 *) (b + 0xC) -
                                 *(f32 *) (lbl_12_data_140 + 0xC);
        *(u32 *) (p + 0x328) = (u32) fn_12_58E4(p, *(s16 *) b,
                                                d, 0,
                                                arg2);
        r = *(u8 **) (p + 0x328);
        if (r != 0) {
            *(u32 *) (p + 0x32C) = *(u32 *) r;
        }
    }
    return p;
}

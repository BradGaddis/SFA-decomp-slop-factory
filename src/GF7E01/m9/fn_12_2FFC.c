#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_12_rodata_234;
extern f32 lbl_12_rodata_240;
extern f32 lbl_12_rodata_250;
extern f32 lbl_12_rodata_254;
extern f32 lbl_12_rodata_260;
extern f32 lbl_12_rodata_27C;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;
extern u8 lbl_802B2900[];
extern u8 lbl_8021D22C[];
extern u8 lbl_80223470[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} V3;

extern V3 lbl_12_data_280[];

extern void fn_8003CFD0(void *, void *);
extern void fn_801243BC(void *);
extern void *fn_80114BE8(void);
extern void fn_8015D214(void *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D660(s32);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_8015D25C(void *);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_800CF3D0(void *, s32, s32, void *, s32, f32);
extern void fn_80125C0C(void *, void *, void *, s32);
extern void fn_8009145C(s32, void *, f32, f32, s32, s32);
extern void fn_800D335C(void *, s32, s32, s32, f32, void *, s32, s32, s32);
extern void fn_800D2044(void *, s32);
extern void fn_80121C0C(void *, void *, s32);

void fn_12_2FFC(u8 * __restrict self) {
    volatile s32 idx;
    s32 sgn;
    s32 f150;
    f32 ys;
    f32 xs;
    u32 c1[2];
    u32 tv[2];
    u32 c2[2];
    u8 q[0x10] __attribute__((aligned(16)));
    V3 v __attribute__((aligned(16)));
    u8 m[0x40] __attribute__((aligned(16)));
    u8 *e;
    s32 st;

    if (*(u32 *) (self + 0x15C) != *(u32 *) (self + 0x10) ||
        *(u32 *) (self + 0x160) != *(u32 *) *(u32 *) (self + 0x10)) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }
    fn_801243BC(self + 0xE8);
    if ((*(u16 *) (self + 0x100) & 0x4000) && (*(u16 *) (self + 0x100) & 0x2000)) {
        *(u32 *) (self + 0x34) = 7;
    }
    st = *(u32 *) (self + 0x34);
    switch (st) {
    default:
        *(f32 *) (self + 0x11C) = lbl_12_rodata_234;
        *(u8 *) (self + 0x159) = 0;
        break;
    case 1:
        *(s32 *) (self + 0x150) = (s32) ((f32) *(s32 *) (self + 0x150) +
                                      lbl_12_rodata_254 * (lbl_12_rodata_27C * lbl_80385B08));
        if (*(s32 *) (self + 0x150) >= 0x4000) {
            *(s32 *) (self + 0x150) = 0x4000;
            *(u32 *) (self + 0x34) = 2;
        }
        f150 = *(s32 *) (self + 0x150);
        sgn = -1;
        if (*(s8 *) (self + 0x158) != 0) {
            sgn = 1;
        }
        *(s32 *) (self + 0x94) = f150 * sgn;
        break;
    case 2:
        *(s32 *) (self + 0x154) = (s32) ((f32) *(s32 *) (self + 0x154) +
                                      lbl_12_rodata_254 * (lbl_12_rodata_27C * lbl_80385B08));
        if (*(s32 *) (self + 0x154) >= 0x4000) {
            *(s32 *) (self + 0x154) = 0x4000;
            *(u32 *) (self + 0x34) = 3;
        }
        break;
    case 3:
    case 4:
        break;
    case 5:
        *(f32 *) (self + 0x11C) = *(f32 *) (self + 0x11C) + lbl_80385B08;
        if (*(f32 *) (self + 0x11C) >= lbl_12_rodata_260) {
            e = fn_80114BE8();
            if (e != 0) {
                idx = (*(s8 *) (self + 0x158) != 0) ? 11 - *(s8 *) (self + 0x159) : *(s8 *) (self + 0x159);
                fn_8015D214((u8 *) *(u32 *) (self + 0x10) + 0x40);
                ys = (*(s8 *) (self + 0x158) != 0) ? lbl_12_rodata_250 : lbl_12_rodata_240;
                xs = (*(s8 *) (self + 0x158) != 0) ? lbl_12_rodata_250 : lbl_12_rodata_240;
                fn_8015D840(xs * lbl_12_data_280[idx].x,
                            ys * lbl_12_data_280[idx].y,
                            lbl_12_data_280[idx].z);
                fn_8015D660(*(s32 *) (self + 0x98));
                fn_8015D2A4(*(s32 *) (self + 0x90));
                fn_8015D484(*(s32 *) (self + 0x94));
                fn_8015D8DC(lbl_12_rodata_240, lbl_12_rodata_240, lbl_12_rodata_240);
                fn_8015D25C(m);
                v.x = *(f32 *) (m + 0x30);
                v.y = *(f32 *) (m + 0x34);
                v.z = *(f32 *) (m + 0x38);
                fn_8015E8DC(q, lbl_80223470, (idx >= 6) ? lbl_12_rodata_250 : lbl_12_rodata_240);
                if (*(s8 *) (self + 0x158) != 0) {
                    fn_8015E8DC(q, q, lbl_12_rodata_250);
                }
                fn_800CF3D0(self, 0x3C, 0, &v, 1, lbl_12_rodata_240);
                if (lbl_80385C90 == 0) {
                    if ((*(u8 *) (self + 0x159) & 1) == 0) {
                        fn_80125C0C(e, &v, q, 0x3C);
                    }
                } else {
                    fn_80125C0C(e, &v, q, 0x3C);
                }
                fn_8009145C(3, &v, lbl_12_rodata_240, lbl_12_rodata_234, 0, 0);
                *(u8 *) (self + 0x159) = *(u8 *) (self + 0x159) + 1;
                if (*(s8 *) (self + 0x159) >= 0xC) {
                    *(u8 *) (self + 0x159) = 0;
                    *(u32 *) (self + 0x34) = 6;
                }
            }
            *(f32 *) (self + 0x11C) = lbl_12_rodata_234;
        }
        break;
    case 7:
        fn_8009145C(0x46, self + 0x70, lbl_12_rodata_240, lbl_12_rodata_234, 0, 0);
        fn_800D335C(tv, 0, 0, 0x223, lbl_12_rodata_254, self + 0x70, 0, 0, 1);
        *(volatile u32 *) &c1[0] = tv[0];
        *(volatile u32 *) &c1[1] = tv[1];
        c2[0] = tv[0];
        c2[1] = tv[1];
        fn_800D2044(c2, 1);
        *(u16 *) (self + 0x100) &= ~0x2000;
        *(u32 *) (self + 0x34) = 8;
        fn_80121C0C(self + 0x70, lbl_8021D22C, 0xF);
        break;
    case 8:
        *(u16 *) (self + 0x100) |= 0x4000;
        *(u32 *) (self + 0x34) = 9;
        break;
    case 9:
        fn_8003CFD0(lbl_802B2900, self);
        break;
    }
}

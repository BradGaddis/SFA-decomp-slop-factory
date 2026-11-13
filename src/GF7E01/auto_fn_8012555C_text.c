#include "types.h"

/* ---- main:auto_03_80125468_text  40 B  matched ---- */
extern f32 lbl_8038A894;

void fn_80125468(void *arg0) {
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg0, void **, 0x100);
    if ((temp_r5 != NULL) && ((u32) M2C_FIELD(temp_r5, u32 *, 0) == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {
        M2C_FIELD(temp_r5, f32 *, 0x15C) = (f32) lbl_8038A894;
    }
}

/* ---- main:auto_fn_80125490_text  204 B  matched ---- */
extern u8 lbl_802B2900[];

extern void fn_80106FBC(void *);
extern void fn_8003CFD0(void *, void *);

void fn_80125490(u8 *arg0) {
    u8 buf[0x80] __attribute__((aligned(16)));
    u16 *p;
    u32 *q;
    s16 t;
    s32 d;

    if (*(u32 *) (*(u32 **) (arg0 + 0x100)) != *(u32 *) (arg0 + 0x104)) {
        if (*(s16 *) (arg0 + 0x108) == 0x1A) {
            p = *(u16 **) (arg0 + 0x114);
            *p &= 0x7FFF;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(buf);
    t = *(s16 *) (arg0 + 0x10A);
    d = *(s32 *) (buf + 0x6C) - t;
    if (d > 4) {
        q = *(u32 **) (arg0 + 0x100);
        if ((q != 0) && (*(u32 *) q == *(u32 *) (arg0 + 0x104))) {
            *(f32 *) ((u8 *) q + 0x15C) = lbl_8038A894;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;
extern const f32 lbl_8038A870;
extern const f32 lbl_8038A874;
extern const f32 lbl_8038A890;
extern const f32 lbl_8038A898;
extern const f32 lbl_8038A8A8;

extern void *fn_80022CFC(void *, u32);
extern void fn_8003CFD0(void *, void *);
extern void fn_800D335C(void *, s32, s32, s32, void *, s32, s32, s32, f32);
extern void fn_8001DA20(s32, void *);
extern f32 fn_8015ECE4(void *);
extern void fn_80106FBC(void *);

void fn_8012555C(u8 *arg0) {
    u8 out[0x80];
    f32 vec[4];
    u8 cmd[0x10] __attribute__((aligned(16)));
    u32 *p;

    if (*(u32 *) (arg0 + 0x100) != 0) {
        goto block_x100;
    }
    if (*(s16 *) (arg0 + 0xde) <= 0) {
        *(void **) (arg0 + 0x100) = fn_80022CFC(arg0 + 0x80, *(s16 *) (arg0 + 0x108) & 0xff);
        if (*(u32 *) (arg0 + 0x100) == 0) {
            fn_8003CFD0(lbl_802B2900, arg0);
            return;
        }
        *(u32 *) (arg0 + 0x104) = *(u32 *) (*(u32 **) (arg0 + 0x100));
        fn_800D335C(cmd, 0, 0, 0x43, arg0 + 0x80, 0, 0, 1, lbl_8038A870);
        *(u16 *) (arg0 + 6) = *(u16 *) (arg0 + 6) & ~2;
        *(u8 *) (arg0 + 0x110) = 0;
        goto update;
    }
    fn_8001DA20(0, vec);
    vec[0] = vec[0] - *(f32 *) (arg0 + 0x80);
    vec[1] = vec[1] - *(f32 *) (arg0 + 0x84);
    vec[2] = vec[2] - *(f32 *) (arg0 + 0x88);
    *(u32 *) (arg0 + 0x94) = (s32) ((f32) *(s32 *) (arg0 + 0x94) + lbl_8038A898 * lbl_80385B08);
    if (__fabs(fn_8015ECE4(vec)) <= 250.0) {
        *(u16 *) (arg0 + 6) = *(u16 *) (arg0 + 6) | 2;
        *(u8 *) (arg0 + 0x110) = 1;
        *(f32 *) (arg0 + 0x10c) = *(f32 *) (arg0 + 0x10c) + lbl_8038A8A8 * lbl_80385B08;
        if (*(f32 *) (arg0 + 0x10c) >= lbl_8038A890) {
            *(f32 *) (arg0 + 0x10c) = lbl_8038A874;
        }
    } else {
        *(u16 *) (arg0 + 6) = *(u16 *) (arg0 + 6) & ~2;
        *(u8 *) (arg0 + 0x110) = 0;
        *(f32 *) (arg0 + 0x10c) = lbl_8038A874;
    }
    goto update;
block_x100:
    if (*(u32 *) (*(u32 **) (arg0 + 0x100)) != *(u32 *) (arg0 + 0x104)) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
update:
    fn_80106FBC(out);
    if ((s32) (*(u32 *) (out + 0x6c) - *(s16 *) (arg0 + 0x10a)) > 4) {
        p = *(u32 **) (arg0 + 0x100);
        if (p != NULL && *p == *(u32 *) (arg0 + 0x104)) {
            *(f32 *) ((u8 *) p + 0x15c) = lbl_8038A894;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

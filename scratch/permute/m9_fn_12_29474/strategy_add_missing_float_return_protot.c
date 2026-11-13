#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802344D0[];
extern u8 lbl_12_rodata_EF4[];
extern u8 lbl_12_bss_2D0[];
extern f32 lbl_12_rodata_D58;

extern void *fn_8001DBB8(s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_12_2028C(void);
extern void fn_12_20288(void);
extern void fn_12_20264(void);
extern s32 fn_800554C8(void *, s32, s32, s32);
extern s32 fn_80015AFC(s32);
extern void fn_800139B8(void *, void *, u32, void *);
extern void fn_80014E84(void *);
extern void fn_12_1FA08(void);

void *fn_12_29474(s32 arg0, f32 *arg1, s16 *arg2, s32 arg3) {
    u8 *p;
    u8 *o;
    u8 *tbl;

    tbl = lbl_802A2D20 + (arg3 << 4) + 0x24;
    o = fn_8001DBB8(0);
    if (o == 0 || M2C_FIELD(o, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (M2C_FIELD(lbl_12_bss_2D0, u32 *, 0) != 0) {
        fn_8003CE84(lbl_802B2900, M2C_FIELD(lbl_12_bss_2D0, void **, 0));
        fn_8003CFD0(lbl_802B2900, M2C_FIELD(lbl_12_bss_2D0, void **, 0));
    }
    if (M2C_FIELD(tbl, u8 *, 1) != 0) {
        return 0;
    }
    if (M2C_FIELD(tbl, s16 *, 4) <= 0) {
        return 0;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u16 *) (p + 0x0E) = 0xC4;
        *(u32 *) (p + 0x1C) = (u32) lbl_12_rodata_EF4;
        *(u32 *) (p + 0x20) = (u32) fn_12_2028C;
        *(u32 *) (p + 0x2C) = (u32) fn_12_20288;
        *(u32 *) (p + 0x28) = (u32) fn_12_20264;
        *(u16 *) (p + 0x06) |= 1;
        *(u32 *) (p + 0xBC) = (u32) fn_800554C8(p, 0, 0, arg3);
        *(u16 *) (p + 0xB4) = arg3;
        *(f32 *) (p + 0x38) = arg1[0];
        *(f32 *) (p + 0x3C) = arg1[1];
        *(f32 *) (p + 0x40) = arg1[2];
        *(f32 *) (p + 0x44) = arg1[0];
        *(f32 *) (p + 0x48) = arg1[1];
        *(f32 *) (p + 0x4C) = arg1[2];
        *(f32 *) (p + 0x50) = arg1[0];
        *(f32 *) (p + 0x54) = arg1[1];
        *(f32 *) (p + 0x58) = arg1[2];
        *(s16 *) (p + 0x68) = arg2[0];
        *(s16 *) (p + 0x6A) = arg2[1];
        *(s16 *) (p + 0x6C) = arg2[2];
        *(f32 *) (p + 0x5C) = lbl_12_rodata_D58;
        *(f32 *) (p + 0x60) = lbl_12_rodata_D58;
        *(f32 *) (p + 0x64) = lbl_12_rodata_D58;
        *(s16 *) (p + 0x6E) = 0;
        *(s16 *) (p + 0x70) = 0;
        *(s16 *) (p + 0x72) = 0;
        *(u32 *) (p + 0xA4) = 0;
        *(u16 *) (p + 0xB2) = 0;
        *(s16 *) (p + 0xB0) = M2C_FIELD(tbl, s16 *, 4);
        *(u32 *) (p + 0xAC) = fn_80015AFC(4) << 10;
        *(u8 *) (p + 0xB8) = 0;
        *(u8 *) (p + 0xBA) = 0;
        *(u16 *) (p + 0xB6) = 0;
        *(u8 *) (p + 0xB9) = 1;
        fn_800139B8(p + 0x74, arg2, 4, arg1);
        if (M2C_FIELD(p, u32 *, 0xBC) != 0) {
            *(f32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x80) = arg1[0];
            *(f32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x84) = arg1[1];
            *(f32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x88) = arg1[2];
            *(u32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x90) = (s32) arg2[0];
            *(u32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x94) = (s32) arg2[1];
            *(u32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x98) = (s32) arg2[2];
            fn_80014E84((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x40);
            *(s16 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0x268) =
                *(s16 *) (p + 0xB0);
            *(u32 *) (p + 0xC0) = *(u32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0xC4);
            *(u32 *) ((u8 *) M2C_FIELD(p, u32 *, 0xBC) + 0xC4) =
                (u32) fn_12_1FA08;
            *(u32 *) lbl_12_bss_2D0 = (u32) p;
            *(u32 *) (lbl_802344D0 + (M2C_FIELD(p, s16 *, 0xB4) << 2)) =
                *(u32 *) (p + 0xBC);
        } else {
            fn_8003CFD0(lbl_802B2900, p);
            return 0;
        }
    }
    return p;
}

#include "types.h"

extern f32 fn_11_38D38(s32, s32);
extern s32 fn_11_352E4(s32);
extern u32 fn_11_353D4(s32);
extern void fn_11_3C238(void *, s32);
extern void fn_11_3C9B4(s32, void *);
extern s16 fn_11_3D8E0(s32);
extern void fn_11_41ED4(void *, s32);
extern void fn_11_41EFC(void *, s32);
extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_800950A4(void *, u32, void *, void *);
extern void fn_80127D0C(void *, void *, void *);
extern void fn_801278A0(u32);
extern s32 fn_80015AB8(s32);
extern void fn_8003D75C(void *);
extern void fn_11_1D6D0(void);
extern void fn_11_1E2CC(void);
extern void fn_11_1E470(void);
extern void fn_11_1E494(void);
extern void fn_11_1E9B0(void);
extern f32 lbl_11_rodata_FD4;
extern f32 lbl_11_rodata_FD8;
extern f32 lbl_11_rodata_1010;
extern f32 lbl_11_rodata_1014;
extern u8 lbl_80230734_70[];
extern u8 lbl_80232E38_9D8[];
extern u8 lbl_802B2900[];

void fn_11_1E01C(u8 *a, s32 x) {
    u32 r4;
    f32 fr;
    f32 fv;
    void *p;

    *(s32 *)(a + 0x11C) = x;
    *(s16 *)(a + 0xF4) = fn_11_3D8E0(*(s32 *)(a + 0x11C));
    *(u32 *)(a + 0x1B0) = fn_11_353D4(*(s32 *)(a + 0x11C));
    *(void **)(a + 0x188) = NULL;
    *(s16 *)(a + 0x1E4) = 0;
    *(s32 *)(a + 0x1B8) = 0;
    fn_11_41ED4(a, 0x39);
    fn_11_41EFC(a + 0x1BC, 0x4C);
    *(u8 **)(a + 0x1BC) = a;
    *(s32 *)(a + 0xA8) = 0x661;
    *(void **)(a + 0x188) = lbl_80230734_70;
    if (fn_11_352E4(*(s32 *)(a + 0x11C)) > 8) {
        p = fn_8003D1D4(lbl_802B2900, a, -1, 0x400);
        if (p != NULL) {
            *(s16 *)((u8 *)p + 0xE) = 0x3F8;
            *(u32 *)(a + 0x1B4) = (u32)p;
        }
    }
    fn_800950A4(a + 0x18C, *(u32 *)(a + 0x1B0), *(void **)(a + 0x188), lbl_80232E38_9D8);
    *(s16 *)(a + 0x120) = 0x2CD;
    *(f32 *)(a + 0x128) = lbl_11_rodata_FD8;
    *(void **)(a + 0xC4) = fn_11_1E9B0;
    r4 = *(u16 *)(a + 0xC8) | 0xC000;
    *(u16 *)(a + 0xC8) = r4;
    fn_11_3C238(a, *(s32 *)(a + 0x11C));
    *(s32 *)(a + 0x150) = (s32)(lbl_11_rodata_1010 * fn_11_38D38(*(s32 *)(a + 0x11C), 0xC) / lbl_11_rodata_1014);
    fr = lbl_11_rodata_1010 * fn_11_38D38(*(s32 *)(a + 0x11C), 0xB);
    fv = lbl_11_rodata_FD4;
    *(s32 *)(a + 0x154) = (s32)(fr / lbl_11_rodata_1014);
    *(f32 *)(a + 0x124) = fv;
    *(s16 *)(a + 0x122) = 0;
    *(f32 *)(a + 0x13C) = fv;
    *(s32 *)(a + 0x3B0) = -1;
    *(s16 *)(a + 0xE) = 0x3C0;
    *(void **)(a + 0x20) = fn_11_1E494;
    *(void **)(a + 0x28) = fn_11_1E470;
    *(void **)(a + 0x2C) = fn_11_1E2CC;
    *(u16 *)(a + 6) = *(u16 *)(a + 6) | 1;
    *(u16 *)(a + 6) = *(u16 *)(a + 6) & 0xFFFFFFFD;
    *(s8 *)(a + 4) = 4;
    fn_80127D0C(a + 0x100, a, fn_11_1D6D0);
    fn_801278A0(*(u32 *)(a + 0x100));
    *(s8 *)(a + 0xAC) = 2;
    *(s32 *)(a + 0x94) = fn_80015AB8(3);
    fn_11_3C9B4(*(s32 *)(a + 0x11C), a + 0x80);
    *(f32 *)(a + 0x170) = *(f32 *)(a + 0x80);
    *(f32 *)(a + 0x174) = *(f32 *)(a + 0x84);
    *(f32 *)(a + 0x178) = *(f32 *)(a + 0x88);
    fn_8003D75C(a);
}

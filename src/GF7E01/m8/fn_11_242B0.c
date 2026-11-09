#include "types.h"

extern f32 fn_11_38D38(s32, s32);
extern s32 fn_11_352E4(s32);
extern u32 fn_11_353D4(s32);
extern void fn_11_3C238(void *, s32, u32);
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
extern void fn_11_21FB0(void);
extern void fn_11_24550(void);
extern void fn_11_24574(void);
extern void fn_11_245F0(void);
extern void fn_11_24CD0(void);
extern f32 lbl_11_rodata_1134;
extern f32 lbl_11_rodata_1144;
extern f32 lbl_11_rodata_1148;
extern f32 lbl_11_rodata_1178;
extern u8 lbl_80230734_C0[];
extern u8 lbl_80232E38_C24[];
extern u8 lbl_802B2900[];

void fn_11_242B0(u8 *a, s32 x) {
    u32 r5;
    f32 f1v;
    void *p;

    *(s32 *)(a + 0x128) = x;
    *(s16 *)(a + 0xF4) = fn_11_3D8E0(*(s32 *)(a + 0x128));
    *(u32 *)(a + 0x208) = fn_11_353D4(*(s32 *)(a + 0x128));
    *(void **)(a + 0x1E0) = NULL;
    *(u32 *)(a + 0x20C) = 0;
    *(s16 *)(a + 0x158) = 0;
    *(s32 *)(a + 0x210) = 0;
    fn_11_41ED4(a, 0x3D);
    *(s32 *)(a + 0xA8) = 0x5D9;
    *(void **)(a + 0x1E0) = lbl_80230734_C0;
    if (fn_11_352E4(*(s32 *)(a + 0x128)) > 8) {
        p = fn_8003D1D4(lbl_802B2900, a, -1, 0x400);
        if (p != NULL) {
            *(s16 *)((u8 *)p + 0xE) = 0x3F8;
            *(u32 *)(a + 0x20C) = (u32)p;
        }
    }
    fn_800950A4(a + 0x1E4, *(u32 *)(a + 0x208), *(void **)(a + 0x1E0), lbl_80232E38_C24);
    *(s16 *)(a + 0x12C) = 0x2CB;
    *(f32 *)(a + 0x1D8) = lbl_11_rodata_1178;
    fn_11_41EFC(a + 0x130, 0x4D);
    *(u8 **)(a + 0x130) = a;
    r5 = *(u16 *)(a + 0xC8) | 0xC000;
    *(u16 *)(a + 0xC8) = r5;
    *(void **)(a + 0xC4) = fn_11_24CD0;
    *(s32 *)(a + 0x1B8) = 0;
    *(s32 *)(a + 0x1B4) = 0;
    *(s32 *)(a + 0x1B0) = 0;
    fn_11_3C238(a, *(s32 *)(a + 0x128), r5);
    *(s32 *)(a + 0x1C0) = (s32)(lbl_11_rodata_1144 * fn_11_38D38(*(s32 *)(a + 0x128), 0xC) / lbl_11_rodata_1148);
    *(s32 *)(a + 0x1C4) = (s32)(lbl_11_rodata_1144 * fn_11_38D38(*(s32 *)(a + 0x128), 0xB) / lbl_11_rodata_1148);
    f1v = lbl_11_rodata_1134;
    *(f32 *)(a + 0x1C8) = f1v;
    *(s16 *)(a + 0x12E) = 0;
    *(f32 *)(a + 0x1DC) = f1v;
    *(s16 *)(a + 0xE) = 0x3A0;
    *(void **)(a + 0x20) = fn_11_245F0;
    *(void **)(a + 0x28) = fn_11_24550;
    *(void **)(a + 0x2C) = fn_11_24574;
    *(u16 *)(a + 6) = *(u16 *)(a + 6) | 1;
    *(u16 *)(a + 6) = *(u16 *)(a + 6) & 0xFFFFFFFD;
    *(s8 *)(a + 4) = 4;
    fn_80127D0C(a + 0x100, a, fn_11_21FB0);
    fn_801278A0(*(u32 *)(a + 0x100));
    *(s8 *)(a + 0xAC) = 2;
    *(s32 *)(a + 0x94) = fn_80015AB8(3);
    fn_11_3C9B4(*(s32 *)(a + 0x128), a + 0x80);
    fn_8003D75C(a);
}

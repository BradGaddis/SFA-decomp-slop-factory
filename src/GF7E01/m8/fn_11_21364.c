#include "types.h"

extern u8 lbl_80230734_60;
extern u8 lbl_80232E38_978;
extern u8 lbl_802B2900[];

__declspec(section ".rodata") extern const f32 lbl_11_rodata_1080;
__declspec(section ".rodata") extern const f32 lbl_11_rodata_109C;
__declspec(section ".rodata") extern const f32 lbl_11_rodata_10A8;
__declspec(section ".rodata") extern const f32 lbl_11_rodata_10AC;
__declspec(section ".rodata") extern const f32 lbl_11_rodata_10E0;

s16 fn_11_3D8E0(s32);
u32 fn_11_353D4(s32);
s32 fn_11_352E4(s32);
f32 fn_11_38D38(s32, s32);
void fn_11_41ED4(void *, s32);
void fn_11_41EFC(void *, s32);
u8 *fn_8003D1D4(u8 *, u8 *, s32, u32);
void fn_800950A4(void *, u32, u32, u8 *);
void fn_11_3C238(void *, s32);
void fn_80127D0C(void *, void *, void *);
void fn_801278A0(u32);
s32 fn_80015AB8(s32);
void fn_11_3C9B4(s32, void *);
void fn_8003D75C(void *);
void fn_11_21EA0();
void fn_11_217F4();
void fn_11_217D0();
void fn_11_2161C();
void fn_11_1FCEC();

void fn_11_21364(u8 *self, s32 a) {
    u8 *p;
    f32 f;

    *(s32 *)(self + 0x11C) = a;
    *(s16 *)(self + 0xF4) = fn_11_3D8E0(*(s32 *)(self + 0x11C));
    *(u32 *)(self + 0x1A8) = fn_11_353D4(*(s32 *)(self + 0x11C));
    *(u32 *)(self + 0x180) = 0;
    *(u32 *)(self + 0x1AC) = 0;
    *(s16 *)(self + 0x1DC) = 0;
    *(s32 *)(self + 0x1B0) = 0;
    *(s32 *)(self + 0x124) = 0;
    fn_11_41ED4(self, 0x33);
    fn_11_41EFC(self + 0x1B4, 0x4A);
    *(void **)(self + 0x1B4) = self;
    *(u32 *)(self + 0x180) = (u32)&lbl_80230734_60;
    if (fn_11_352E4(*(s32 *)(self + 0x11C)) > 9) {
        p = fn_8003D1D4(lbl_802B2900, self, -1, 0x400);
        if (p != 0) {
            *(s16 *)(p + 0xE) = 0x3F8;
            *(u32 *)(self + 0x1AC) = (u32)p;
        }
    }
    fn_800950A4(self + 0x184, *(u32 *)(self + 0x1A8), *(u32 *)(self + 0x180), (u8 *)&lbl_80232E38_978);
    *(s16 *)(self + 0x120) = 0x2CC;
    *(f32 *)(self + 0x12C) = lbl_11_rodata_1080;
    *(u16 *)(self + 0xC8) = *(u16 *)(self + 0xC8) | 0xC000;
    *(void **)(self + 0xC4) = (void *)fn_11_21EA0;
    fn_11_3C238(self, *(s32 *)(self + 0x11C));
    f = lbl_11_rodata_10A8 * fn_11_38D38(*(s32 *)(self + 0x11C), 0xC);
    *(s32 *)(self + 0x14C) = (s32)(f / lbl_11_rodata_10AC);
    *(s32 *)(self + 0x150) = (s32)((lbl_11_rodata_10A8 * fn_11_38D38(*(s32 *)(self + 0x11C), 0xB)) / lbl_11_rodata_10AC);
    *(f32 *)(self + 0x128) = lbl_11_rodata_109C;
    *(s16 *)(self + 0x122) = 0;
    *(f32 *)(self + 0x158) = lbl_11_rodata_109C;
    *(f32 *)(self + 0x170) = lbl_11_rodata_109C;
    *(s32 *)(self + 0x178) = 0;
    *(f32 *)(self + 0x16C) = lbl_11_rodata_109C;
    *(f32 *)(self + 0x220) = lbl_11_rodata_109C;
    *(f32 *)(self + 0x174) = lbl_11_rodata_10E0 * fn_11_38D38(*(s32 *)(self + 0x11C), 6);
    *(s16 *)(self + 0xE) = 0x330;
    *(void **)(self + 0x20) = (void *)fn_11_217F4;
    *(void **)(self + 0x28) = (void *)fn_11_217D0;
    *(void **)(self + 0x2C) = (void *)fn_11_2161C;
    *(u16 *)(self + 6) = *(u16 *)(self + 6) | 1;
    *(u16 *)(self + 6) = *(u16 *)(self + 6) & ~2;
    *(s8 *)(self + 4) = 4;
    fn_80127D0C(self + 0x100, self, fn_11_1FCEC);
    fn_801278A0(*(u32 *)(self + 0x100));
    *(s8 *)(self + 0xAC) = 2;
    *(s32 *)(self + 0x94) = fn_80015AB8(3);
    fn_11_3C9B4(*(s32 *)(self + 0x11C), self + 0x80);
    fn_8003D75C(self);
}

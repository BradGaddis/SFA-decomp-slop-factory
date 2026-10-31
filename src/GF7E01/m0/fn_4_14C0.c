#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900;
extern u8 lbl_4_data_168;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_B0;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_B4;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_B8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_BC;

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_4_1610();
extern void fn_8003DEA8(void *, u32, f32, f32, f32, f32);
extern u8 *fn_80058D40(void *, void *, u32, u32, u32);
extern void fn_4_168C();
extern void fn_80177900(u32, u32);
extern void fn_80091E9C(u32, u32, u32, u32, f32, f32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);

void fn_4_14C0(u32 arg) {
    u8 *p;

    if (lbl_802A2B60[0x142] > 5) {
        return;
    }
    if (*(u32 *)(lbl_802A2B60 + 0x178) == 0) {
        return;
    }
    if ((p = fn_8003D1D4(&lbl_802B2900, *(void **)(lbl_802A2B60 + 0x178), -1, 0x3C)) == 0) {
        return;
    }
    *(u32 *)(p + 0x38) = 0;
    *(u32 *)(p + 0x20) = (u32)fn_4_1610;
    fn_8003DEA8(p, 0xB3, lbl_4_rodata_B0, lbl_4_rodata_B0, lbl_4_rodata_B4,
                lbl_4_rodata_B8);
    if ((p = fn_80058D40(p, &lbl_4_data_168, 2, 0x1020004, 0xF0)) != 0) {
        *(u32 *)(p + 0xE0) = arg;
        *(u32 *)(p + 0x20) = (u32)fn_4_168C;
        *(u16 *)(lbl_802A2B60 + 0x148) |= 1;
        fn_80177900(3, 0);
        fn_80091E9C(0xF3, 0, 0, 0, lbl_4_rodata_BC, lbl_4_rodata_B0);
    } else {
        fn_8003CE84(&lbl_802B2900, p);
        fn_8003CFD0(&lbl_802B2900, p);
    }
}

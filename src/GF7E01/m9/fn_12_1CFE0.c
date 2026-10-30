#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_B98[];
extern const f32 lbl_12_rodata_B60[];
extern const f32 lbl_12_rodata_BA4[];
extern const f32 lbl_12_rodata_BA8[];
__declspec(section ".data") extern void *lbl_12_bss_38;
extern void fn_8003CFD0(void *, void *);
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_12_1CC98(void);
extern void fn_12_1CCA8(void);
extern void fn_12_1CCAC(void);

void fn_12_1CFE0(s32 arg0) {
    u8 *p;

    if (lbl_12_bss_38 != 0) {
        fn_8003CFD0(lbl_802B2900, lbl_12_bss_38);
        lbl_12_bss_38 = 0;
    }
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(s16 *) (p + 0x0E) = 0xE0;
        *(void **) (p + 0x1C) = (void *) lbl_12_rodata_B98;
        *(void **) (p + 0x20) = (void *) fn_12_1CCAC;
        *(u16 *) (p + 0x06) |= 1;
        *(void **) (p + 0x2C) = (void *) fn_12_1CCA8;
        *(void **) (p + 0x28) = (void *) fn_12_1CC98;
        *(f32 *) (p + 0xC0) = lbl_12_rodata_B60[0];
        *(f32 *) (p + 0xC4) = lbl_12_rodata_BA4[0];
        *(f32 *) (p + 0xC8) = lbl_12_rodata_B60[0];
        *(f32 *) (p + 0xCC) = lbl_12_rodata_BA8[0];
        *(u8 *) (p + 0xD0) = 0xA;
        lbl_12_bss_38 = p;
    }
}

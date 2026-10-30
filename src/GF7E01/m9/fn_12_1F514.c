#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_C18[];
extern char lbl_12_rodata_C88[];
__declspec(section ".data") extern u32 lbl_12_bss_68;
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_12_1F19C(void);
extern void fn_12_1F1AC(void);
extern void fn_12_1F1B0(void);
extern void fn_12_1F1B4(void);

void fn_12_1F514(s32 arg0) {
    u8 *p;

    if (lbl_12_bss_68 != 0) {
        fn_8003CE84(lbl_802B2900, (void *) lbl_12_bss_68);
        fn_8003CFD0(lbl_802B2900, (void *) lbl_12_bss_68);
        lbl_12_bss_68 = 0;
    }
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(s16 *) (p + 0x0E) = 0x40;
        *(void **) (p + 0x1C) = (void *) lbl_12_rodata_C88;
        *(void **) (p + 0x20) = (void *) fn_12_1F1B4;
        *(void **) (p + 0x24) = (void *) fn_12_1F1B0;
        *(u16 *) (p + 0x06) |= 1;
        *(void **) (p + 0x2C) = (void *) fn_12_1F1AC;
        *(void **) (p + 0x28) = (void *) fn_12_1F19C;
        *(f32 *) (p + 0x38) = lbl_12_rodata_C18[0];
        *(f32 *) (p + 0x3C) = lbl_12_rodata_C18[0];
        lbl_12_bss_68 = (u32) p;
    }
}

#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_80385C90;

__declspec(section ".data") extern u8 lbl_7_data_A44[];
__declspec(section ".data") extern u8 lbl_7_data_A50[];
__declspec(section ".rodata") extern const f32 lbl_7_rodata_1BC;
__declspec(section ".rodata") extern const f32 lbl_7_rodata_228;
__declspec(section ".rodata") extern const f64 lbl_7_rodata_278;
__declspec(section ".rodata") extern const f32 lbl_7_rodata_2D0;
__declspec(section ".rodata") extern const u8 lbl_7_rodata_2D4[];

extern u8 lbl_802995E0[];

extern s32 fn_8015F430(void);
extern s32 fn_8001C7CC(void *);
extern u8 *fn_8001CAB4(s32);

void fn_7_8C5C(void *arg0) {
    u8 *self;
    u8 *p;
    s32 v;
    s32 i;
    f32 x;
    f32 y;
    const f32 *pc;
    u8 idx;
    s16 *sp;

    self = (u8 *) arg0;
    lbl_802A2B60[0x140] = 1;
    lbl_80385C90 = fn_8015F430() % 3;
    *(u8 *) (self + 0xa5) = lbl_80385C90;
    *(u8 **) (self + 0x10c) = lbl_7_data_A50 + (s8) * (u8 *) (self + 0xa5) * 0x78 + lbl_802A2B60[0x140] * 0xc;
    *(u8 **) (self + 0x2c8) = fn_8001CAB4(fn_8001C7CC((void *) lbl_7_rodata_2D4));
    *(s32 *) (*(u8 **) (self + 0x2c8) + 0x68) = fn_8015F430() % 500;
    *(f32 *) (self + 0x23c) = (f32) (fn_8015F430() % 7200);
    pc = &lbl_7_rodata_2D0;
    if (*(f32 *) (self + 0x23c) > *pc) {
        *(f32 *) (self + 0x23c) = *pc;
    }
    p = *(u8 **) (self + 0x10c);
    x = *(f32 *) (self + 0x23c);
    if (x <= (f32) * (s32 *) (p + 0)) {
        y = lbl_7_rodata_1BC;
    } else {
        y = (x - (f32) * (s32 *) (p + 0)) / (f32) (s8) lbl_7_data_A44[lbl_802A2B60[0x140]] / lbl_7_rodata_228;
    }
    *(s32 *) (self + 0x240) = (s32) ((f32) * (s32 *) (p + 4) - y);
    if (*(s32 *) (self + 0x240) < -0x270f) {
        *(s32 *) (self + 0x240) = -0x270f;
    }
    v = ((s8) * (u8 *) (self + 0xa5) + 1) * (*(s32 *) (*(u8 **) (self + 0x2c8) + 0x68) + *(s32 *) (self + 0x240));
    if (v < 0) {
        v = 0;
    } else if (v > 0x270f) {
        v = 0x270f;
    }
    idx = lbl_802A2B60[0x140];
    sp = (s16 *) (lbl_802995E0 + 0x2c);
    sp[idx] = (s16) v;
    *(s32 *) (self + 0x260) = fn_8015F430() % 256;
    *(u8 *) (self + 0x26a) = (u8) (fn_8015F430() % 5 + 1);
    *(s16 *) (*(u8 **) (self + 0x2c8) + 0x6e) = 0;
    i = 0;
    do {
        *(s16 *) (*(u8 **) (self + 0x2c8) + 0x6e) |= (fn_8015F430() % 2) << i;
        i++;
    } while (i < 4);
    for (i = 0; i < (s8) * (u8 *) (*(u8 **) (self + 0x2c8) + 0x13); i++) {
        *(s32 *) (lbl_802995E0 + 0x28) += *(s16 *) (lbl_802995E0 + i * 2 + 0x2c);
    }
    if (*(s32 *) (lbl_802995E0 + 0x28) > 0x1869f) {
        *(s32 *) (lbl_802995E0 + 0x28) = 0x1869f;
    }
    *(u8 *) (self + 0x26c) = 0;
    *(u8 *) (self + 0x26d) = 0;
    *(u8 *) (self + 0x26e) = 0;
    *(u8 *) (self + 0x26f) = 0;
    *(s32 *) (self + 0x6c) = 0;
    *(s32 *) (self + 0x234) = 0;
    *(s32 *) (self + 0x240) = 0;
    *(s32 *) (self + 0x244) = 0;
    *(s32 *) (self + 0x250) = 0;
    *(u8 *) (self + 0x269) = 0;
    *(s32 *) (self + 0x25c) = 0;
    *(s32 *) (self + 0x264) = 0;
    *(u8 *) (self + 0x26b) = 0;
}

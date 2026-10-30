#include "types.h"

extern const f32 lbl_12_rodata_D54[];
extern const f32 lbl_12_rodata_DD8[];
extern s32 lbl_80385AFC;
extern u8 lbl_802B2900[];

extern void fn_8001295C(void *, void *, s32);
extern void fn_80013228(void *, void *, void *);
extern void fn_8003CFD0(void *, void *);

void fn_12_20C00(u8 *arg0) {
    u8 buf[0x28];
    f32 f;

    if (*(s32 *) (arg0 + 0x104) >= 0x3C00) {
        f = lbl_12_rodata_D54[0];
    } else {
        f = (f32) (*(s32 *) (arg0 + 0x104)) / lbl_12_rodata_DD8[0];
    }
    *(f32 *) (arg0 + 0x108) = f;
    fn_8001295C(buf, arg0 + 0xFC, 0);
    fn_80013228(arg0 + 0xCC, arg0 + 0xCC, buf);
    *(f32 *) (arg0 + 0xF0) += *(f32 *) (arg0 + 0xC0);
    *(f32 *) (arg0 + 0xF4) += *(f32 *) (arg0 + 0xC4);
    *(f32 *) (arg0 + 0xF8) += *(f32 *) (arg0 + 0xC8);
    *(s32 *) (arg0 + 0x104) -= lbl_80385AFC;
    if (*(s32 *) (arg0 + 0x104) <= 0) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}

#include "types.h"

extern void fn_800E9894();
extern const f32 lbl_80389708;


void fn_800E985C(u8 *arg0, f32 *__restrict arg1, s8 arg2) {
    *(void **)(arg0 + 0x20) = (void *)fn_800E9894;
    *(s8 *)(arg0 + 0x38) = arg2;
    *(f32 *)(arg0 + 0x3C) = arg1[0];
    *(f32 *)(arg0 + 0x40) = arg1[1];
    *(f32 *)(arg0 + 0x44) = arg1[2];
    *(f32 *)(arg0 + 0x48) = lbl_80389708;
    *(f32 *)(arg0 + 0x4C) = lbl_80389708;
}

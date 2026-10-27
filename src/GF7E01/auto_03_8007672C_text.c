#include "types.h"

typedef struct Unk76748 {
    s16 x;                   /* 0x0 */
    s16 y;                   /* 0x2 */
    s16 z;                   /* 0x4 */
    f32 w;                   /* 0x8 */
} Unk76748;                  /* size 0xC */

typedef struct UnkBD430 {
    u8 pad_00[0x14];
    f32 f14;                 /* 0x14 */
    u8 pad_18[0x440 - 0x18];
    Unk76748 e[5];           /* 0x440 */
    u32 p47C;                /* 0x47C */
    f32 f480;                /* 0x480 */
    f32 f484;                /* 0x484 */
} UnkBD430;

__declspec(section ".data") extern UnkBD430 lbl_802BD430;

u32 fn_8007672C(f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f0;

    temp_f0 = __fres(farg2);
    lbl_802BD430.f14 = farg0;
    lbl_802BD430.f480 = farg1;
    lbl_802BD430.f484 = temp_f0;
    return (u32) &lbl_802BD430;
}

Unk76748 *fn_80076748(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0) {
    Unk76748 *src;
    Unk76748 *dst;

    src = (Unk76748 *) lbl_802BD430.p47C + arg0;
    dst = &lbl_802BD430.e[arg0];
    dst->x = src->x * arg1;
    dst->y = src->y * arg2;
    dst->z = src->z + arg3;
    dst->w = src->w * farg0;
    return dst;
}

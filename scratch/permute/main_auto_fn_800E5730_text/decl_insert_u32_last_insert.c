#include "types.h"

f32 fn_8015F068(s32);
void fn_800D2988(u32 *, s16 *, s32);
extern s8 lbl_80386200;
extern s16 lbl_80386204;
extern s32 lbl_80385DE4;
extern u32 lbl_803861F0;
extern u32 lbl_803861F4;
extern const f32 lbl_80385B00;
extern const f32 lbl_80389674;
extern const f32 lbl_80389670;

void fn_800E5730(void) {
    u32 buf[2];
    f32 t;
    f32 f;
    s32 n;
    u32 b0;

    if (!lbl_80386200) {
        lbl_80386204 = 0;
        *(s16 *) ((u8 *) &lbl_80386204 + 2) = 0;
        *(s16 *) ((u8 *) &lbl_80386204 + 4) = 0;
        lbl_80386200 = 1;
    }
    t = fn_8015F068(lbl_80385DE4 >> 4);
    t = lbl_80389674 * t;
    t = lbl_80385B00 * t;
    n = *(s16 *) ((u8 *) &lbl_80386204 + 2);
    f = (f32) n;
    f = lbl_80389670 * t + f;
    *(s16 *) ((u8 *) &lbl_80386204 + 2) = (s16) (s32) f;
    buf[0] = lbl_803861F0;
    buf[1] = lbl_803861F4;
    fn_800D2988(buf, &lbl_80386204, 4);
}

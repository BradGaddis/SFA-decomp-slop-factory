#include "types.h"

extern const f64 lbl_8038B4F0;
extern f64 lbl_8038B4F8;
extern const f64 lbl_8038B500;
extern f64 lbl_8038B508;
extern const f64 lbl_8038B510;
extern f64 lbl_8038B518;
extern const f64 lbl_8038B520;
extern const f64 lbl_8038B528;
extern const f64 lbl_8038B530;

u32 fn_801FE048(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u16 s0;
    f64 __m2c_bw1;
    f64 __m2c_bw2;
    u8 *unksp14;
    f64 sp10;                                       /* compiler-managed */
    f64 sp8;
    f64 temp_f3;
    f64 temp_f4;
    f64 temp_f7;
    s32 temp_r4;

    sp8 = (f64) farg0;
    temp_r4 = (*( s32 *)(void *)&(sp8)) & 0x7FFFFFFF;
    if ((temp_r4 < 0x3E400000) && ((s32) farg0 == 0)) {
        return (*( u32 *)(void *)&(lbl_8038B4F0));
    }
    temp_f7 = sp8 * sp8;
    temp_f4 = temp_f7 * ((temp_f7 * ((temp_f7 * ((temp_f7 * ((temp_f7 * ((lbl_8038B520 * temp_f7) + lbl_8038B518)) + lbl_8038B510)) + lbl_8038B508)) + lbl_8038B500)) + lbl_8038B4F8);
    if (temp_r4 < 0x3FD33333) {
        __m2c_bw1 = ((lbl_8038B4F0 - ((lbl_8038B528 * temp_f7) - ((temp_f7 * temp_f4) - (sp8 * (f64) farg1)))));
        return (*( u32 *)(void *)&__m2c_bw1);
    }
    if (temp_r4 > 0x3FE90000) {
        sp10 = lbl_8038B530;
    } else {
        sp10 = temp_r4 + 0xFFE00000;
        unksp14 = 0;
    }
    temp_f3 = (*( f64 *)(void *)&(sp10));
    __m2c_bw2 = (((lbl_8038B4F0 - temp_f3) - (((lbl_8038B528 * temp_f7) - temp_f3) - ((temp_f7 * temp_f4) - (sp8 * (f64) farg1)))));
    return (*( u32 *)(void *)&__m2c_bw2);
}

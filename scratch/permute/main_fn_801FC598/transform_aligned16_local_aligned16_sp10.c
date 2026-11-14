#include "types.h"
extern u32 unkspC;

extern f32 lbl_80385AA8;
extern const f64 lbl_8038B128;
extern f64 lbl_8038B130;
extern const f64 lbl_8038B138;
extern f64 lbl_8038B140;
extern const f64 lbl_8038B148;
extern f64 lbl_8038B150;
extern const f64 lbl_8038B158;
extern const f64 lbl_8038B160;
extern const f64 lbl_8038B168;
extern f64 lbl_8038B170;
extern f64 lbl_8038B178;
extern const f64 lbl_8038B180;
extern const f64 lbl_8038B188;
extern f64 lbl_8038B190;
extern const f64 lbl_8038B198;
extern const f64 lbl_8038B1A0;
extern const f64 lbl_8038B1A8;

u32 fn_801FC598(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f64 __attribute__((aligned(16))) sp10;
    f64 sp8;
    f64 temp_f10;
    f64 temp_f31;
    f64 temp_f31_2;
    s32 temp_r3;
    s32 temp_r4;

    f64 __m2c_bw1;
    u32 __m2c_bw2;
    u32 __m2c_bw3;
    u8 *unksp14;
    sp8 = (f64) farg0;
    temp_r4 = (*( s32 *)(void *)&(sp8));
    temp_r3 = temp_r4 & 0x7FFFFFFF;
    if (temp_r3 < 0x3FF00000) {
        goto block_6;
    }
    if (((temp_r3 + 0xC0100000) | unkspC) != 0) {
        goto block_5;
    }
    if (temp_r4 <= 0) {
        goto block_4;
    }
    return (*( u32 *)(void *)&(lbl_8038B128));
block_4:
    return (*( u32 *)(void *)&(lbl_8038B130));
block_5:
    return (*( u32 *)(void *)&(lbl_80385AA8));
block_6:
    if (temp_r3 >= 0x3FE00000) {
        goto block_10;
    }
    if (temp_r3 > 0x3C600000) {
        goto block_9;
    }
    return (*( u32 *)(void *)&(lbl_8038B138));
block_9:
    temp_f10 = (f64) farg0 * (f64) farg0;
    __m2c_bw1 = ((lbl_8038B138 - ((f64) farg0 - -(((f64) farg0 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((lbl_8038B170 * temp_f10) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f10 * ((temp_f10 * ((temp_f10 * ((lbl_8038B198 * temp_f10) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178))) - lbl_8038B140))));
    return (*( u32 *)(void *)&__m2c_bw1);
block_10:
    if (temp_r4 >= 0) {
        goto block_12;
    }
    temp_f31 = lbl_8038B1A0 * (lbl_8038B178 + (f64) farg0);
    fn_801FFFF0(temp_r3);
    __m2c_bw2 = (-((lbl_8038B1A8 * (((s32)0) + ((((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((lbl_8038B170 * temp_f31) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f31 * ((temp_f31 * ((temp_f31 * ((lbl_8038B198 * temp_f31) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178)) * ((s32)0)) - lbl_8038B140))) - lbl_8038B130));
    return (*( u32 *)(void *)&__m2c_bw2);
block_12:
    temp_f31_2 = lbl_8038B1A0 * (lbl_8038B178 - (f64) farg0);
    fn_801FFFF0(temp_r3);
    sp10 = ((s32)0);
    unksp14 = 0;
    __m2c_bw3 = ((lbl_8038B1A8 * (sp10 + ((((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((lbl_8038B170 * temp_f31_2) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((lbl_8038B198 * temp_f31_2) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178)) * ((s32)0)) + (-((sp10 * sp10) - temp_f31_2) / (((s32)0) + sp10))))));
    return (*( u32 *)(void *)&__m2c_bw3);
}

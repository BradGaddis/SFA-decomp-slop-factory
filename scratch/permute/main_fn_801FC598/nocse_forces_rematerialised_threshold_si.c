#include "types.h"
extern u32 unkspC;

extern const f32 lbl_80385AA8;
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

extern M2C_UNK unksp14;
u32 fn_801FC598(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f64 sp10;
    f64 sp8;
    f64 temp_f10;
    f64 temp_f31;
    f64 temp_f31_2;
    s32 temp_r3;
    s32 temp_r4;

    sp8 = (f64) farg0;
    temp_r4 = M2C_BITWISE(s32, sp8);
    temp_r3 = temp_r4 & 0x7FFFFFFF;
    keep the source, add -opt nocse so 0x3FF00000 is reloaded per chain {
        if (((temp_r3 + 0xC0100000) | unkspC) == 0) {
            if (temp_r4 > 0) {
                return M2C_BITWISE(u32, lbl_8038B128);
            }
            return M2C_BITWISE(u32, lbl_8038B130);
        }
        return M2C_BITWISE(u32, lbl_80385AA8);
    }
    if (temp_r3 < 0x3FE00000) {
        if (temp_r3 <= 0x3C600000) {
            return M2C_BITWISE(u32, lbl_8038B138);
        }
        temp_f10 = (f64) farg0 * (f64) farg0;
        return M2C_BITWISE(u32, (lbl_8038B138 - ((f64) farg0 - -(((f64) farg0 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((lbl_8038B170 * temp_f10) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f10 * ((temp_f10 * ((temp_f10 * ((lbl_8038B198 * temp_f10) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178))) - lbl_8038B140))));
    }
    if (temp_r4 < 0) {
        temp_f31_2 = lbl_8038B1A0 * (lbl_8038B178 + (f64) farg0);
        fn_801FFFF0(temp_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        return M2C_BITWISE(u32, -((lbl_8038B1A8 * (M2C_ERROR(/* Read from unset register $f1 */) + ((((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((lbl_8038B170 * temp_f31_2) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f31_2 * ((temp_f31_2 * ((temp_f31_2 * ((lbl_8038B198 * temp_f31_2) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178)) * M2C_ERROR(/* Read from unset register $f1 */)) - lbl_8038B140))) - lbl_8038B130));
    }
    temp_f31 = lbl_8038B1A0 * (lbl_8038B178 - (f64) farg0);
    fn_801FFFF0(temp_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    sp10 = M2C_ERROR(/* Read from unset register $f1 */);
    unksp14 = 0;
    return M2C_BITWISE(u32, (lbl_8038B1A8 * (sp10 + ((((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((lbl_8038B170 * temp_f31) + lbl_8038B168)) + lbl_8038B160)) + lbl_8038B158)) + lbl_8038B150)) + lbl_8038B148)) / ((temp_f31 * ((temp_f31 * ((temp_f31 * ((lbl_8038B198 * temp_f31) + lbl_8038B190)) + lbl_8038B188)) + lbl_8038B180)) + lbl_8038B178)) * M2C_ERROR(/* Read from unset register $f1 */)) + (-((sp10 * sp10) - temp_f31) / (M2C_ERROR(/* Read from unset register $f1 */) + sp10))))));
}

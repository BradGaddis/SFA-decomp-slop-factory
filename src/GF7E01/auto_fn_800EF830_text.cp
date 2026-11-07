#include "types.h"

extern s32 fn_801F9500(void);
extern const f32 lbl_80389920;
extern const f32 lbl_80389924;
extern const f32 lbl_80389928;
extern const f64 lbl_80389908;

extern "C" s32 fn_800EF830(u8 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    u8 *var_r30;
    f32 temp_f28;
    s32 temp_r3;
    s32 var_r29;

    var_r30 = arg0;
    *(s32 *)(arg0 + 0x1DC) = arg1;
    var_r29 = 0;
    *(f32 *)(arg0 + 0x1E0) = farg0;
    temp_f28 = lbl_80389924 * farg1;
    do {
        *(f32 *)(var_r30 + 0x180) = (f32) fn_801F9500() / lbl_80389920;
        temp_r3 = fn_801F9500();
        var_r29 += 1;
        *(f32 *)(var_r30 + 0x184) = temp_f28 + ((lbl_80389928 * (f32) temp_r3) / lbl_80389920);
        var_r30 += 0xC;
    } while (var_r29 < 8);
    return temp_r3;
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2918;
extern f32 lbl_803861BC;
extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern s32 lbl_803861E0;
extern s32 lbl_803861E4;
extern const f32 lbl_803894F0;

void fn_800E1714(u32 arg0, f32 farg0) {
    u16 s0;
    f32 var_f31;
    s32 temp_r26;
    s32 temp_r27;
    s32 var_r22;
    s32 var_r24;
    s32 var_r30;
    u32 temp_r28;
    u32 var_r23;
    u8 *temp_r20;
    void *temp_r25;

    var_f31 = lbl_803861BC;
    if (M2C_FIELD(arg0, u8 *, 4) & 8) {
        var_f31 = M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_803894F0;
    }
    temp_r28 = fn_800DFEBC(arg0, var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if (fn_800D38E4(lbl_803861D8) != 0U) {
        var_r23 = 0U;
    } else {
        var_r23 = 0U;
        var_r24 = 0;
        var_r30 = 0;
        var_r22 = 0;
loop_8:
        temp_r20 = lbl_803861DC;
        if (var_r24 < (s32) M2C_FIELD(temp_r20, u8 *, 0x44)) {
            temp_r25 = lbl_803861D8;
            temp_r26 = lbl_803861E0;
            temp_r27 = lbl_803861E4;
            if (fn_800D85B8(*(temp_r20 + (var_r22 + 0x38)), arg0 + (M2C_FIELD(temp_r20, u8 *, 0x54) + var_r30), arg0 + 8, (u32) &lbl_802D2918, var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)) != 0) {
                var_r23 = 1U;
            }
            lbl_803861DC = temp_r20;
            var_r22 += 4;
            var_r24 += 1;
            var_r30 += 8;
            lbl_803861E4 = temp_r27;
            lbl_803861D8 = temp_r25;
            lbl_803861E0 = temp_r26;
            goto loop_8;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 4) & 8) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) & 0xFFFFFFF7);
    }
    if ((temp_r28 != 0) || (var_r23 != 0U)) {

    }
}
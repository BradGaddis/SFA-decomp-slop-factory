#include "types.h"

extern f32 fn_8015F068(s32);
extern s32 lbl_80385DE4;
extern f32 lbl_80385DEC;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387E48;
extern const f32 lbl_80387E78;
extern f32 lbl_80387F4C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385DF4;
extern f32 lbl_80387DEC;

/* extern */

void fn_8006D968(void) {
    s32 var_r31;
    f32 *var_r30;
    s32 var_r29;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f28;
    f32 var_f0;

    temp_f28 = lbl_80387E78;
    var_r29 = 0;
    temp_f29 = lbl_80387F4C;
    var_r31 = 0;
    temp_f30 = lbl_80387DE8;
    var_r30 = &lbl_80385DEC;
    temp_f31 = lbl_80387E48;
    do {
        var_f0 = (temp_f28 * fn_8015F068(((s32) lbl_80385DE4 >> 5) + var_r31)) - temp_f29;
        if (var_f0 > temp_f30) {
            var_f0 = temp_f30;
        }
        if (var_f0 < temp_f31) {
            var_f0 = temp_f31;
        }
        var_r29 += 1;
        *var_r30 = var_f0;
        var_r31 += 0x8000;
        var_r30 += 1;
    } while (var_r29 < 2);
}

void fn_8006DA40(void) {
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        M2C_FIELD(&lbl_80385DF4, f32 *, 0) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_80385DF4, f32 *, 4) = (f32) lbl_80387DE8;
    }
}

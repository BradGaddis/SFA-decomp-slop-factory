#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80230038;
__declspec(section ".data") extern M2C_UNK lbl_802CEC80;
extern const f32 lbl_803886DC;
extern const f32 lbl_803886E0;

void fn_80096390(void) {
    M2C_UNK *var_r29;
    f32 var_f1;
    s16 temp_r0;
    s16 temp_r30;
    s32 temp_r5;
    s32 var_r31;
    u8 *temp_r4;
    u32 b0;

    var_r31 = 0;
    var_r29 = &lbl_802CEC80;
    do {
        if ((s16) M2C_FIELD(var_r29, s16 *, 0x26) > 0) {
            temp_r5 = M2C_FIELD(var_r29, s16 *, 0x24) * 0x34;
            temp_r4 = (u8 *)&lbl_80230038 + temp_r5;
            temp_r30 = *(temp_r4 + ((var_r31 * 2) & 6));
            fn_80070C78(var_r29, (s32) temp_r4, temp_r5);
            var_f1 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
            if (var_f1 > lbl_803886DC) {
                temp_r0 = M2C_FIELD(var_r29, s16 *, 0x26);
                if ((temp_r0 < 0x1E0) != 0) {
                    var_f1 *= (f32) temp_r0 / lbl_803886E0;
                }
                fn_80016DE4((u32) temp_r30, (u32) var_r29, (u32) (var_r29 + 0x18), var_f1);
            }
        }
        var_r31 += 1;
        var_r29 += 0x2C;
    } while (var_r31 < 0x40);
}

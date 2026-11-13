#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern const f32 lbl_80387438;
extern const f32 lbl_8038743C;

s32 fn_8003A290(void *arg0, s32 arg1) {
    u32 *var_r6;

    var_r6 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r6 != NULL) && ((u32) *var_r6 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r6 = (unsigned int *)(NULL);
    }
    if (!(var_r6 == NULL)) {
        return arg1;
    }
        return 0;
        }
        if (M2C_FIELD(var_r6, f32 *, 0xF0) > lbl_80387438) {
        return arg1;
        }
        M2C_FIELD(var_r6, f32 *, 0xEC) = (f32) (M2C_FIELD(var_r6, f32 *, 0xEC) - (f32) arg1);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if ((M2C_FIELD(var_r6, f32 *, 0xEC) == lbl_80387438) || (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 6))) {
        M2C_FIELD(arg0, u32 **, 0) = (unsigned int *)(NULL);
        } else {
        M2C_FIELD(var_r6, f32 *, 0xF0) = (f32) ((f32) arg1 / lbl_8038743C);
}

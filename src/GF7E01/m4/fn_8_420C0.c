#include "types.h"

s32 fn_8_4A34C(void *, M2C_UNK, s32, s32, s32);     /* extern */
void *fn_8_4C968(void *, void *, M2C_UNK, M2C_UNK, void *); /* extern */
__declspec(section ".data") extern u8 lbl_8_data_2615;
__declspec(section ".data") extern u8 lbl_8_data_2614;

void fn_8_420C0(void *arg0, u8 *arg1, void *arg2) {
    u8 *var_r31;
    void *var_r30;
    void *var_r29;
    M2C_UNK var_r28;
    M2C_UNK var_r27;

    var_r31 = NULL;
    var_r30 = arg1 + 4;
    var_r28 = 1;
    var_r27 = 1;
    var_r29 = M2C_FIELD(arg1, void **, 4);
    while (var_r29 != NULL) {
        var_r30 = var_r29;
        if (fn_8_4A34C(arg2, 0, M2C_FIELD(arg2, s32 *, 0), M2C_FIELD(var_r29, s32 *, 0x14), M2C_FIELD(var_r29, s32 *, 0xC)) < 0) {
            var_r29 = M2C_FIELD(var_r29, void **, 0);
            var_r28 = 1;
        } else {
            var_r31 = var_r29;
            var_r29 = M2C_FIELD(var_r29, void **, 4);
            var_r28 = 0;
            var_r27 = 0;
        }
    }
    if ((var_r31 == NULL) || (fn_8_4A34C(var_r31 + 0xC, 0, M2C_FIELD(var_r31, s32 *, 0xC), M2C_FIELD(arg2, s32 *, 8), M2C_FIELD(arg2, s32 *, 0)) < 0)) {
        M2C_FIELD(arg0, void **, 0) = fn_8_4C968(arg1, var_r30, var_r28, var_r27, arg2);
        M2C_FIELD(arg0, u8 *, 4) = (u8) lbl_8_data_2614;
        return;
    }
    M2C_FIELD(arg0, void **, 0) = var_r31;
    M2C_FIELD(arg0, u8 *, 4) = (u8) lbl_8_data_2615;
}

#include "types.h"

s32 *fn_8001DBB8(M2C_UNK);                          /* extern */
f32 fn_80020510(void *, void *);                    /* extern */
void *fn_80025BE4(s32 *);                           /* extern */
void *memset(void *, int, u32);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A4AB8;
extern u32 lbl_80385AE4;

M2C_UNK *fn_8001FF80(void) {
    s32 *temp_r3;
    s32 *var_r31;
    u8 *temp_r3_2;

    if ((u32) M2C_FIELD(&lbl_802A4AB8, u32 *, 0) == (u32) lbl_80385AE4) {
        return &lbl_802A4AB8;
    }
    M2C_FIELD(&lbl_802A4AB8, u32 *, 0) = (u32) lbl_80385AE4;
    memset(&lbl_802A4AB8, 0, 0x34);
    var_r31 = NULL;
    temp_r3 = fn_8001DBB8(0);
    if (temp_r3 != NULL) {
        var_r31 = M2C_FIELD(temp_r3, s32 **, 0xF0);
        if (var_r31 == NULL) {
            var_r31 = temp_r3;
        }
    }
    M2C_FIELD(&lbl_802A4AB8, s32 **, 4) = temp_r3;
    if (temp_r3 != NULL) {
        M2C_FIELD(&lbl_802A4AB8, s32 *, 8) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
    }
    M2C_FIELD(&lbl_802A4AB8, s32 **, 0xC) = var_r31;
    if (var_r31 != NULL) {
        M2C_FIELD(&lbl_802A4AB8, s32 *, 0x10) = (s32) *var_r31;
    }
    if (var_r31 != NULL) {
        temp_r3_2 = fn_80025BE4(var_r31);
        if (temp_r3_2 != NULL) {
            M2C_FIELD(&lbl_802A4AB8, f32 *, 0x2C) = fn_80020510((u8 *)&lbl_802A4AB8 + 0x20, temp_r3_2 + 0x90);
            M2C_FIELD(&lbl_802A4AB8, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x40);
            M2C_FIELD(&lbl_802A4AB8, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x44);
            M2C_FIELD(&lbl_802A4AB8, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x48);
        }
    }
    return &lbl_802A4AB8;
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C4410;
__declspec(section ".data") extern M2C_UNK lbl_802C9640;
extern s32 lbl_80385AE4;
extern s32 lbl_80385F40;
extern s32 lbl_80385F44;
extern s32 lbl_80385F48;
extern s32 lbl_80385F4C;
extern u32 lbl_80385F50;
extern s32 lbl_80385F54;
extern u32 lbl_80385F58;
extern u32 lbl_80385F5C;
extern s32 lbl_80385F60;
extern s32 lbl_80385F64;
extern u32 lbl_80385F68;
extern s32 lbl_80385F6C;
extern s32 lbl_80385F70;
extern s32 lbl_80385F74;
extern s32 lbl_80385F78;

u32 fn_80095750(u32 arg0, u32 arg1) {
    s32 temp_ctr;
    u32 temp_ret;
    u32 temp_ret_2;
    phi_r5 * M2C_UNK;
    s32 phi_ctr;

    lbl_80385F44 = 0;
    M2C_FIELD(&lbl_802C4410, s8 *, 0x1488) = 0;
    M2C_FIELD(&lbl_802C4410, s8 *, 0x2914) = 0;
    M2C_FIELD(&lbl_802C4410, s8 *, 0x3DA0) = 0;
    M2C_FIELD(&lbl_802C4410, s8 *, 0x522C) = 0;
    lbl_80385F40 = 0;
    phi_r5 = &lbl_802C9640;
    phi_ctr = 0x61;
    do {
        M2C_FIELD(phi_r5, s32 *, 0) = 0;
        M2C_FIELD(phi_r5, s32 *, 4) = 0;
        M2C_FIELD(phi_r5, s32 *, 8) = 0;
        M2C_FIELD(phi_r5, s32 *, 0xC) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x10) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x14) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x18) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x1C) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x20) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x24) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x28) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x2C) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x30) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x34) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x38) = 0;
        M2C_FIELD(phi_r5, s32 *, 0x3C) = 0;
        temp_ctr = phi_ctr - 1;
        phi_r5 += 0x40;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    lbl_80385F48 = 0;
    lbl_80385F4C = 0;
    lbl_80385F58 = arg0;
    lbl_80385F54 = 0;
    lbl_80385F78 = 0;
    lbl_80385F74 = 0;
    if ((u32) lbl_80385F50 != 0) {
        fn_80160030((s32) lbl_80385F50);
    }
    temp_ret_2 = fn_8015FFD4((s32) lbl_80385F58);
    lbl_80385F50 = temp_ret_2;
    fn_8001747C((*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    lbl_80385F68 = arg1;
    lbl_80385F64 = 0;
    lbl_80385F60 = 0;
    lbl_80385F6C = 0;
    lbl_80385F70 = lbl_80385AE4;
    if ((u32) lbl_80385F5C != 0) {
        fn_80160030((s32) lbl_80385F5C);
    }
    temp_ret = fn_8015FFD4((s32) lbl_80385F68);
    lbl_80385F5C = temp_ret;
    return fn_8001747C((*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
}
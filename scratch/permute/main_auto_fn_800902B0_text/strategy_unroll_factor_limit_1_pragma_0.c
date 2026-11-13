#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_8008EB2C();
extern u32 fn_8008EBB0();

__declspec(section ".data") extern M2C_UNK lbl_8022244C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80385F18;
extern const M2C_UNK lbl_803885C0;

u32 fn_800902B0(u32 arg0, u32 arg1, u32 arg2) {
    f32 var_f1;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 == 0) {
        var_r3 = lbl_80385F18;
        if (var_r3 != 0) {
            goto block_4;
        }
        return 0U;
    }
block_4:
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, var_r3, -1U, 0x78U);
    var_f1 = M2C_BITWISE(f32, temp_ret);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x78;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_803885C0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8008EBB0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_8008EB2C);
        M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg2;
        M2C_FIELD(temp_r3, s16 *, 0x3A) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x3E) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x44) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3D) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3C) = 0;
        if (((s32) arg1 >= 0) && ((s32) arg1 < 0x4C)) {
            fn_8018DEB4(arg2, *((u8 *)&lbl_8022244C + (arg1 * 0xC)), 0U);
            var_f1 = M2C_BITWISE(f32, fn_8018E754((s32) arg2, (s32) (u32) (u64) fn_8018E7A8((s32) arg2)));
            M2C_FIELD(temp_r3, s16 *, 0x3E) = 1;
        }
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        if ((u32) lbl_80385F18 != 0) {
            M2C_FIELD((lbl_80385F18 + (4 * arg2)), u32 *, 0x38) = temp_r3;
        }
        fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return temp_r3;
    }
    return 0U;
}

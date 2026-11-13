#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80305948;
__declspec(section ".data") extern u8 lbl_80325948[];
extern const f32 lbl_8038AFA4;

u32 fn_8018B05C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    s32 var_r31;

    var_r31 = fn_8018D670((s32) (u16) arg0);
    if (var_r31 >= 0) {
        goto block_2;
    }
    goto block_5;
block_2:
    if (fn_8018D5DC((s32) (u16) var_r31) > (u16) arg1) {
        goto block_4;
    }
    var_r31 = 0x80000011;
    goto block_5;
block_4:
    /* add `extern f32 fn_8018C08C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r31 = fn_8018C08C((u32) (u16) var_r31, arg1, arg2, arg3, arg5, 0U, (u32) (s8) M2C_FIELD(*((u8 *)&lbl_80305948 + (var_r31 << 0xA) + ((arg1 * 4) & 0x3FFFC)), u8 *, 0x2B), lbl_8038AFA4);
block_5:
    *((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)) = farg0 / (f32) arg4;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 4) = (unsigned char **) arg4;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 0xC) = (unsigned char **) arg5;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 8) = 0;
    return (u32) var_r31;
}

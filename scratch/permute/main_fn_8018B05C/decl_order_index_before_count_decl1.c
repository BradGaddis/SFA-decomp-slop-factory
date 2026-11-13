#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80305948;
__declspec(section ".data") extern u8 lbl_80325948[];
extern const f32 lbl_8038AFA4;

void fn_8018B05C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    u16 s0;
    s32 temp_r3;

    temp_r3 = fn_8018D670((s32) (u16) arg0);
    if ((temp_r3 < 0) != 0) {

    } else if (fn_8018D5DC((s32) (u16) temp_r3) <= (u16) arg1) {

    } else {
        fn_8018C08C((u32) (u16) temp_r3, arg1, arg2, arg3, arg5, 0U, (u32) (s8) M2C_FIELD(*((u8 *)&lbl_80305948 + (temp_r3 << 0xA) + ((4 * arg1) & 0x3FFFC)), u8 *, 0x2B), lbl_8038AFA4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    *((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)) = farg0 / (f32) arg4;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 4) = (unsigned char **) arg4;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 0xC) = (unsigned char **) arg5;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg5, M2C_UNK *, 0) * 0x10)), u8 ***, 8) = 0;
}

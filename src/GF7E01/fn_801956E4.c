#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80335F60;

void fn_801956E4(u32 arg0, u32 arg1) {
    u8 *p;

    fn_8017B748(arg0, M2C_FIELD(&lbl_80335F60, u32 *, 0x28), M2C_FIELD(&lbl_80335F60, u32 *, 0x2C), 3U, 0U);
    fn_8017B748(arg1, M2C_FIELD(&lbl_80335F60, u32 *, 0x28), M2C_FIELD(&lbl_80335F60, u32 *, 0x2C), 3U, 0U);
    fn_8017BAAC(arg0, (u32) ((u8 *)&lbl_80335F60 + 0xE4), 0U);
    fn_8017BAAC(arg1, (u32) ((u8 *)&lbl_80335F60 + 0xE8), 0U);
    M2C_FIELD(&lbl_80335F60, u32 *, 0xEC) = arg0;
    M2C_FIELD(&lbl_80335F60, u32 *, 0xF0) = arg1;
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295AD4;
__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
__declspec(section ".data") extern M2C_UNK lbl_80295B44;
__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295B78;
__declspec(section ".data") extern M2C_UNK lbl_80295C34;
extern s32 lbl_80386AA0;
extern u32 lbl_80386AA4;

void fn_8017A568(void) {
    u32 temp_r3;

    lbl_80386AA0 = 0;
    temp_r3 = fn_80177750(0x74U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_80295B78;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x14) = &lbl_80295B6C;
        M2C_FIELD(temp_r3, s32 *, 0x18) = -1;
        M2C_FIELD(temp_r3, s16 *, 0x20) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x22) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x2C) = -1;
        M2C_FIELD(temp_r3, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x34) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x14) = &lbl_80295C34;
        M2C_FIELD(temp_r3, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x14) = &lbl_80295B44;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x4C) = &lbl_80295B6C;
        M2C_FIELD(temp_r3, s32 *, 0x50) = -1;
        M2C_FIELD(temp_r3, s16 *, 0x58) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x5A) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x64) = -1;
        M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x4C) = &lbl_80295AFC;
        M2C_FIELD(temp_r3, s16 *, 0x70) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x4C) = &lbl_80295AD4;
    }
    lbl_80386AA4 = temp_r3;
    fn_8017D290(temp_r3);
}

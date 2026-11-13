#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80297240;

u32 fn_801AA628(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 *temp_r4;
    u32 temp_r29;
    u8 *phi_r30;

    M2C_FIELD(arg3, void **, 0) = NULL;
    M2C_FIELD(arg3, s32 *, 4) = 0;
    temp_r4 = M2C_FIELD(arg0, void **, 0);
    temp_r29 = (unsigned int) (temp_r4 + M2C_FIELD(arg0, s32 *, 4));
    phi_r30 = temp_r4;
loop_7:
    if ((u32) phi_r30 >= (unsigned int) temp_r29) {
        goto block_8;
    }
    if (strncmp(phi_r30, (void *) arg1, 7) == 0) {
        M2C_FIELD(arg3, void **, 0) = (void *) (phi_r30 + 0x10);
        M2C_FIELD(arg3, s32 *, 4) = (s32) ((((((((((((*((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 8) * 4)) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 9) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xA) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xB) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xC) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xD) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xE) * 4)));
block_8:
        if ((u32) phi_r30 < (unsigned int) temp_r29) {
            return (u32) phi_r30;
        }
        return 0U;
    }
    if ((arg2 != 0) && (strncmp(phi_r30, (void *) arg2, 7) == 0)) {
        return 0U;
    }
    phi_r30 = (((((((((((*((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 8) * 4)) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 9) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xA) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xB) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xC) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xD) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(phi_r30, u8 *, 0xE) * 4)) + phi_r30 + 0x10;
    goto loop_7;
}

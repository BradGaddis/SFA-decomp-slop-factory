#include "types.h"

M2C_UNK fn_8001A24C();                              /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, void *);             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029E2C0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_8001AFD8(void *arg0) {
    s32 temp_r3;

    if ((s8) M2C_FIELD(arg0, u8 *, 0x54) != 0) {
        fn_8001A24C();
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x54);
        if ((s8) temp_r3 < 0) {
            temp_r3 = temp_r3 + 1;
            M2C_FIELD(arg0, u8 *, 0x54) = temp_r3;
            if ((s8) temp_r3 == 0) {
                *((u32 *)((u8 *)&lbl_8029E2C0 + (M2C_FIELD(arg0, s32 *, 0x50) * 4))) = 0;
            }
        }
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x4C) != 0) {
        if ((u32) *M2C_FIELD(arg0, u32 **, 0x40) != (u32) M2C_FIELD(arg0, u32 *, 0x44)) {
            fn_8003CFD0(&lbl_802B2900, arg0);
        }
    } else if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}

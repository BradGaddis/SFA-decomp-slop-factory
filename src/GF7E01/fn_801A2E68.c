#include "types.h"

M2C_UNK fn_8019D9A8();                              /* extern */
u32 fn_8019DBB0();                                  /* extern */
M2C_UNK fn_8019DBD0();                              /* extern */
M2C_UNK fn_801A55EC(s32, M2C_UNK);                  /* extern */
M2C_UNK fn_801A560C(s32, M2C_UNK);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217978;

u32 fn_801A2E68(u32 arg0) {
    u32 temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void *temp_r4;
    void *temp_r4_2;

    if (arg0 == 0) {
        return fn_8019EA08((u32) &lbl_80217978);
    }
    temp_r3 = M2C_FIELD(arg0, u32 *, 8);
    if (temp_r3 != 0) {
        fn_801A1A48(temp_r3);
    }
    fn_8019DBD0();
    if ((s32) M2C_FIELD(arg0, u8 *, 2) == 4) {
        fn_801A834C(M2C_FIELD(arg0, u32 *, 0x94));
        temp_r3_2 = M2C_FIELD(arg0, void ***, 0x14);
        if (temp_r3_2 != NULL) {
            temp_r4 = *temp_r3_2;
            M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0x14)(temp_r3_2);
        }
    }
    fn_8019DBD0();
    fn_801A560C(M2C_FIELD(arg0, s32 *, 0xC), 0);
    fn_801A55EC(M2C_FIELD(arg0, s32 *, 0xC), 0);
    fn_80198DC0(M2C_FIELD(arg0, u32 *, 4));
    if ((s32) M2C_FIELD(arg0, u8 *, 2) == 2) {
        temp_r3_3 = M2C_FIELD(arg0, void ***, 0x14);
        if (temp_r3_3 != NULL) {
            M2C_FIELD(arg0, void ***, 0x14) = NULL;
            temp_r4_2 = *temp_r3_3;
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r3_3);
        }
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
        fn_8019D9A8(M2C_FIELD(arg0, u32 *, 0x74));
    }
    M2C_FIELD(arg0, void ***, 0x14) = NULL;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0;
    fn_8019DBB0();
    return fn_8019DBB0();
}

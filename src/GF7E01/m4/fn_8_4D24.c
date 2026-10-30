#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8_data_A78;
__declspec(section ".data") extern M2C_UNK lbl_8_data_A8C;

void fn_8_4D24(void *arg0, s32 arg1) {
    M2C_FIELD(fn_801EF850(M2C_FIELD(arg0, u32 *, 0xD4), 4U, (u32) &lbl_8_data_A8C, (u32) &lbl_8_data_A78, 0U), s32 *, 0x14) = arg1;
}

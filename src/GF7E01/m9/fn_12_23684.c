#include "types.h"

M2C_UNK fn_8001FD28();                              /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_D54;

void fn_12_23684(u8 *arg0) {
    fn_8001FD28();
    fn_80016D70(0x164FU, arg0 + 0x124, lbl_12_rodata_D54);
    fn_8001FCF0(arg0);
}

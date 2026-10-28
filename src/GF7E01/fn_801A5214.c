#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_80350F48;
void fn_801A5214(void) {
    u8 *p = (u8 *) &lbl_80350F48;
    while (*(s32 *) (p + 0xCAC) == 1) {
        *(s32 *) (p + 0x10) += 1;
    }
    *(s32 *) (p + 0xCA8) = 1;
}

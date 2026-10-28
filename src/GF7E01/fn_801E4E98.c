#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BC84;

void fn_801E3E14(s32);
void fn_801E0538(void *, ...);

s32 fn_801E4E98(void *arg0) {
    if (fn_801D7124(M2C_FIELD(arg0, s32 *, 0x40)) != 0) {
        fn_801E3E14(-0x133);
        fn_801E0538(&lbl_8021BC84);
        return -0x133;
    }
    return 0;
}

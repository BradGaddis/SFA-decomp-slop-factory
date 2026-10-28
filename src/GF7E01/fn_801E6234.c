#include "types.h"

s32 fn_801E5250();
void fn_801E0538(void *, ...);
u32 fn_801E1170(u32);
void fn_801E0F04(u32, void *, void *);
void fn_801AF44C(u32, void *, u32);
__declspec(section ".data") extern M2C_UNK lbl_8021BF10;
__declspec(section ".data") extern M2C_UNK lbl_8021BF44;

void fn_801E6234(u32 arg0, u32 *arg1, u32 arg2) {
    u8 buf[0x80];
    u32 var;

    if (fn_801E5250() == 0) {
        fn_801E0538(&lbl_8021BF10);
    } else if (*arg1 == 0) {
        fn_801E0538(&lbl_8021BF44);
    } else {
        var = fn_801E1170(arg0);
        fn_801E0F04(arg0, arg1, buf);
        fn_801AF44C(var, buf, arg2);
    }
}

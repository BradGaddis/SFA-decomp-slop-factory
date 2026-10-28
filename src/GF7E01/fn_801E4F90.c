#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BD28;

void fn_801E0538(void *, ...);
void fn_801E03A0(void *);

void fn_801E4F90(u32 arg0) {
    s32 var_r0;

    if (arg0 == 0) {
        var_r0 = 0;
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 4);
    }
    if (var_r0 == 0) {
        fn_801E0538(&lbl_8021BD28);
        return;
    }
    fn_801E03A0((void *) arg0);
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BCFC;

u32 fn_801E0538(u32 arg0, ...);

u32 fn_801E4F3C(u32 arg0) {
    s32 var_r0;

    if (arg0 == 0) {
        var_r0 = 0;
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 4);
    }
    if (var_r0 == 0) {
        fn_801E0538((u32) &lbl_8021BCFC);
        return 0U;
    }
    return fn_801E037C((void *) arg0);
}

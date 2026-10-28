#include "types.h"

__declspec(section ".data") extern char lbl_8021BCCC[];

u32 fn_801E0538(char *fmt, ...);

u32 fn_801E4EE8(u32 arg0) {
    s32 var_r0;

    if (arg0 == 0) {
        var_r0 = 0;
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 4);
    }
    if (var_r0 == 0) {
        fn_801E0538(lbl_8021BCCC);
        return 0U;
    }
    return M2C_FIELD(arg0, u32 *, 0x1D4);
}

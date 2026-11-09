#include "types.h"

__declspec(section ".data") extern u32 lbl_8036AAA0;
extern u8 lbl_8036AAAC[];

extern u32 fn_801B4FC4(s32 a, s32 b);
extern void fn_801BE2E8(void *p);

u32 fn_801B7584(u32 arg0) {
    register u32 i;
    register u8 *p;
    s32 var_r0;

    lbl_8036AAA0 = arg0;
    if (arg0 == 0) {
        var_r0 = -1;
    } else if (M2C_FIELD(arg0, s32 *, 0x188) != 2) {
        var_r0 = -1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return fn_801B4FC4(0, -0xFCFDFF);
    }
    fn_801BE2E8((void *) arg0);
    if (M2C_FIELD(lbl_8036AAAC, s32 *, 0x48) & 0x10000000) {
        p = (u8 *) arg0;
        for (i = 0; i < 0x1380; i += 0x20) {
            asm {
                dcbi p, i
            }
        }
    }
    M2C_FIELD(arg0, s32 *, 0x188) = 1;
    return 0;
}

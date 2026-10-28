#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;

u32 fn_8018CE38(u32 arg0, u32 arg1) {
    u8 *p = (u8 *) & lbl_802FD048 + arg1 * 0x48;
    s32 i;

    for (i = arg1; i < 0x100; i++) {
        u32 v = *(u32 *) (p + 0x2C);
        if ((arg0 == v) && (v != 0U)) {
            return i;
        }
        p += 0x48;
    }
    return 0x80000014U;
}

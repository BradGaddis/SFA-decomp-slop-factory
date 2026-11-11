#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
#define U(o, off) (*(u32 *)((u8 *)(o) + (off)))

u32 fn_8018CCF4(u32 arg0) {
    u8 *p = (u8 *)&lbl_802FD048;
    u32 i = 0;
    s32 n;
    s32 k;
    u32 v;
    for (n = 0x20; n != 0; n--) {
        for (k = 0; k < 8; k++) {
            v = U(p, 0x2c);
            if ((arg0 == v) && (v != 0U)) {
                return i;
            }
            p += 0x48;
            i += 1;
        }
    }
    return 0x80000014U;
}

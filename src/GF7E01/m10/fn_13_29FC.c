#include "types.h"

extern void *lbl_13_bss_3F0[];

s32 fn_13_29FC(u32 id) {
    if (id >= 0x15) {
        return -1;
    }
    lbl_13_bss_3F0[id] = 0;
    return 0;
}

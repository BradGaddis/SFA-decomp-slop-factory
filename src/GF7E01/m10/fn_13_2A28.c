#include "types.h"

extern void *lbl_13_bss_3F0[];

s32 fn_13_2A28(u32 id, void *val) {
    if (id >= 0x15) {
        return -1;
    }
    lbl_13_bss_3F0[id] = val;
    return 0;
}

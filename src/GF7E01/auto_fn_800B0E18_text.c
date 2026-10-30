#include "types.h"

extern u8* lbl_80386070;
extern void fn_801FA8E4(u8* p);

void fn_800B0E18(u32 idx, u32 v) {
    if (v != 0) {
        fn_801FA8E4(lbl_80386070 + idx * 16 + 0x1E1);
    } else {
        lbl_80386070[idx * 16 + 0x1E1] = 0;
    }
}

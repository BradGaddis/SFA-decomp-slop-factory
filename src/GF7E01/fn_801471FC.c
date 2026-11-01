#include "types.h"

extern u64 OSGetTime();
extern void fn_80146F7C(u32);
extern u32 lbl_803867E0;
extern volatile u64 lbl_803867E8;

void fn_801471FC(void) {
    if (lbl_803867E0 == 2U) {
        lbl_803867E0 = 0U;
        fn_80146F7C((u32)(OSGetTime() - lbl_803867E8) >> 2);
    } else {
        lbl_803867E0 = 1U;
    }
}

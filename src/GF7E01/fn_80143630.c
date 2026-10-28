#include "types.h"
extern u32 fn_801435D0();

extern u32 lbl_803866E8;

u32 fn_80143630(u32 arg0) {
    u32 temp_r31;

    temp_r31 = lbl_803866E8;
    lbl_803866E8 = arg0;
    if (arg0 != 0) {
        fn_80139B28((u32) fn_801435D0);
    } else {
        fn_80139BF4((u32) fn_801435D0);
    }
    return temp_r31;
}

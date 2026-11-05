#include "types.h"

extern u8 lbl_8_rodata_AB1[];

u8 *fn_8_39DA8(u8 *p) {
    u8 *v = *(u8 **) (p + 8);

    if (v == 0) {
        return lbl_8_rodata_AB1;
    }
    return v;
}

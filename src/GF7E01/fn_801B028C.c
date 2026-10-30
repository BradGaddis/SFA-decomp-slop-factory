#include "types.h"

extern u8 lbl_80219F88[];
extern u32 lbl_803662D0[];

void fn_801B028C(void) {
    u8* value = lbl_80219F88;
    u32* dest = lbl_803662D0;

    *dest = (u32) value;
}

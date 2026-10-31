#include "types.h"

extern void MWTRACE(u32, ...);
extern char lbl_8021C44C[];
extern char lbl_8021C454[];

void fn_801EAF04(u8 *data, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MWTRACE(8, lbl_8021C44C, data[i]);
        if (i % 16 == 15) {
            MWTRACE(8, lbl_8021C454);
        }
    }
    MWTRACE(8, lbl_8021C454);
}

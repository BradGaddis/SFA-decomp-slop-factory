#include "types.h"

extern const f32 lbl_80387CF8;

void fn_8005EFCC(void *arg0) {
    s32 temp_r5;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r5 > 0) {
        fn_800C6924((f32) (temp_r5 - M2C_FIELD(arg0, s32 *, 0x3C)) / (f32) temp_r5);
        return;
    }
    fn_800C6924(lbl_80387CF8);
}

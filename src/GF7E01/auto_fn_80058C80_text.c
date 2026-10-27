#include "types.h"

M2C_UNK fn_8003E054(M2C_UNK, f32, f32, f32, f32);   /* extern */
M2C_UNK fn_800FCD50();                              /* extern */
extern f32 lbl_80387A9C;
extern f32 lbl_80387AA0;
extern f32 lbl_80387AA4;

void fn_80058C80(void *arg0) {
    if ((u32) M2C_FIELD(arg0, u32 *, 0x38) != 0U) {
        fn_8003E054(0xB3, lbl_80387A9C, lbl_80387A9C, lbl_80387AA0, lbl_80387AA4);
    }
    fn_800FCD50();
}

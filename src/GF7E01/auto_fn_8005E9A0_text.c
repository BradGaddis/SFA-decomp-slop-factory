#include "types.h"

M2C_UNK fn_8005E508(M2C_UNK);                       /* extern */
M2C_UNK fn_80160030();                              /* extern */
extern u32 lbl_80385D7C;

void fn_8005E9A0(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x38);
    switch (temp_r0) {                              /* irregular */
    case 0:
        fn_8005E508(0);
        return;
    case 1:
        if ((u32) lbl_80385D7C != 0U) {
            fn_80160030(lbl_80385D7C);
            lbl_80385D7C = 0U;
        }
        /* fallthrough */
    case 2:
        if ((u32) lbl_80385D7C != 0U) {
            fn_80160030(lbl_80385D7C);
            lbl_80385D7C = 0U;
        }
        return;
    }
}

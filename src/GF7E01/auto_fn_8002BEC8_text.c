#include "types.h"

M2C_UNK fn_80067B58(s16);                              /* extern */
M2C_UNK fn_80091020(f32, s32);                           /* extern */
extern const f32 lbl_803871EC;

void fn_8002BEC8(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x318) != -1) {
        fn_80091020(lbl_803871EC, M2C_FIELD(arg0, s32 *, 0x318));
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x31C) != -1) {
        fn_80091020(lbl_803871EC, M2C_FIELD(arg0, s32 *, 0x31C));
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x320) != -1) {
        fn_80091020(lbl_803871EC, M2C_FIELD(arg0, s32 *, 0x320));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDC) >= 0) {
        fn_80067B58(M2C_FIELD(arg0, s16 *, 0xDC));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x3B4) >= 0) {
        fn_80067B58(M2C_FIELD(arg0, s16 *, 0x3B4));
    }
}

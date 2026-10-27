#include "types.h"

M2C_UNK fn_80177900(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_80196720();                              /* extern */
extern void *lbl_80386018;

void fn_800A2C14(void) {
    if ((void *) lbl_80386018 != NULL) {
        fn_80177900(0x10002, 7);
        fn_80196720();
        fn_80177900(0x10002, 0);
        M2C_FIELD(lbl_80386018, s32 *, 0xE0) = -1;
        M2C_FIELD(lbl_80386018, s32 *, 0x38) = (s32) (M2C_FIELD(lbl_80386018, s32 *, 0x38) + 1);
    }
}

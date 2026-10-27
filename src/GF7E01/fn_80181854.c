#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
extern void *lbl_80386AE8;
extern void *lbl_80386AF0;

s32 fn_80181854(void) {
    s32 temp_r3;
    s32 temp_r4;

    fn_801818A4();
    temp_r4 = M2C_FIELD(lbl_80386AF0, s32 *, 0);
    temp_r3 = M2C_FIELD(lbl_80386AF0, s32 *, 8);
    lbl_80386AF0 = lbl_80386AE8;
    return temp_r3 - temp_r4;
}

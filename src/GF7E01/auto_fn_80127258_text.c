#include "types.h"

M2C_UNK fn_8012764C();                              /* extern */
M2C_UNK fn_80127C70();                              /* extern */
M2C_UNK fn_80127D6C();                              /* extern */
extern s32 lbl_80386458;

void fn_80127258(void *arg0) {
    fn_80127C70();
    fn_8012764C();
    fn_80127D6C();
    M2C_FIELD(arg0, s32 *, 0x7C) = (s32) (M2C_FIELD(arg0, s32 *, 0x7C) + 1);
    lbl_80386458 += 1;
}

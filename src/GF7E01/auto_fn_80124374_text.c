#include "types.h"

M2C_UNK fn_8008ACC0(f32, f32, f32);                 /* extern */
M2C_UNK fn_80162610(M2C_UNK);                       /* extern */
extern f32 lbl_8038A804;

void fn_80124374(f32 *arg0) {
    f32 temp_f1;

    fn_80162610(1);
    temp_f1 = (lbl_8038A804 * *arg0) + lbl_8038A804;
    fn_8008ACC0(temp_f1, temp_f1, temp_f1);
}

#include "types.h"

M2C_UNK fn_800D4BA4(void *);                        /* extern */
M2C_UNK fn_800D59A0(void *, M2C_UNK, f32, f32);     /* extern */
extern f32 lbl_80389708;
extern f32 lbl_8038970C;

void fn_800E8874(void *arg0) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0xE4);
    if ((temp_r3 == NULL) || (M2C_FIELD(temp_r3, f32 *, 8) < lbl_8038970C)) {
        fn_800D59A0(arg0, 0, lbl_80389708, lbl_80389708);
    }
    fn_800D4BA4(arg0);
}

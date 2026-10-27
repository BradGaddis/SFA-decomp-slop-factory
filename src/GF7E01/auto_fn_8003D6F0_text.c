#include "types.h"

f32 fn_80070990(s32, void *, f32);                  /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_801621B0(s32, f32);                      /* extern */
extern f32 lbl_803874F0;
extern f32 lbl_803874F4;

void fn_8003D6F0(u8 *arg0) {
    f32 temp_f1;
    void *temp_r31;

    temp_r31 = arg0 + 0x40;
    temp_f1 = fn_80070990(M2C_FIELD(arg0, s32 *, 0xA8), temp_r31, lbl_803874F0);
    if (temp_f1 > lbl_803874F4) {
        fn_8015D214(temp_r31);
        fn_801621B0(M2C_FIELD(temp_r31, s32 *, 0x68), temp_f1);
    }
}

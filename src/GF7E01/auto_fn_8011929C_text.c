#include "types.h"

f32 fn_80070990(s32, void *, f32);                  /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_801621B0(s32, f32);                      /* extern */
extern f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;

void fn_8011929C(u8 *arg0) {
    f32 temp_f1;

    temp_f1 = fn_80070990(M2C_FIELD(arg0, s32 *, 0xA8), arg0 + 0x40, lbl_8038A5D4);
    if ((lbl_8038A5D8 != temp_f1) && ((s32) M2C_FIELD(arg0, u8 *, 0xFD) == 1)) {
        fn_8015D214(arg0 + 0x40);
        fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), temp_f1);
    }
}

#include "types.h"

f32 fn_80070990(M2C_UNK, s32, f32);                 /* extern */
M2C_UNK fn_8015D214(s32);                           /* extern */
M2C_UNK fn_801621B0(M2C_UNK, f32);                  /* extern */
M2C_UNK fn_80162610(M2C_UNK);                       /* extern */
extern f32 lbl_803888BC;
extern f32 lbl_803888C4;

void fn_8009B3C0(s32 arg0) {
    f32 temp_f1;

    temp_f1 = fn_80070990(0x55C, arg0 + 0x40, lbl_803888BC);
    if (temp_f1 > lbl_803888C4) {
        fn_80162610(1);
        fn_8015D214(arg0 + 0x40);
        fn_801621B0(0x55C, temp_f1);
    }
}

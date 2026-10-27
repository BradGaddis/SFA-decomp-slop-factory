#include "types.h"

M2C_UNK fn_800D335C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
extern s16 lbl_80385F96;
extern f32 lbl_803887E8;

void fn_800988D4(u8 *arg0) {
    M2C_UNK sp8;

    if ((s16) M2C_FIELD(arg0, s16 *, 0x17A) < 6) {
        fn_800D335C(&sp8, 0, 0, 0xB4, arg0 + 0x100, 0, 0, 1, lbl_803887E8);
    }
    lbl_80385F96 -= 1;
}

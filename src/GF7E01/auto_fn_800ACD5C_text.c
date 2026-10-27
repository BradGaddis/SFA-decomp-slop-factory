#include "types.h"

s32 fn_800ACF04(s32, M2C_UNK);                      /* extern */
M2C_UNK fn_8015D25C(void *);                        /* extern */
M2C_UNK fn_80177900(M2C_UNK, s32);                  /* extern */
extern u8 *lbl_80386070;

s32 fn_800ACD5C(void) {
    s32 var_r3;

    if ((void *) lbl_80386070 == NULL) {
        return 0;
    }
    M2C_FIELD(lbl_80386070, u8 *, 0xE6) = 0U;
    M2C_FIELD(lbl_80386070, u8 *, 0xE6) = (u8) (M2C_FIELD(lbl_80386070, u8 *, 0xE6) | 1);
    fn_80177900(1, M2C_FIELD(lbl_80386070, s32 *, 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    var_r3 = 0;
    do {
        var_r3 = fn_800ACF04(var_r3, -1);
    } while (var_r3 >= 0);
    fn_80177900(1, 2);
    return M2C_FIELD(lbl_80386070, s32 *, 0x218);
}

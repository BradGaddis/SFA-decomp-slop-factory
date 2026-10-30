#include "types.h"

__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
extern M2C_UNK lbl_802995E0;

void fn_6_65C(u32 arg0, u32 arg1) {
    u32 var_r5;

    switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) { /* irregular */
    default:
        var_r5 = 0;
        break;
    case 2:
        var_r5 = (arg0 * 0x7E) - 0x3F;
        break;
    case 3:
        var_r5 = (arg0 * 0x3F) - 0x3F;
        break;
    case 4:
        var_r5 = (arg0 * 0x2A) - 0x3F;
        break;
    }
    fn_800916E8(arg0, arg1, var_r5, 0U, 0U, lbl_6_rodata_510, lbl_6_rodata_514);
}

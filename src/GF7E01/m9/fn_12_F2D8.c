#include "types.h"

M2C_UNK fn_12_F328();                               /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_740;

void fn_12_F2D8(u32 arg0, void *arg1) {
    if (!(M2C_FIELD(arg1, u8 *, 0x31) & 0xF)) {
        fn_12_F328();
        return;
    }
    fn_80123490(arg0, (u32) arg1, (u32) fn_12_F328, 0x40U, 0U, lbl_12_rodata_740);
}

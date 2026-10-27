#include "types.h"

M2C_UNK fn_800A5D6C(s32, s32, s32, s32, s32);       /* extern */
M2C_UNK fn_8015D1C4();                              /* extern */

void fn_800A519C(s32 arg0) {
    fn_8015D1C4();
    fn_800A5D6C(arg0 + 0xE0, arg0 + 0xD0, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110);
}

#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
M2C_UNK fn_8017AEF8(M2C_UNK);                       /* extern */
M2C_UNK fn_8017CD80(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_80195628();                              /* extern */
M2C_UNK fn_8019586C();                              /* extern */
extern s32 lbl_80386138;

void fn_800C3108(void *arg0) {
    u32 value = M2C_FIELD(arg0, u32 *, 0xAC);

    if (value != 0U) {
        fn_80160030(value);
    }
    fn_8019586C();
    fn_80195628();
    fn_8017CD80(1, 0x11000000);
    fn_8017AEF8(0x11000000);
    fn_8017CD80(1, 0x11000001);
    fn_8017AEF8(0x11000001);
    lbl_80386138 = 0;
}

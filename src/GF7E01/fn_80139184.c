#include "types.h"

s32 fn_8012D674();                                  /* extern */
extern s32 lbl_80386560;
extern s32 lbl_80386564;
extern s32 lbl_80386568;
extern s32 lbl_8038656C;

s32 fn_80139184(void) {
    if ((u32) (lbl_8038656C + 0x5A010000) == 0x5AU) {
        return 0;
    }
    if (!(fn_8012D674() & 0x10000000)) {
        lbl_80386568 = 0;
        return 2;
    }
    lbl_80386568 = 0xA5FF005A;
    lbl_80386560 = 0;
    lbl_80386564 = 1;
    return 0;
}

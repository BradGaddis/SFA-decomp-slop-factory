#include "types.h"

extern s32 lbl_80386968;
extern s32 fn_8017528C(void);
extern void fn_80182D2C(s32);
extern void fn_801818A4(void);

s32 fn_80169BE8(s32 *out) {
    if (lbl_80386968 == 0x10) {
        return 0;
    }
    *out = fn_8017528C();
    fn_80182D2C(lbl_80386968);
    fn_801818A4();
    return fn_8017528C() - *out;
}

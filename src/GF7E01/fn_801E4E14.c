#include "types.h"

__declspec(section ".data") extern char lbl_8021BBF8;
__declspec(section ".data") extern char lbl_8021BC28;
void fn_801E0538(char *, ...);
s32 fn_801E5250(u32);
void fn_801E4B4C(u32, u32, u32, s32);

void fn_801E4E14(u32 arg0, u32 arg1) {
    if (fn_801E5250(arg0) == 0) {
        fn_801E0538(&lbl_8021BBF8);
        return;
    }
    if (arg1 == 0) {
        fn_801E0538(&lbl_8021BC28);
        return;
    }
    fn_801E4B4C(arg0, arg1, 0U, -1);
}

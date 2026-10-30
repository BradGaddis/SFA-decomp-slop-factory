#include "types.h"

extern u8 lbl_8021AE8C[];

s32 fn_801E5250(u8 *);
void fn_801E0538(const char *, ...);
void fn_801AD634(u8 *, s32, s32);
void fn_801AD62C(u8 *, s32);

void fn_801E0DF4(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;

    if (fn_801E5250(arg0) == 0) {
        fn_801E0538((const char *)lbl_8021AE8C);
        return;
    }
    p = *(u8 **)(arg0 + 0xAC);
    fn_801AD634(p, arg1, arg2);
    fn_801AD62C(p, 0);
}

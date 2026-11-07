#include "types.h"

extern u8 lbl_8021B644[];
void fn_801E0538(const char *, ...);
s32 fn_801E3A80(void);
s32 fn_801E11B8(u32, u32);
s32 fn_801E0DD0(u8 *);

s32 fn_801E39FC(u8 *arg0) {
    s32 a;
    s32 b;

    if (arg0 == NULL) {
        fn_801E0538((const char *)lbl_8021B644);
        return 0;
    }
    a = fn_801E3A80();
    b = fn_801E11B8(*(u32 *)(arg0 + 8), *(u32 *)(arg0 + 0xC));
    if (fn_801E0DD0(arg0) == 1) {
        b += 0x20000;
    }
    return a + b;
}

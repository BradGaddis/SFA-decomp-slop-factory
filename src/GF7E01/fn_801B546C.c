#include "types.h"

s32 fn_801B73DC(u8* a, u32* out);
s32 fn_801B4FC4(s32 a, u32 b);

s32 fn_801B546C(u8* a, u32* out) {
    if (fn_801B73DC(a, out) != 0) {
        return fn_801B4FC4(0, 0xFF03020D);
    }
    *out = *(u32*) (a + 0x2A8);
    return 0;
}

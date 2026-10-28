#include "types.h"

extern s32 fn_801B73DC();
extern s32 fn_801B4FC4();

s32 fn_801B5330(u8 *self, u32 *out1, u32 *out2) {
    if (fn_801B73DC(self) != 0) {
        return fn_801B4FC4(0, 0xFF03020E);
    }
    *out1 = *(u32 *)(self + 0x2B4);
    *out2 = *(u32 *)(self + 0x2B8);
    return 0;
}

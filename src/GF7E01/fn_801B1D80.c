#include "types.h"

s32 fn_801B23D0(void* self, u32 a, u32 b);
s32 fn_801B24B4(s32 a, u32 b);

void fn_801B1D80(u8* self, u32 a, u32 b, u32* out1, u32* out2) {
    *out1 = 0;
    *out2 = 0;
    if (fn_801B23D0(self, a, b) != 0) {
        fn_801B24B4(0, 0xFF020301);
        return;
    }
    ((void (*)(u8*, u32, u32, u32*, u32*)) *(void**) (self + 0xD4))(self, a, b, out1, out2);
}

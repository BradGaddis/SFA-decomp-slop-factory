#include "types.h"

extern s32 __CARDGetControlBlock();
extern s32 __CARDPutControlBlock();

s32 CARDClose(u32 *self) {
    u32 handle;
    s32 r = __CARDGetControlBlock(*self, &handle);

    if (r < 0) {
        return r;
    }
    *self = (u32)-1;
    return __CARDPutControlBlock(handle, 0);
}

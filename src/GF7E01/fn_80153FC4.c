#include "types.h"

extern s32 fn_8014F960();
extern s32 fn_8014FA18();

s32 fn_80153FC4(u32 *self) {
    u32 handle;
    s32 r = fn_8014F960(*self, &handle);

    if (r < 0) {
        return r;
    }
    *self = (u32)-1;
    return fn_8014FA18(handle, 0);
}

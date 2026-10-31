#include "types.h"

extern s32 CARDSetStatusAsync(void *, s32, s32, void *);
extern s32 fn_8014FBFC(void *);
extern void fn_8014E7E0(void);

s32 fn_80155194(void *self, s32 a, s32 b) {
    s32 r = CARDSetStatusAsync(self, a, b, fn_8014E7E0);

    if (r < 0) {
        return r;
    }
    return fn_8014FBFC(self);
}

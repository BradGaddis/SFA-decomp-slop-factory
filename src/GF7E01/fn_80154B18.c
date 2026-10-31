#include "types.h"
s32 CARDWriteAsync(void* a, u32 b, u32 c, u32 d, void* e);
void fn_8014FBFC(u32 x);
void fn_8014E7E0(void);
s32 fn_80154B18(void* a, u32 b, u32 c, u32 d) {
    s32 r = CARDWriteAsync(a, b, c, d, fn_8014E7E0);
    if (r < 0) return r;
    fn_8014FBFC(*(u32*)a);
}

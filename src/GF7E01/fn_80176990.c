#include "types.h"

void DCFlushRangeNoSync(u32, u32);
void fn_8012D470(void);
void fn_80175544(u32, u32);

s32 fn_80176990(u32 *arg0, u32 arg1, u32 arg2) {
    u32 i;
    u32 orig = arg2;
    u32 *p = arg0;

    for (i = 0; i < arg1; i++, p += 2) {
        if (arg2 & 1) {
            DCFlushRangeNoSync(p[0], p[1]);
        }
        arg2 >>= 1;
    }
    if (orig != 0) {
        fn_8012D470();
    }
    fn_80175544((u32)arg0, arg1);
    return 0;
}

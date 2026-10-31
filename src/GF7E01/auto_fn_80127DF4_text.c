#include "types.h"

s32 CARDProbeEx(u32, u32 *, u32 *);

u32 fn_80127DF4(u32 arg0) {
    u32 a;
    u32 b;

    switch (CARDProbeEx(arg0, &a, &b)) {
    case -3:
        return 1;
    }
    return 0;
}

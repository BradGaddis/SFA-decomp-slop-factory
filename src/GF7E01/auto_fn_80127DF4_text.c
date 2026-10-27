#include "types.h"

s32 fn_80152860(u32, u32 *, u32 *);

u32 fn_80127DF4(u32 arg0) {
    u32 a;
    u32 b;

    switch (fn_80152860(arg0, &a, &b)) {
    case -3:
        return 1;
    }
    return 0;
}

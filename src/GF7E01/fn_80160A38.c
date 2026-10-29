#include "types.h"

extern void fn_80169184(u32);

u32 fn_80160A38(u32 handle, u32 arg1) {
    if (handle != (u32) -1) {
        return 0;
    }
    fn_80169184(arg1);
    return 1;
}

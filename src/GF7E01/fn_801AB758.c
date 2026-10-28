#include "types.h"

u32 fn_801AB758(u32 arg0, u32 arg1) {
    if (arg0 != 0U) {
        *(u32 *) (arg0 + 0x80) = arg1;
        return arg0;
    }
    return arg0;
}

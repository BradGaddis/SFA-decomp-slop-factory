#include "types.h"

extern u32 fn_8015F430(u32);

s32 fn_8003C8FC(u32 arg0) {
    return (fn_8015F430(arg0) & 0x80) ? -1 : 1;
}

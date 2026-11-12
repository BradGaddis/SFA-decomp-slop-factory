#include "types.h"

void fn_801EB7A8(void* dst, int val, u32 n);

__declspec(section ".init") void* fn_80003458(void* dst, int val, u32 n) {
    fn_801EB7A8(dst, val, n);
    return dst;
}

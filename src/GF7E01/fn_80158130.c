#include "types.h"

void fn_80158130(u16 idx, u32 b, u32 *out) {
    u32 addr = 0xC8000000;
    addr = __rlwimi(addr, idx, 2, 20, 29);
    addr = __rlwimi(addr, b, 12, 10, 19);
    addr = __rlwimi(addr, 1, 22, 8, 9);
    *out = *(u32 *)addr;
}

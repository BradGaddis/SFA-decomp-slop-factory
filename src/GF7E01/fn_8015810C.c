#include "types.h"
void fn_8015810C(u16 a, u32 b, u32 *out) {
    u32 addr;
    addr = 0xC8000000;
    addr = __rlwimi(addr, a, 2, 20, 29);
    addr = __rlwimi(addr, b, 12, 10, 19);
    addr = __rlwimi(addr, 0, 22, 8, 9);
    *out = *(volatile u32 *)addr;
}

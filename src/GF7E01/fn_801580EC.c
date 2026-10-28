#include "types.h"

extern u16* __peReg;

void fn_801580EC(u8 compare_enable, u32 func, u32 update_enable) {
    u32 reg;

    reg = __rlwimi(__rlwimi(__rlwimi(0, compare_enable, 0, 31, 31), func, 1, 28, 30),
                   update_enable, 4, 27, 27);
    *__peReg = reg;
}

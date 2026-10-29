#include "types.h"

void fn_80188D88(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

void fn_80188D50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 sp8) {
    fn_80188D88(a0, a1, a2, a3, a4, a5, a6, a7, ((u8 *) &sp8)[3], 0, 0, 0);
}

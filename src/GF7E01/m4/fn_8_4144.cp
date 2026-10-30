#include "types.h"

extern "C" s32 fn_8_28EC(s32, s32, s32, u32);

extern "C" u8 fn_8_4144(s32 a, s32 b, s32 c, u32 d) {
    return fn_8_28EC(a, b, c, d != 0);
}

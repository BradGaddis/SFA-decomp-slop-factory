#include "types.h"
extern "C" s32 f(u32 a, u32 b, u32 c, u32 d, f32 x, f32 y) {
    return (s32)(x * 2.0f + y);
}

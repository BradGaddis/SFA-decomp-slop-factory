#include "types.h"

s32 fn_801DF5FC(s32 a, s32 b, s32 c) {
    if (c == 0) {
        return (a ^ b) >= 0 ? (s32)0x7FFFFFFF : (s32)0x80000000;
    }
    return (s32)(((s64)a * b) / c);
}

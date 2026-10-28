#include "types.h"

extern "C" void (*lbl_8021D308[])(void *, s32, s32);

extern "C" void fn_80014E84(void *a, s32 b, s32 c, s32 d) {
    lbl_8021D308[c & 7](a, b, d);
}

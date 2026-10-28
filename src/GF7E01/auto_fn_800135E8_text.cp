#include "types.h"

extern "C" {
__declspec(section ".data") extern u32 lbl_8021D2E8[];

u32 fn_800135E8(u32 a, u32 b, u32 c, u32 d) {
    ((void (*)(u32, u32, u32))lbl_8021D2E8[c & 7])(a, b, d);
    return b;
}
}

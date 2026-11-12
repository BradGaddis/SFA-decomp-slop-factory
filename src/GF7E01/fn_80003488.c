#include "types.h"

__declspec(section ".init") void* fn_80003488(void* dst, const void* src, u32 n) {
    const u8* s = (const u8*)src - 1;
    u8* d = (u8*)dst - 1;
    n++;
    while (--n) {
        *++d = *++s;
    }
    return dst;
}

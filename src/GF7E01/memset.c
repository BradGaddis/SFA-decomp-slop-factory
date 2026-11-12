#include "types.h"

void __fill_mem(void* dst, int val, u32 n);

__declspec(section ".init") void* memset(void* dst, int val, u32 n) {
    __fill_mem(dst, val, n);
    return dst;
}

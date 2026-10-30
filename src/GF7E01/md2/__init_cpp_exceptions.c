#include "types.h"

extern u32 __global_destructor_chain;

void __destroy_global_chain(void) {
    u32 *p;

    while ((p = (u32 *)__global_destructor_chain) != 0) {
        __global_destructor_chain = p[0];
        ((void (*)(u32, s32))p[1])(p[2], -1);
    }
}

__declspec(section ".dtors") void (*__destroy_global_chain_reference)(void) =
    __destroy_global_chain;

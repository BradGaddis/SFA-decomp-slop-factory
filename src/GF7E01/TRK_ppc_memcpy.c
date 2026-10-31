#include "types.h"

asm void TRK_ppc_memcpy(register u8 *dst, register u8 *src, register u32 len,
                     register u32 msr_on, register u32 msr_off) {
    nofralloc
    mfmsr r8
    li r10, 0
loop:
    cmpw r10, len
    beq done
    mtmsr msr_off
    sync
    lbzx r9, r10, src
    mtmsr msr_on
    sync
    stbx r9, r10, dst
    addi r10, r10, 1
    b loop
done:
    mtmsr r8
    sync
    blr
}

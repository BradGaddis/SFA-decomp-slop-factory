#include "types.h"

asm void fn_801BCD74(void) {
    nofralloc
    addi r4, r4, 0x4
    li r5, 0x6
    L_801BCD7C:
    lwz r7, 0x0(r4)
    lwz r6, 0x4(r4)
    addi r4, r4, 0x8
    clrlwi. r0, r7, 27
    bne L_801BCE44
    li r0, 0x2
    mtctr r0
    L_801BCD98:
    dcbz r0, r7
    psq_l f0, 0x0(r3), 0, 3
    psq_l f1, 0x4(r3), 0, 3
    psq_l f2, 0x8(r3), 0, 3
    psq_l f3, 0xc(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x10(r3), 0, 3
    psq_l f1, 0x14(r3), 0, 3
    psq_l f2, 0x18(r3), 0, 3
    psq_l f3, 0x1c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x20(r3), 0, 3
    psq_l f1, 0x24(r3), 0, 3
    psq_l f2, 0x28(r3), 0, 3
    psq_l f3, 0x2c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x30(r3), 0, 3
    psq_l f1, 0x34(r3), 0, 3
    psq_l f2, 0x38(r3), 0, 3
    psq_l f3, 0x3c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    addi r3, r3, 0x40
    bdnz L_801BCD98
    b L_801BCEE4
    L_801BCE44:
    li r0, 0x2
    mtctr r0
    L_801BCE4C:
    psq_l f0, 0x0(r3), 0, 3
    psq_l f1, 0x4(r3), 0, 3
    psq_l f2, 0x8(r3), 0, 3
    psq_l f3, 0xc(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x10(r3), 0, 3
    psq_l f1, 0x14(r3), 0, 3
    psq_l f2, 0x18(r3), 0, 3
    psq_l f3, 0x1c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x20(r3), 0, 3
    psq_l f1, 0x24(r3), 0, 3
    psq_l f2, 0x28(r3), 0, 3
    psq_l f3, 0x2c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x30(r3), 0, 3
    psq_l f1, 0x34(r3), 0, 3
    psq_l f2, 0x38(r3), 0, 3
    psq_l f3, 0x3c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    addi r3, r3, 0x40
    bdnz L_801BCE4C
    L_801BCEE4:
    subic. r5, r5, 0x1
    bgt L_801BCD7C
    blr
}

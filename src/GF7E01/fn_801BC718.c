#include "types.h"

asm void fn_801BC718(void) {
    nofralloc
    lwz r6, 0x4(r3)
    addi r7, r4, 0x4
    lwz r3, 0x8(r3)
    li r9, 0x0
    L_801BC728:
    cmpwi r5, 0x0
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    addi r7, r7, 0x8
    blt L_801BC834
    clrlwi. r0, r4, 27
    addi r6, r6, 0x80
    srwi r0, r8, 3
    bne L_801BC7D0
    dcbz r0, r4
    slwi r0, r0, 3
    lfd f8, 0x0(r3)
    add r8, r4, r0
    lfd f9, 0x8(r3)
    lfd f10, 0x10(r3)
    lfd f11, 0x18(r3)
    stfd f8, 0x0(r4)
    dcbz r0, r8
    stfd f9, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f10, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f11, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    lfd f9, 0x28(r3)
    lfd f10, 0x30(r3)
    lfd f11, 0x38(r3)
    lfd f8, 0x20(r3)
    stfd f8, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f9, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f10, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f11, 0x0(r8)
    b L_801BC82C
    L_801BC7D0:
    lfd f8, 0x0(r3)
    slwi r0, r0, 3
    lfd f9, 0x8(r3)
    add r8, r4, r0
    lfd f10, 0x10(r3)
    lfd f11, 0x18(r3)
    stfd f8, 0x0(r4)
    stfd f9, 0x0(r8)
    add r8, r8, r0
    stfd f10, 0x0(r8)
    add r8, r8, r0
    stfd f11, 0x0(r8)
    add r8, r8, r0
    lfd f9, 0x28(r3)
    lfd f10, 0x30(r3)
    lfd f11, 0x38(r3)
    lfd f8, 0x20(r3)
    stfd f8, 0x0(r8)
    add r8, r8, r0
    stfd f9, 0x0(r8)
    add r8, r8, r0
    stfd f10, 0x0(r8)
    stfdx f11, r8, r0
    L_801BC82C:
    addi r3, r3, 0x40
    b L_801BC980
    L_801BC834:
    clrlwi. r0, r4, 27
    bne L_801BC8E4
    li r0, 0x4
    mtctr r0
    L_801BC844:
    dcbz r0, r4
    psq_l f0, 0x0(r6), 0, 3
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x4(r6), 0, 3
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x8(r6), 0, 3
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0xc(r6), 0, 3
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    dcbz r0, r4
    psq_l f0, 0x10(r6), 0, 3
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0x14(r6), 0, 3
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0x18(r6), 0, 3
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0x1c(r6), 0, 3
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    addi r3, r3, 0x10
    addi r6, r6, 0x20
    bdnz L_801BC844
    b L_801BC980
    L_801BC8E4:
    li r0, 0x4
    mtctr r0
    L_801BC8EC:
    psq_l f0, 0x0(r6), 0, 3
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x4(r6), 0, 3
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x8(r6), 0, 3
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0xc(r6), 0, 3
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    psq_l f0, 0x10(r6), 0, 3
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0x14(r6), 0, 3
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0x18(r6), 0, 3
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0x1c(r6), 0, 3
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    addi r3, r3, 0x10
    addi r6, r6, 0x20
    bdnz L_801BC8EC
    L_801BC980:
    addi r9, r9, 0x1
    slwi r5, r5, 1
    cmpwi r9, 0x6
    blt L_801BC728
    blr
}

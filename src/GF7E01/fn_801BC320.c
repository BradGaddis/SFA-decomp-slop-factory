#include "types.h"

extern u8 lbl_8021A2F8;

/* Transcription of the retail listing: one asm block per .fn, verbatim.
   mwcc inline asm cannot spell @sda21, so an SDA load is written
   sym@l(r0), which assembles to the identical word and relocation.
   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */

asm void fn_801BC320(void) {
    nofralloc
    lis r6, lbl_8021A2F8@ha
    lwz r8, 0x4(r3)
    addi r6, r6, lbl_8021A2F8@l
    lwz r7, 0x8(r3)
    psq_l f8, 0x0(r6), 1, 0
    addi r9, r4, 0x4
    lwz r3, 0xc(r3)
    li r10, 0x0
    ps_merge11 f8, f8, f8
    _L801BC344:
    cmpwi r5, 0x0
    lwz r4, 0x0(r9)
    lwz r6, 0x4(r9)
    addi r9, r9, 0x8
    blt _L801BC4F0
    clrlwi. r0, r4, 27
    bne _L801BC42C
    li r0, 0x4
    mtctr r0
    addi r8, r8, 0x80
    _L801BC36C:
    dcbz r0, r4
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    dcbz r0, r4
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    bdnz _L801BC36C
    b _L801BC704
    _L801BC42C:
    li r0, 0x4
    mtctr r0
    addi r8, r8, 0x80
    _L801BC438:
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    bdnz _L801BC438
    b _L801BC704
    _L801BC4F0:
    clrlwi. r0, r4, 27
    bne _L801BC604
    li r0, 0x4
    mtctr r0
    _L801BC500:
    dcbz r0, r4
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x0(r8), 0, 5
    psq_l f5, 0x4(r8), 0, 5
    psq_l f6, 0x8(r8), 0, 5
    psq_l f7, 0xc(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    dcbz r0, r4
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x10(r8), 0, 5
    psq_l f5, 0x14(r8), 0, 5
    psq_l f6, 0x18(r8), 0, 5
    psq_l f7, 0x1c(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    addi r8, r8, 0x20
    bdnz _L801BC500
    b _L801BC704
    _L801BC604:
    li r0, 0x4
    mtctr r0
    _L801BC60C:
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x0(r8), 0, 5
    psq_l f5, 0x4(r8), 0, 5
    psq_l f6, 0x8(r8), 0, 5
    psq_l f7, 0xc(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x10(r8), 0, 5
    psq_l f5, 0x14(r8), 0, 5
    psq_l f6, 0x18(r8), 0, 5
    psq_l f7, 0x1c(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    addi r8, r8, 0x20
    bdnz _L801BC60C
    _L801BC704:
    addi r10, r10, 0x1
    slwi r5, r5, 1
    cmpwi r10, 0x6
    blt _L801BC344
    blr
}

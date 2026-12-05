#include "types.h"


asm void fn_801BD788(void) {
    nofralloc
    stwu r1, -0x50(r1)
    stmw r17, 0x14(r1)
    lwz r6, 0x28(r3)
    lwz r5, 0x24(r3)
    lwz r4, 0x18(r3)
    lwz r0, 0x20(r3)
    dcbt r0, r6
    clrlwi r3, r5, 30
    cmpwi r3, 0x2
    beq L_801BD9E0
    bge L_801BD7C4
    cmpwi r3, 0x0
    beq L_801BD7D0
    bge L_801BD8B4
    b L_801BDC3C
    L_801BD7C4:
    cmpwi r3, 0x4
    bge L_801BDC3C
    b L_801BDB0C
    L_801BD7D0:
    lis r7, 0x101
    lis r3, 0xfeff
    li r8, 0x10
    li r10, 0x0
    addi r7, r7, 0x101
    subi r3, r3, 0x102
    mtctr r8
    L_801BD7EC:
    dcbt r6, r0
    cmpwi r10, 0x7
    lwz r17, 0x0(r5)
    lwz r18, 0x0(r6)
    lwz r11, 0x4(r5)
    xor r9, r17, r18
    lwz r12, 0x4(r6)
    and r19, r9, r3
    lwz r21, 0x8(r5)
    xor r29, r11, r12
    lwz r22, 0x8(r6)
    and r25, r29, r3
    lwz r23, 0xc(r5)
    lwz r24, 0xc(r6)
    xor r8, r21, r22
    and r20, r8, r3
    and r27, r9, r7
    xor r9, r23, r24
    srwi r26, r19, 1
    and r19, r9, r3
    and r28, r17, r18
    add r26, r26, r27
    and r27, r29, r7
    add r26, r28, r26
    srwi r25, r25, 1
    stw r26, 0x0(r4)
    and r26, r11, r12
    add r12, r25, r27
    and r11, r8, r7
    add r12, r26, r12
    srwi r8, r20, 1
    stw r12, 0x4(r4)
    and r12, r21, r22
    add r8, r8, r11
    and r11, r9, r7
    add r9, r12, r8
    srwi r8, r19, 1
    stw r9, 0x40(r4)
    and r9, r23, r24
    add r8, r8, r11
    add r5, r5, r0
    add r8, r9, r8
    add r6, r6, r0
    stw r8, 0x44(r4)
    addi r4, r4, 0x8
    bne L_801BD8A8
    addi r4, r4, 0x40
    L_801BD8A8:
    addi r10, r10, 0x1
    bdnz L_801BD7EC
    b L_801BDC3C
    L_801BD8B4:
    lis r7, 0x101
    lis r3, 0xfeff
    li r8, 0x10
    li r9, 0x0
    addi r7, r7, 0x101
    subi r3, r3, 0x102
    mtctr r8
    subi r5, r5, 0x1
    subi r6, r6, 0x1
    L_801BD8D8:
    dcbt r6, r0
    cmpwi r9, 0x7
    lwz r8, 0x4(r5)
    lwz r30, 0x4(r6)
    lwz r28, 0x8(r5)
    srwi r10, r8, 24
    lwz r17, 0x0(r5)
    srwi r11, r30, 24
    lwz r18, 0x0(r6)
    srwi r12, r28, 24
    lwz r26, 0x8(r6)
    rlwimi r10, r17, 8, 0, 23
    rlwimi r11, r18, 8, 0, 23
    lwz r24, 0xc(r5)
    lbz r22, 0x10(r5)
    xor r31, r10, r11
    lwz r23, 0xc(r6)
    srwi r29, r26, 24
    lbz r21, 0x10(r6)
    rlwimi r29, r30, 8, 0, 23
    rlwimi r12, r8, 8, 0, 23
    and r19, r31, r3
    srwi r27, r24, 24
    srwi r25, r23, 24
    rlwimi r27, r28, 8, 0, 23
    xor r18, r12, r29
    rlwimi r25, r26, 8, 0, 23
    and r31, r31, r7
    srwi r28, r19, 1
    and r30, r10, r11
    and r20, r18, r3
    xor r8, r27, r25
    add r11, r28, r31
    and r26, r18, r7
    srwi r10, r20, 1
    and r19, r8, r3
    add r11, r30, r11
    rlwimi r22, r24, 8, 0, 23
    rlwimi r21, r23, 8, 0, 23
    stw r11, 0x0(r4)
    and r11, r12, r29
    add r10, r10, r26
    add r11, r11, r10
    xor r18, r22, r21
    and r12, r8, r7
    srwi r10, r19, 1
    and r8, r18, r3
    stw r11, 0x4(r4)
    and r11, r27, r25
    add r10, r10, r12
    add r10, r11, r10
    srwi r8, r8, 1
    and r11, r18, r7
    stw r10, 0x40(r4)
    and r10, r22, r21
    add r5, r5, r0
    add r8, r8, r11
    add r6, r6, r0
    add r8, r10, r8
    stw r8, 0x44(r4)
    addi r4, r4, 0x8
    bne L_801BD9D4
    addi r4, r4, 0x40
    L_801BD9D4:
    addi r9, r9, 0x1
    bdnz L_801BD8D8
    b L_801BDC3C
    L_801BD9E0:
    lis r7, 0x101
    lis r3, 0xfeff
    li r8, 0x10
    li r9, 0x0
    addi r7, r7, 0x101
    subi r3, r3, 0x102
    mtctr r8
    subi r5, r5, 0x2
    subi r6, r6, 0x2
    L_801BDA04:
    dcbt r6, r0
    cmpwi r9, 0x7
    lwz r31, 0x4(r5)
    lwz r30, 0x4(r6)
    lwz r28, 0x8(r5)
    srwi r10, r31, 16
    lwz r8, 0x0(r5)
    srwi r11, r30, 16
    lwz r17, 0x0(r6)
    srwi r12, r28, 16
    lwz r26, 0x8(r6)
    rlwimi r10, r8, 16, 0, 15
    rlwimi r11, r17, 16, 0, 15
    lwz r24, 0xc(r5)
    lhz r22, 0x10(r5)
    xor r18, r10, r11
    lwz r23, 0xc(r6)
    srwi r29, r26, 16
    lhz r21, 0x10(r6)
    rlwimi r12, r31, 16, 0, 15
    rlwimi r29, r30, 16, 0, 15
    srwi r27, r24, 16
    xor r17, r12, r29
    srwi r25, r23, 16
    rlwimi r25, r26, 16, 0, 15
    rlwimi r27, r28, 16, 0, 15
    and r19, r18, r3
    and r31, r18, r7
    srwi r28, r19, 1
    and r30, r10, r11
    and r20, r17, r3
    xor r8, r27, r25
    add r11, r28, r31
    and r26, r17, r7
    srwi r10, r20, 1
    and r19, r8, r3
    add r11, r30, r11
    rlwimi r22, r24, 16, 0, 15
    rlwimi r21, r23, 16, 0, 15
    stw r11, 0x0(r4)
    and r11, r12, r29
    add r10, r10, r26
    add r11, r11, r10
    xor r17, r22, r21
    and r12, r8, r7
    srwi r10, r19, 1
    and r8, r17, r3
    stw r11, 0x4(r4)
    and r11, r27, r25
    add r10, r10, r12
    add r10, r11, r10
    srwi r8, r8, 1
    and r11, r17, r7
    stw r10, 0x40(r4)
    and r10, r22, r21
    add r5, r5, r0
    add r8, r8, r11
    add r6, r6, r0
    add r8, r10, r8
    stw r8, 0x44(r4)
    addi r4, r4, 0x8
    bne L_801BDB00
    addi r4, r4, 0x40
    L_801BDB00:
    addi r9, r9, 0x1
    bdnz L_801BDA04
    b L_801BDC3C
    L_801BDB0C:
    lis r7, 0x101
    lis r3, 0xfeff
    li r8, 0x10
    li r9, 0x0
    addi r7, r7, 0x101
    subi r3, r3, 0x102
    mtctr r8
    subi r5, r5, 0x3
    subi r6, r6, 0x3
    L_801BDB30:
    dcbt r6, r0
    cmpwi r9, 0x7
    lwz r31, 0x4(r5)
    lwz r29, 0x4(r6)
    lwz r27, 0x8(r5)
    srwi r10, r31, 8
    lwz r8, 0x0(r5)
    srwi r11, r29, 8
    lwz r17, 0x0(r6)
    srwi r12, r27, 8
    lwz r25, 0x8(r6)
    rlwimi r10, r8, 24, 0, 7
    rlwimi r11, r17, 24, 0, 7
    lwz r23, 0xc(r6)
    lwz r19, 0x10(r6)
    srwi r30, r25, 8
    lwz r18, 0x10(r5)
    srwi r26, r23, 8
    lwz r24, 0xc(r5)
    srwi r21, r19, 8
    xor r17, r10, r11
    rlwimi r26, r25, 24, 0, 7
    srwi r22, r18, 8
    srwi r28, r24, 8
    rlwimi r28, r27, 24, 0, 7
    rlwimi r12, r31, 24, 0, 7
    rlwimi r30, r29, 24, 0, 7
    and r25, r17, r3
    xor r18, r12, r30
    and r19, r17, r7
    srwi r31, r25, 1
    and r20, r10, r11
    and r27, r18, r3
    xor r8, r28, r26
    add r11, r31, r19
    and r29, r18, r7
    srwi r10, r27, 1
    and r25, r8, r3
    add r11, r20, r11
    rlwimi r22, r24, 24, 0, 7
    rlwimi r21, r23, 24, 0, 7
    stw r11, 0x0(r4)
    and r11, r12, r30
    add r10, r10, r29
    add r11, r11, r10
    xor r17, r22, r21
    and r12, r8, r7
    srwi r10, r25, 1
    and r8, r17, r3
    stw r11, 0x4(r4)
    and r11, r28, r26
    add r10, r10, r12
    add r10, r11, r10
    srwi r8, r8, 1
    and r11, r17, r7
    stw r10, 0x40(r4)
    and r10, r22, r21
    add r5, r5, r0
    add r8, r8, r11
    add r6, r6, r0
    add r8, r10, r8
    stw r8, 0x44(r4)
    addi r4, r4, 0x8
    bne L_801BDC34
    addi r4, r4, 0x40
    L_801BDC34:
    addi r9, r9, 0x1
    bdnz L_801BDB30
    L_801BDC3C:
    lmw r17, 0x14(r1)
    addi r1, r1, 0x50
    blr
}

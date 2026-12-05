#include "types.h"


asm void fn_801B7F60(void) {
    nofralloc
    lwz r7, 0x24(r3)
    lis r5, 0xfeff
    lis r4, 0x101
    lwz r6, 0x18(r3)
    clrlwi r0, r7, 30
    lwz r3, 0x20(r3)
    cmpwi r0, 0x2
    subi r11, r5, 0x102
    addi r12, r4, 0x101
    beq L_801B8174
    bge L_801B7F9C
    cmpwi r0, 0x0
    beq L_801B7FA8
    bge L_801B807C
    blr
    L_801B7F9C:
    cmpwi r0, 0x4
    bgelr
    b L_801B8274
    L_801B7FA8:
    li r0, 0x4
    mtctr r0
    L_801B7FB0:
    dcbt r7, r3
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    lbz r9, 0x8(r7)
    slwi r5, r4, 8
    rlwimi r5, r8, 8, 24, 31
    rlwimi r9, r8, 8, 0, 23
    xor r10, r4, r5
    add r7, r7, r3
    and r4, r4, r5
    xor r0, r8, r9
    and r5, r10, r11
    and r10, r10, r12
    and r8, r8, r9
    and r9, r0, r11
    and r0, r0, r12
    srwi r5, r5, 1
    add r4, r4, r10
    srwi r9, r9, 1
    add r4, r4, r5
    add r8, r8, r0
    stw r4, 0x0(r6)
    add r8, r8, r9
    stw r8, 0x4(r6)
    dcbt r7, r3
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    lbz r9, 0x8(r7)
    slwi r5, r4, 8
    rlwimi r5, r8, 8, 24, 31
    rlwimi r9, r8, 8, 0, 23
    xor r10, r4, r5
    add r7, r7, r3
    and r4, r4, r5
    xor r0, r8, r9
    and r5, r10, r11
    and r10, r10, r12
    and r8, r8, r9
    and r9, r0, r11
    and r0, r0, r12
    srwi r5, r5, 1
    add r4, r4, r10
    srwi r9, r9, 1
    add r4, r4, r5
    add r8, r8, r0
    stw r4, 0x8(r6)
    add r8, r8, r9
    stw r8, 0xc(r6)
    addi r6, r6, 0x10
    bdnz L_801B7FB0
    blr
    L_801B807C:
    li r0, 0x4
    mtctr r0
    subi r7, r7, 0x1
    L_801B8088:
    dcbt r7, r3
    lwz r8, 0x4(r7)
    lwz r5, 0x0(r7)
    lhz r9, 0x8(r7)
    srwi r4, r8, 24
    rlwimi r4, r5, 8, 0, 23
    rlwimi r5, r8, 0, 0, 15
    rotlwi r5, r5, 16
    rlwimi r9, r8, 16, 0, 15
    xor r10, r4, r5
    slwi r8, r8, 8
    rlwimi r8, r9, 24, 24, 31
    and r4, r4, r5
    and r5, r10, r11
    and r10, r10, r12
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x0(r6)
    add r8, r8, r9
    add r7, r7, r3
    stw r8, 0x4(r6)
    dcbt r7, r3
    lwz r8, 0x4(r7)
    lhz r9, 0x8(r7)
    lwz r5, 0x0(r7)
    srwi r4, r8, 24
    rlwimi r9, r8, 16, 0, 15
    add r7, r7, r3
    rlwimi r4, r5, 8, 0, 23
    rlwimi r5, r8, 0, 0, 15
    rotlwi r5, r5, 16
    slwi r8, r8, 8
    xor r10, r4, r5
    rlwimi r8, r9, 24, 24, 31
    and r4, r4, r5
    and r5, r10, r11
    and r10, r10, r12
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x8(r6)
    add r8, r8, r9
    stw r8, 0xc(r6)
    addi r6, r6, 0x10
    bdnz L_801B8088
    blr
    L_801B8174:
    li r0, 0x4
    mtctr r0
    subi r7, r7, 0x2
    L_801B8180:
    dcbt r7, r3
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    slwi r5, r4, 24
    slwi r4, r4, 16
    lwz r0, 0x8(r7)
    slwi r9, r8, 24
    rlwimi r5, r8, 24, 8, 31
    rlwimi r4, r8, 16, 16, 31
    xor r10, r4, r5
    slwi r8, r8, 16
    and r4, r4, r5
    rlwimi r9, r0, 24, 8, 31
    and r5, r10, r11
    rlwimi r8, r0, 16, 16, 31
    and r10, r10, r12
    add r7, r7, r3
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x0(r6)
    add r8, r8, r9
    stw r8, 0x4(r6)
    dcbt r7, r3
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    slwi r5, r4, 24
    slwi r4, r4, 16
    lwz r0, 0x8(r7)
    slwi r9, r8, 24
    rlwimi r5, r8, 24, 8, 31
    rlwimi r4, r8, 16, 16, 31
    xor r10, r4, r5
    slwi r8, r8, 16
    and r4, r4, r5
    rlwimi r9, r0, 24, 8, 31
    and r5, r10, r11
    rlwimi r8, r0, 16, 16, 31
    and r10, r10, r12
    add r7, r7, r3
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x8(r6)
    add r8, r8, r9
    stw r8, 0xc(r6)
    addi r6, r6, 0x10
    bdnz L_801B8180
    blr
    L_801B8274:
    li r0, 0x4
    mtctr r0
    subi r7, r7, 0x3
    L_801B8280:
    dcbt r7, r3
    lwz r5, 0x4(r7)
    lwbrx r4, r0, r7
    rlwimi r4, r5, 24, 8, 31
    lwz r9, 0x8(r7)
    xor r10, r4, r5
    slwi r8, r5, 24
    rlwimi r8, r9, 24, 8, 31
    and r4, r4, r5
    and r5, r10, r11
    and r10, r10, r12
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x0(r6)
    add r8, r8, r9
    add r7, r7, r3
    stw r8, 0x4(r6)
    dcbt r7, r3
    lwz r5, 0x4(r7)
    lwbrx r4, r0, r7
    rlwimi r4, r5, 24, 8, 31
    lwz r9, 0x8(r7)
    xor r10, r4, r5
    slwi r8, r5, 24
    rlwimi r8, r9, 24, 8, 31
    and r4, r4, r5
    and r5, r10, r11
    and r10, r10, r12
    xor r0, r8, r9
    and r8, r8, r9
    and r9, r0, r11
    srwi r5, r5, 1
    add r4, r4, r10
    and r0, r0, r12
    add r4, r4, r5
    srwi r9, r9, 1
    add r8, r8, r0
    stw r4, 0x8(r6)
    add r8, r8, r9
    add r7, r7, r3
    stw r8, 0xc(r6)
    addi r6, r6, 0x10
    bdnz L_801B8280
    blr
}

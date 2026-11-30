#include "types.h"

extern M2C_UNK lbl_80213C10;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_802D27E0;
extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386170;
extern M2C_UNK lbl_80386174;
extern M2C_UNK lbl_80386178;
extern M2C_UNK lbl_8038617C;
extern M2C_UNK lbl_80386180;
extern M2C_UNK lbl_80386195;
extern M2C_UNK lbl_803862B4;
extern M2C_UNK lbl_8038938C;
extern M2C_UNK lbl_80389390;
extern M2C_UNK lbl_80389394;
extern M2C_UNK lbl_80389398;
extern void fn_8003D1D4(void);
extern void fn_800CA318(void);
extern void fn_800D3944(void);
extern void fn_800D3B44(void);
extern void fn_800D56C4(void);
extern void fn_800D5908(void);
extern void fn_800D59A0(void);
extern void fn_800D5B34(void);
extern void fn_800D624C(void);
extern void fn_800D631C(void);
extern void fn_800D637C(void);
extern void fn_800D6560(void);
extern void fn_800D65BC(void);
extern void fn_800D664C(void);
extern void fn_801EF254(void);

asm void fn_800C9BF0(void) {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    stfd f29, 0xe0(r1)
    psq_st f29, 0xe8(r1), 0, 0
    stfd f28, 0xd0(r1)
    psq_st f28, 0xd8(r1), 0, 0
    stmw r21, 0xa4(r1)
    lbz r0, lbl_80386195
    fmr f28, f1
    mr r31, r3
    mr r22, r4
    extsb. r0, r0
    mr r30, r5
    mr r28, r6
    mr r27, r7
    mr r26, r8
    bne L_800C9C70
    lis r3, lbl_802D27E0@ha
    lis r4, fn_800CA318@ha
    addi r3, r3, lbl_802D27E0@l
    li r5, 0x0
    addi r4, r4, fn_800CA318@l
    li r6, 0x8
    li r7, 0x3
    bl fn_801EF254
    li r0, 0x1
    stb r0, lbl_80386195
    L_800C9C70:
    lis r3, lbl_80213C10@ha
    li r0, 0xa
    addi r3, r3, lbl_80213C10@l
    addi r5, r1, 0x34
    subi r4, r3, 0x4
    mtctr r0
    L_800C9C88:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_800C9C88
    lwz r0, 0x4(r4)
    addi r3, r1, 0x38
    li r29, 0x0
    li r4, 0x0
    stw r0, 0x4(r5)
    b L_800C9CCC
    L_800C9CB4:
    lhz r0, 0x4(r3)
    cmpw r22, r0
    bne L_800C9CC4
    mr r29, r3
    L_800C9CC4:
    addi r3, r3, 0xc
    addi r4, r4, 0x1
    L_800C9CCC:
    cmplwi r4, 0x7
    bge L_800C9CDC
    cmplwi r29, 0x0
    beq L_800C9CB4
    L_800C9CDC:
    cmplwi r29, 0x0
    beq L_800CA2E4
    lfd f30, lbl_80389398
    li r22, 0x1
    lfs f31, lbl_80389394
    lis r25, 0x4330
    b L_800C9F88
    L_800C9CF8:
    lbz r0, 0xa(r29)
    lwz r24, 0x0(r29)
    stw r0, 0x94(r1)
    cmplwi r24, 0x0
    lhz r4, 0x6(r29)
    stw r25, 0x90(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f30
    fdivs f29, f0, f31
    beq L_800C9D44
    li r0, 0x0
    stw r0, 0x0(r24)
    lwz r3, 0x0(r24)
    cmplwi r3, 0x0
    beq L_800C9D3C
    lwz r0, 0x0(r3)
    b L_800C9D40
    L_800C9D3C:
    li r0, -0x1
    L_800C9D40:
    stw r0, 0x4(r24)
    L_800C9D44:
    lwz r22, lbl_80386178
    cmplwi r22, 0x0
    beq L_800C9E98
    lis r5, lbl_802D3FE0@ha
    slwi r0, r4, 1
    addi r5, r5, lbl_802D3FE0@l
    lis r3, lbl_802B2900@ha
    lhzx r21, r5, r0
    mr r4, r22
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r23, r3
    bne L_800C9D88
    li r23, 0x0
    b L_800C9DC4
    L_800C9D88:
    lwz r4, lbl_803862B4
    slwi r0, r21, 2
    addi r5, r22, 0x58
    addi r6, r22, 0x38
    add r4, r4, r0
    li r7, 0x1
    bl fn_800D664C
    lbz r0, 0x1d6(r23)
    cmplwi r0, 0x0
    bne L_800C9DC4
    cmplwi r23, 0x0
    beq L_800C9DC0
    mr r3, r23
    bl fn_800D65BC
    L_800C9DC0:
    li r23, 0x0
    L_800C9DC4:
    cmplwi r23, 0x0
    beq L_800C9E98
    cmplwi r24, 0x0
    beq L_800C9DF4
    stw r23, 0x0(r24)
    lwz r3, 0x0(r24)
    cmplwi r3, 0x0
    beq L_800C9DEC
    lwz r0, 0x0(r3)
    b L_800C9DF0
    L_800C9DEC:
    li r0, -0x1
    L_800C9DF0:
    stw r0, 0x4(r24)
    L_800C9DF4:
    mr r3, r23
    bl fn_800D56C4
    lwz r0, lbl_80386178
    stw r0, 0x1ac(r23)
    lwz r3, 0x1ac(r23)
    cmplwi r3, 0x0
    beq L_800C9E18
    lwz r0, 0x0(r3)
    b L_800C9E1C
    L_800C9E18:
    li r0, -0x1
    L_800C9E1C:
    stw r0, 0x1b0(r23)
    mr r3, r23
    li r4, 0x0
    bl fn_800D637C
    mr r3, r23
    li r4, 0x0
    li r5, 0x0
    bl fn_800D631C
    fmr f1, f29
    mr r3, r23
    bl fn_800D624C
    lwz r0, lbl_8038617C
    cmplwi r0, 0x0
    beq L_800C9E60
    lbz r0, 0x46(r23)
    ori r0, r0, 0x1
    stb r0, 0x46(r23)
    L_800C9E60:
    lwz r0, lbl_80386180
    cmplwi r0, 0x0
    beq L_800C9E78
    mr r3, r23
    li r4, 0x0
    bl fn_800D5B34
    L_800C9E78:
    lfs f1, lbl_8038938C
    mr r3, r23
    lfs f2, lbl_80389390
    li r4, 0x1
    bl fn_800D59A0
    lhz r0, 0x44(r23)
    ori r0, r0, 0x100
    sth r0, 0x44(r23)
    L_800C9E98:
    lwz r5, 0x0(r29)
    li r4, 0x0
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r5)
    cmplwi r3, 0x0
    stw r3, 0x30(r1)
    stw r5, 0x34(r1)
    beq L_800C9EC8
    lwz r0, 0x0(r3)
    cmplw r0, r5
    bne L_800C9EC8
    li r4, 0x1
    L_800C9EC8:
    clrlwi. r0, r4, 24
    beq L_800C9F0C
    cmplwi r3, 0x0
    li r5, 0x0
    beq L_800C9EF0
    lwz r4, 0x0(r3)
    lwz r0, 0x34(r1)
    cmplw r4, r0
    bne L_800C9EF0
    li r5, 0x1
    L_800C9EF0:
    clrlwi. r0, r5, 24
    beq L_800C9EFC
    b L_800C9F00
    L_800C9EFC:
    li r3, 0x0
    L_800C9F00:
    li r4, 0x3f00
    bl fn_800D3B44
    b L_800C9F10
    L_800C9F0C:
    li r3, 0x0
    L_800C9F10:
    cmpwi r3, 0x0
    bne L_800C9F84
    lwz r24, 0x0(r29)
    li r5, 0x0
    lwz r3, 0x0(r24)
    cmplwi r3, 0x0
    beq L_800C9F40
    lwz r4, 0x0(r3)
    lwz r0, 0x4(r24)
    cmplw r4, r0
    bne L_800C9F40
    li r5, 0x1
    L_800C9F40:
    clrlwi. r0, r5, 24
    beq L_800C9F7C
    cmplwi r3, 0x0
    li r5, 0x0
    beq L_800C9F68
    lwz r4, 0x0(r3)
    lwz r0, 0x4(r24)
    cmplw r4, r0
    bne L_800C9F68
    li r5, 0x1
    L_800C9F68:
    clrlwi. r0, r5, 24
    beq L_800C9F74
    b L_800C9F78
    L_800C9F74:
    li r3, 0x0
    L_800C9F78:
    bl fn_800D65BC
    L_800C9F7C:
    li r0, 0x0
    stw r0, 0x0(r24)
    L_800C9F84:
    li r22, 0x0
    L_800C9F88:
    lwz r5, 0x0(r29)
    li r4, 0x0
    lwz r0, 0x0(r26)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r5)
    cmplwi r3, 0x0
    stw r3, 0x28(r1)
    stw r5, 0x2c(r1)
    stw r0, 0x14(r1)
    beq L_800C9FC0
    lwz r0, 0x0(r3)
    cmplw r0, r5
    bne L_800C9FC0
    li r4, 0x1
    L_800C9FC0:
    clrlwi. r0, r4, 24
    bne L_800C9FD0
    li r3, -0x1
    b L_800CA024
    L_800C9FD0:
    lwz r0, 0x14(r1)
    cmplwi r3, 0x0
    addi r7, r1, 0xc
    li r5, 0x0
    stw r0, 0xc(r1)
    beq L_800C9FFC
    lwz r4, 0x0(r3)
    lwz r0, 0x2c(r1)
    cmplw r4, r0
    bne L_800C9FFC
    li r5, 0x1
    L_800C9FFC:
    clrlwi. r0, r5, 24
    beq L_800CA008
    b L_800CA00C
    L_800CA008:
    li r3, 0x0
    L_800CA00C:
    fmr f1, f28
    mr r4, r30
    mr r5, r28
    mr r6, r27
    mr r8, r31
    bl fn_800D3944
    L_800CA024:
    subfic r0, r3, -0x1
    cntlzw r3, r0
    extrwi. r0, r3, 8, 19
    srwi r0, r3, 5
    beq L_800CA044
    neg r0, r22
    or r0, r0, r22
    srwi r0, r0, 31
    L_800CA044:
    clrlwi. r0, r0, 24
    bne L_800C9CF8
    lhz r4, 0x8(r29)
    cmplwi r4, 0x0
    beq L_800CA2E4
    li r0, lbl_80386170@l
    cmplwi r0, 0x0
    beq L_800CA080
    li r3, 0x0
    stw r3, lbl_80386170
    b L_800CA074
    b L_800CA078
    L_800CA074:
    li r0, -0x1
    L_800CA078:
    li r3, lbl_80386170@l
    stw r0, 0x4(r3)
    L_800CA080:
    lwz r22, lbl_80386178
    cmplwi r22, 0x0
    beq L_800CA1E8
    lis r5, lbl_802D3FE0@ha
    slwi r0, r4, 1
    addi r5, r5, lbl_802D3FE0@l
    lis r3, lbl_802B2900@ha
    lhzx r21, r5, r0
    mr r4, r22
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r23, r3
    bne L_800CA0C4
    li r23, 0x0
    b L_800CA100
    L_800CA0C4:
    lwz r4, lbl_803862B4
    slwi r0, r21, 2
    addi r5, r22, 0x58
    addi r6, r22, 0x38
    add r4, r4, r0
    li r7, 0x1
    bl fn_800D664C
    lbz r0, 0x1d6(r23)
    cmplwi r0, 0x0
    bne L_800CA100
    cmplwi r23, 0x0
    beq L_800CA0FC
    mr r3, r23
    bl fn_800D65BC
    L_800CA0FC:
    li r23, 0x0
    L_800CA100:
    cmplwi r23, 0x0
    beq L_800CA1E8
    li r0, lbl_80386170@l
    cmplwi r0, 0x0
    beq L_800CA134
    cmplwi r23, 0x0
    stw r23, lbl_80386170
    beq L_800CA128
    lwz r0, 0x0(r23)
    b L_800CA12C
    L_800CA128:
    li r0, -0x1
    L_800CA12C:
    li r3, lbl_80386170@l
    stw r0, 0x4(r3)
    L_800CA134:
    mr r3, r23
    bl fn_800D56C4
    cmplwi r31, 0x0
    beq L_800CA14C
    mr r0, r31
    b L_800CA150
    L_800CA14C:
    lwz r0, lbl_80386178
    L_800CA150:
    stw r0, 0x1ac(r23)
    lwz r3, 0x1ac(r23)
    cmplwi r3, 0x0
    beq L_800CA168
    lwz r0, 0x0(r3)
    b L_800CA16C
    L_800CA168:
    li r0, -0x1
    L_800CA16C:
    stw r0, 0x1b0(r23)
    mr r3, r23
    mr r4, r30
    bl fn_800D637C
    mr r3, r23
    mr r4, r28
    li r5, 0x0
    bl fn_800D631C
    fmr f1, f28
    mr r3, r23
    bl fn_800D624C
    lwz r0, lbl_8038617C
    cmplwi r0, 0x0
    beq L_800CA1B0
    lbz r0, 0x46(r23)
    ori r0, r0, 0x1
    stb r0, 0x46(r23)
    L_800CA1B0:
    lwz r0, lbl_80386180
    cmplwi r0, 0x0
    beq L_800CA1C8
    mr r3, r23
    li r4, 0x0
    bl fn_800D5B34
    L_800CA1C8:
    lfs f1, lbl_8038938C
    mr r3, r23
    lfs f2, lbl_80389390
    li r4, 0x1
    bl fn_800D59A0
    lhz r0, 0x44(r23)
    ori r0, r0, 0x100
    sth r0, 0x44(r23)
    L_800CA1E8:
    lwz r5, lbl_80386170
    li r3, 0x0
    lwz r4, lbl_80386174
    cmplwi r5, 0x0
    stw r5, 0x20(r1)
    stw r4, 0x24(r1)
    beq L_800CA214
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CA214
    li r3, 0x1
    L_800CA214:
    clrlwi. r0, r3, 24
    beq L_800CA25C
    lwz r3, 0x20(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CA240
    lwz r3, 0x0(r3)
    lwz r0, 0x24(r1)
    cmplw r3, r0
    bne L_800CA240
    li r4, 0x1
    L_800CA240:
    clrlwi. r0, r4, 24
    beq L_800CA250
    lwz r3, 0x20(r1)
    b L_800CA254
    L_800CA250:
    li r3, 0x0
    L_800CA254:
    mr r4, r27
    bl fn_800D6560
    L_800CA25C:
    lwz r5, lbl_80386170
    li r3, 0x0
    lwz r0, 0x0(r26)
    lwz r4, lbl_80386174
    cmplwi r5, 0x0
    stw r0, 0x10(r1)
    stw r5, 0x18(r1)
    stw r4, 0x1c(r1)
    beq L_800CA290
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CA290
    li r3, 0x1
    L_800CA290:
    clrlwi. r0, r3, 24
    beq L_800CA2E4
    lwz r3, 0x18(r1)
    addi r4, r1, 0x8
    lwz r0, 0x10(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x8(r1)
    beq L_800CA2C8
    lwz r3, 0x0(r3)
    lwz r0, 0x1c(r1)
    cmplw r3, r0
    bne L_800CA2C8
    li r5, 0x1
    L_800CA2C8:
    clrlwi. r0, r5, 24
    beq L_800CA2D8
    lwz r3, 0x18(r1)
    b L_800CA2DC
    L_800CA2D8:
    li r3, 0x0
    L_800CA2DC:
    li r5, -0x1
    bl fn_800D5908
    L_800CA2E4:
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    lfd f30, 0xf0(r1)
    psq_l f29, 0xe8(r1), 0, 0
    lfd f29, 0xe0(r1)
    psq_l f28, 0xd8(r1), 0, 0
    lfd f28, 0xd0(r1)
    lmw r21, 0xa4(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}
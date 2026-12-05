#include "types.h"

extern u8 fn_800DC5B8[];
extern u8 fn_800F5410[];
extern u8 lbl_8021573C[];
extern u8 lbl_8025ACE0[];
extern u8 lbl_8025AD24[];
extern u8 lbl_8025B104[];
extern u8 lbl_8025B1A4[];
extern u8 lbl_8025B244[];
extern u8 lbl_8025B3A0[];
extern u8 lbl_8025B3D8[];
extern u8 lbl_8025B464[];
extern u8 lbl_8025B504[];
extern u8 lbl_8025B544[];
extern u8 lbl_802D3FE0[];
extern u8 lbl_802D452C[];
extern void fn_801EF254(void);
extern void memset(void);

asm void fn_800F511C(void) {
    nofralloc
    stwu r1, -0xc40(r1)
    mflr r0
    lis r3, lbl_8021573C@ha
    stw r0, 0xc44(r1)
    addi r3, r3, lbl_8021573C@l
    li r0, 0xd
    addi r7, r1, 0x188
    stmw r27, 0xc2c(r1)
    subi r4, r3, 0x4
    mtctr r0
    L_800F5144:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r7)
    stwu r0, 0x8(r7)
    bdnz L_800F5144
    lwz r0, 0x4(r4)
    lis r3, lbl_8025ACE0@ha
    addi r6, r3, lbl_8025ACE0@l
    lis r5, lbl_8025B104@ha
    stw r0, 0x4(r7)
    addi r9, r5, lbl_8025B104@l
    lis r3, lbl_8025B1A4@ha
    lis r4, lbl_8025B464@ha
    stw r6, 0xdc(r1)
    addi r8, r3, lbl_8025B1A4@l
    addi r0, r4, lbl_8025B464@l
    lis r3, fn_800F5410@ha
    stw r6, 0x60(r1)
    addi r4, r3, fn_800F5410@l
    addi r3, r1, 0xa5c
    li r5, 0x0
    stw r6, 0xa28(r1)
    li r6, 0x10
    li r7, 0x1c
    stw r9, 0xdc(r1)
    stw r9, 0x194(r1)
    stw r8, 0x60(r1)
    stw r8, 0x1a0(r1)
    stw r0, 0xa28(r1)
    bl fn_801EF254
    lis r3, lbl_8025ACE0@ha
    lwz r5, 0xa28(r1)
    addi r0, r3, lbl_8025ACE0@l
    lis r4, fn_800DC5B8@ha
    lis r3, lbl_8025B244@ha
    stw r0, 0x844(r1)
    addi r0, r3, lbl_8025B244@l
    addi r4, r4, fn_800DC5B8@l
    stw r5, 0x1ac(r1)
    addi r3, r1, 0x8c8
    li r5, 0x0
    li r6, 0xc
    stw r0, 0x844(r1)
    li r7, 0x14
    bl fn_801EF254
    lis r4, lbl_8025ACE0@ha
    lwz r6, 0x844(r1)
    addi r0, r4, lbl_8025ACE0@l
    li r3, 0x0
    lis r4, lbl_8025B3D8@ha
    stw r0, 0x49c(r1)
    addi r5, r4, lbl_8025B3D8@l
    stw r0, 0x690(r1)
    lis r4, lbl_8025B3A0@ha
    addi r0, r4, lbl_8025B3A0@l
    stw r5, 0x49c(r1)
    stw r6, 0x1b8(r1)
    stw r5, 0x690(r1)
    stw r5, 0x1c4(r1)
    stw r0, 0x49c(r1)
    stw r3, 0x650(r1)
    b L_800F5240
    b L_800F5244
    L_800F5240:
    li r0, -0x1
    L_800F5244:
    li r3, 0x0
    stw r0, 0x654(r1)
    stw r3, 0x658(r1)
    b L_800F5258
    b L_800F525C
    L_800F5258:
    li r6, -0x1
    L_800F525C:
    lis r4, lbl_8025ACE0@ha
    lwz r5, 0x49c(r1)
    addi r0, r4, lbl_8025ACE0@l
    li r3, 0x0
    lis r4, lbl_8025B544@ha
    stw r0, 0x1f8(r1)
    addi r0, r4, lbl_8025B544@l
    stw r6, 0x65c(r1)
    stw r5, 0x1d0(r1)
    stw r0, 0x1f8(r1)
    stw r3, 0x210(r1)
    b L_800F5290
    b L_800F5294
    L_800F5290:
    li r0, -0x1
    L_800F5294:
    li r3, 0x0
    stw r0, 0x214(r1)
    stw r3, 0x21c(r1)
    b L_800F52A8
    b L_800F52AC
    L_800F52A8:
    li r0, -0x1
    L_800F52AC:
    lis r3, fn_800DC5B8@ha
    stw r0, 0x220(r1)
    addi r4, r3, fn_800DC5B8@l
    li r5, 0x0
    addi r3, r1, 0x230
    li r6, 0xc
    li r7, 0x7
    bl fn_801EF254
    lis r3, lbl_8025ACE0@ha
    lwz r5, 0x1f8(r1)
    addi r0, r3, lbl_8025ACE0@l
    lis r4, fn_800DC5B8@ha
    lis r3, lbl_8025B504@ha
    stw r0, 0x2d8(r1)
    addi r0, r3, lbl_8025B504@l
    addi r4, r4, fn_800DC5B8@l
    stw r5, 0x1dc(r1)
    addi r3, r1, 0x398
    li r5, 0x0
    li r6, 0xc
    stw r0, 0x2d8(r1)
    li r7, 0x15
    bl fn_801EF254
    lis r3, lbl_8025ACE0@ha
    lwz r4, 0x2d8(r1)
    addi r0, r3, lbl_8025ACE0@l
    lis r3, lbl_8025AD24@ha
    stw r0, 0x8(r1)
    addi r0, r3, lbl_8025AD24@l
    lis r3, lbl_802D452C@ha
    addi r30, r1, 0x18c
    stw r4, 0x1e8(r1)
    addi r29, r1, 0x144
    addi r31, r3, lbl_802D452C@l
    li r28, 0x0
    stw r0, 0x8(r1)
    stw r0, 0x1f4(r1)
    L_800F5340:
    lha r6, 0x0(r30)
    lha r3, 0x2(r30)
    subi r4, r6, 0x29d
    lwz r0, 0x8(r30)
    mulli r4, r4, 0x54
    cmpwi r6, 0x2a5
    add r27, r31, r4
    stw r3, 0x0(r27)
    stw r0, 0x4(r27)
    beq L_800F53EC
    li r5, 0x0
    li r0, 0x1
    stb r5, 0x142(r1)
    mr r3, r29
    li r4, 0x0
    li r5, 0x48
    sth r6, 0x140(r1)
    stb r0, 0x143(r1)
    bl memset
    lhz r3, 0x140(r1)
    li r0, 0x9
    lbz r6, 0x142(r1)
    addi r5, r27, 0x8
    sth r3, 0x8(r27)
    subi r4, r29, 0x4
    lbz r3, 0x143(r1)
    stb r6, 0xa(r27)
    stb r3, 0xb(r27)
    mtctr r0
    L_800F53B4:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_800F53B4
    lha r0, 0x0(r30)
    lis r3, lbl_802D3FE0@ha
    addi r3, r3, lbl_802D3FE0@l
    lwz r4, 0(r0)
    slwi r0, r0, 1
    addi r5, r27, 0x8
    lhzx r0, r3, r0
    slwi r0, r0, 2
    stwx r5, r4, r0
    L_800F53EC:
    addi r28, r28, 0x1
    addi r30, r30, 0xc
    cmplwi r28, 0x9
    blt L_800F5340
    lmw r27, 0xc2c(r1)
    lwz r0, 0xc44(r1)
    mtlr r0
    addi r1, r1, 0xc40
    blr
}

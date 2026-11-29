#include "types.h"

extern M2C_UNK lbl_802FA0B0;
extern M2C_UNK lbl_802FA1B0;
extern M2C_UNK lbl_802FAA00;
extern M2C_UNK lbl_802FAAE0;
extern M2C_UNK lbl_80386988;
extern M2C_UNK lbl_8038698C;
extern M2C_UNK lbl_803869E0;
extern M2C_UNK lbl_80386AF0;
extern M2C_UNK lbl_8038AD60;
extern M2C_UNK lbl_8038AD64;
extern M2C_UNK lbl_8038AD78;
extern void fn_8016F2BC(void);
extern void fn_8016F308(void);
extern void fn_80171F24(void);
extern void fn_80172EF8(void);
extern void fn_8017528C(void);
extern void fn_80176734(void);
extern void fn_80176834(void);
extern void fn_80176990(void);
extern void fn_80176A14(void);
extern void fn_8017A97C(void);
extern void fn_8017AD2C(void);
extern void fn_8017B5CC(void);
extern void fn_8017B684(void);
extern void fn_8017F550(void);
extern void fn_801818A4(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);

asm void fn_80171B50(void) {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stmw r26, 0x58(r1)
    mr r28, r3
    mr r26, r4
    mr r29, r5
    mr r27, r6
    bl fn_8017528C
    lis r4, lbl_802FA1B0@ha
    stw r3, 0x38(r1)
    addi r3, r4, lbl_802FA1B0@l
    li r4, 0x1
    bl fn_801884DC
    addis r0, r29, 0x1
    cmplwi r0, 0xfff1
    bne L_80171C14
    mr r3, r29
    bl fn_8017A97C
    lwz r6, lbl_803869E0
    lis r7, 0x4330
    lfs f1, lbl_8038AD60
    addi r3, r1, 0x28
    lhz r5, 0x4(r6)
    addi r4, r1, 0x24
    lhz r0, 0x6(r6)
    fmr f2, f1
    stw r5, 0x44(r1)
    addi r5, r1, 0x20
    lfd f4, lbl_8038AD78
    addi r6, r1, 0x1c
    stw r7, 0x40(r1)
    lfd f0, 0x40(r1)
    stw r0, 0x4c(r1)
    fsubs f3, f0, f4
    stw r7, 0x48(r1)
    lfd f0, 0x48(r1)
    fsubs f4, f0, f4
    bl fn_8017AD2C
    li r0, 0x0
    stw r0, 0x14(r1)
    stw r0, 0x18(r1)
    b L_80171C3C
    L_80171C14:
    cmplwi r0, 0xfff0
    bne L_80171C24
    mr r3, r29
    bl fn_8017A97C
    L_80171C24:
    mr r3, r29
    addi r4, r1, 0x20
    addi r5, r1, 0x1c
    addi r6, r1, 0x18
    addi r7, r1, 0x14
    bl fn_8017B5CC
    L_80171C3C:
    lwz r4, 0x20(r1)
    lis r5, 0x4330
    lwz r0, 0x1c(r1)
    mr r3, r27
    stw r4, 0x4c(r1)
    addi r4, r1, 0x18
    lfd f2, lbl_8038AD78
    stw r5, 0x48(r1)
    lfs f3, lbl_8038AD64
    lfd f0, 0x48(r1)
    stw r0, 0x44(r1)
    fsubs f1, f0, f2
    stw r5, 0x40(r1)
    lfd f0, 0x40(r1)
    fdivs f30, f3, f1
    fsubs f0, f0, f2
    fdivs f29, f3, f0
    bl fn_8016F2BC
    lwz r5, 0x18(r1)
    mr r4, r29
    lwz r6, 0x14(r1)
    li r3, 0x0
    bl fn_8017F550
    lfs f31, lbl_8038AD60
    mr r31, r3
    mr r3, r29
    addi r6, r1, 0x10
    li r4, 0x0
    li r5, 0x0
    bl fn_8017B684
    cmpwi r31, 0xd
    beq L_80171CC0
    b L_80171CDC
    L_80171CC0:
    lwz r6, 0x10(r1)
    mr r4, r27
    li r3, 0x2
    li r5, 0x0
    li r7, 0x0
    bl fn_80172EF8
    b L_80171CF4
    L_80171CDC:
    lwz r6, 0x10(r1)
    mr r4, r27
    li r3, 0x0
    li r5, 0x0
    li r7, 0x0
    bl fn_80172EF8
    L_80171CF4:
    lis r3, lbl_802FA0B0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA0B0@l
    bl fn_8018898C
    rlwinm. r0, r27, 0, 16, 16
    li r5, 0x98
    beq L_80171D14
    li r5, 0xa0
    L_80171D14:
    lwz r4, lbl_80386AF0
    mr r29, r28
    rlwinm r30, r27, 0, 29, 29
    li r28, 0x0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x2
    stw r0, 0x8(r4)
    sth r26, 0x0(r3)
    b L_80171E1C
    L_80171D4C:
    mr r3, r29
    bl fn_80171F24
    cmplwi r30, 0x0
    fadds f31, f31, f1
    beq L_80171D6C
    addi r3, r1, 0x2c
    addi r4, r29, 0x10
    bl fn_8016F308
    L_80171D6C:
    lwz r4, lbl_80386AF0
    addi r28, r28, 0x1
    lbz r8, 0x2f(r1)
    lwz r3, 0x8(r4)
    lbz r7, 0x2e(r1)
    lbz r6, 0x2d(r1)
    addi r0, r3, 0x1
    lbz r5, 0x2c(r1)
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lfs f0, 0x20(r29)
    lwz r4, lbl_80386AF0
    fmuls f0, f0, f30
    lfs f1, 0x24(r29)
    lwz r3, 0x8(r4)
    addi r29, r29, 0x30
    fmuls f1, f1, f29
    addi r0, r3, 0x4
    stfs f0, 0xc(r1)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r1)
    stfs f1, 0x8(r1)
    stw r0, 0x0(r3)
    lwz r5, 0x8(r1)
    lwz r4, lbl_80386AF0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    L_80171E1C:
    cmplw r28, r26
    blt L_80171D4C
    bl fn_801818A4
    bl fn_8017528C
    lis r0, 0x4330
    lwz r4, 0x38(r1)
    stw r26, 0x4c(r1)
    cmpwi r31, 0xd
    subf r3, r4, r3
    lfd f1, lbl_8038AD78
    stw r0, 0x48(r1)
    lfd f0, 0x48(r1)
    stw r3, 0x3c(r1)
    fsubs f0, f0, f1
    fdivs f31, f31, f0
    beq L_80171E60
    b L_80171E78
    L_80171E60:
    lwz r0, lbl_80386988
    lis r3, lbl_802FAAE0@ha
    addi r3, r3, lbl_802FAAE0@l
    stw r3, 0x30(r1)
    stw r0, 0x34(r1)
    b L_80171E8C
    L_80171E78:
    lwz r0, lbl_8038698C
    lis r3, lbl_802FAA00@ha
    addi r3, r3, lbl_802FAA00@l
    stw r3, 0x30(r1)
    stw r0, 0x34(r1)
    L_80171E8C:
    rlwinm. r0, r27, 0, 14, 14
    beq L_80171EA8
    addi r3, r1, 0x30
    li r4, 0x2
    li r5, 0x2
    bl fn_80176734
    b L_80171EF8
    L_80171EA8:
    rlwinm. r0, r27, 0, 21, 21
    beq L_80171EC4
    addi r3, r1, 0x30
    li r4, 0x2
    li r5, 0x2
    bl fn_80176990
    b L_80171EF8
    L_80171EC4:
    rlwinm. r0, r27, 0, 4, 7
    beq L_80171EE4
    fmr f1, f31
    addi r3, r1, 0x30
    li r4, 0x2
    li r5, 0x2
    bl fn_80176A14
    b L_80171EF8
    L_80171EE4:
    fmr f1, f31
    addi r3, r1, 0x30
    li r4, 0x2
    li r5, 0x2
    bl fn_80176834
    L_80171EF8:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    lmw r26, 0x58(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}
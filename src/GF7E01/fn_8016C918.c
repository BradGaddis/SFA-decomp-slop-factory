#include "types.h"

extern void DCFlushRange(void);
extern void PSVECSubtract(void);
extern M2C_UNK extsb;
extern void fn_8013B38C(void);
extern void fn_8015CDF8(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015DE64(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8016AE58(void);
extern void fn_8016B1E8(void);
extern void fn_8016B5B0(void);
extern void fn_80189934(void);
extern M2C_UNK ha;
extern M2C_UNK l;
extern M2C_UNK lbl_802FA0B0;
extern M2C_UNK lbl_802FA2B0;
extern M2C_UNK lbl_8038ACDC;
extern M2C_UNK lbl_8038ACE4;
extern M2C_UNK lbl_8038ACE8;

asm void fn_8016C918(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x110
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stmw r25, -0x2c(r12)
    mr r29, r3
    addi r3, r1, 0xa0
    lwz r4, 0x88(r29)
    lwz r31, 0x8c(r29)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r31)
    slwi r0, r0, 3
    add r30, r4, r0
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge L_8016C994
    lfs f0, lbl_8038ACE4
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
    L_8016C994:
    lis r3, lbl_802FA2B0@ha
    addi r3, r3, lbl_802FA2B0@l
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0x60
    bl fn_8015D25C
    addi r3, r1, 0xa0
    bl fn_8015D214
    lwz r3, 0x24(r31)
    addi r27, r1, 0x90
    lwz r26, 0x0(r30)
    cmplwi r3, 0x0
    beq L_8016CA9C
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016CA9C
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r25, 0x60(r31)
    bl fn_8015CDF8
    lfs f31, lbl_8038ACDC
    li r28, 0x0
    b L_8016CA80
    L_8016C9F4:
    psq_l f0, 0x0(r25), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r25), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r25), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r25), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r25), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r25), 1, 5
    addi r3, r1, 0x4c
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x40
    addi r4, r1, 0x10
    bl fn_8015EAE8
    mr r4, r27
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl PSVECSubtract
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x30(r1)
    addi r28, r28, 0x1
    addi r25, r25, 0xc
    fmadds f0, f31, f0, f31
    stfs f0, 0x4(r26)
    lfs f0, 0x28(r1)
    fmadds f0, f31, f0, f31
    stfs f0, 0x0(r26)
    addi r26, r26, 0x8
    L_8016CA80:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt L_8016C9F4
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b L_8016CB18
    L_8016CA9C:
    lwz r25, 0x60(r31)
    lwz r28, 0x68(r31)
    lhz r31, 0x64(r31)
    lfs f31, lbl_8038ACDC
    b L_8016CB10
    L_8016CAB0:
    mr r4, r25
    addi r3, r1, 0x4c
    bl fn_8015EA1C
    mr r4, r28
    addi r3, r1, 0x40
    bl fn_8015EAE8
    mr r4, r27
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl PSVECSubtract
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x30(r1)
    subi r31, r31, 0x1
    addi r25, r25, 0xc
    addi r28, r28, 0xc
    fmadds f0, f31, f0, f31
    stfs f0, 0x4(r26)
    lfs f0, 0x28(r1)
    fmadds f0, f31, f0, f31
    stfs f0, 0x0(r26)
    addi r26, r26, 0x8
    L_8016CB10:
    cmpwi r31, 0x0
    bne L_8016CAB0
    L_8016CB18:
    lhz r0, 0x4(r30)
    lwz r3, 0x0(r30)
    slwi r4, r0, 3
    bl DCFlushRange
    bl fn_80189934
    lwz r0, 0x0(r29)
    lwz r3, 0x80(r29)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016CB48
    b L_8016CB5C
    L_8016CB48:
    lis r4, fn_8016AE58@ha
    mr r3, r29
    addi r4, r4, fn_8016AE58@l
    bl fn_8016B5B0
    b L_8016CB6C
    L_8016CB5C:
    lis r4, fn_8016AE58@ha
    mr r3, r29
    addi r4, r4, fn_8016AE58@l
    bl fn_8016B1E8
    L_8016CB6C:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r25, -0x2c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}

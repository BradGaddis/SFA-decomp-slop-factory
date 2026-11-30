#include "types.h"

extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385B00;
extern M2C_UNK lbl_80387918;
extern M2C_UNK lbl_80387928;
extern M2C_UNK lbl_80387934;
extern M2C_UNK lbl_8038793C;
extern M2C_UNK lbl_80387964;
extern M2C_UNK lbl_80387968;
extern M2C_UNK lbl_8038796C;
extern M2C_UNK lbl_80387990;
extern M2C_UNK lbl_8038799C;
extern M2C_UNK lbl_803879A0;
extern M2C_UNK lbl_803879A4;
extern void fn_80011F78(void);
extern void fn_8001295C(void);
extern void fn_800131C4(void);
extern void fn_80013228(void);
extern void fn_8001D100(void);
extern void fn_8001D1C4(void);
extern void fn_800456D8(void);
extern void fn_800459F0(void);
extern void fn_80046ABC(void);
extern void fn_80047C18(void);
extern void fn_80052F80(void);
extern void fn_80053628(void);
extern void fn_80054264(void);
extern void fn_80054840(void);
extern void fn_80054C98(void);
extern void fn_80091A44(void);

asm void fn_80052A60(void) {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stw r31, 0xac(r1)
    mr r31, r3
    lwz r0, 0x2ac(r3)
    cmpwi r0, 0x0
    bne L_80052AA0
    bl fn_800459F0
    lwz r3, 0x2ac(r31)
    addi r0, r3, 0x1
    stw r0, 0x2ac(r31)
    L_80052AA0:
    lfs f30, 0x134(r31)
    mr r3, r31
    lfs f0, 0x138(r31)
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    bl fn_800456D8
    lfs f2, 0x138(r31)
    fmr f31, f1
    lfs f0, lbl_80387918
    fcmpo cr0, f2, f0
    bge L_80052AD4
    fneg f1, f2
    b L_80052AD8
    L_80052AD4:
    fmr f1, f2
    L_80052AD8:
    lfs f3, 0x8(r1)
    lfs f0, lbl_80387918
    fcmpo cr0, f3, f0
    bge L_80052AEC
    fneg f3, f3
    L_80052AEC:
    fcmpo cr0, f3, f1
    bge L_80052AF8
    stfs f2, 0x8(r1)
    L_80052AF8:
    fmr f1, f30
    lfs f2, 0x8(r1)
    mr r3, r31
    bl fn_80054C98
    lfs f0, lbl_80387964
    lfs f2, lbl_80387990
    fmuls f1, f0, f1
    lfs f0, 0x13c(r31)
    lfs f3, lbl_80385B00
    fmuls f2, f2, f0
    lfs f0, lbl_80387918
    fmuls f4, f1, f3
    fmuls f2, f2, f3
    fcmpo cr0, f4, f0
    bge L_80052B3C
    fneg f1, f4
    b L_80052B40
    L_80052B3C:
    fmr f1, f4
    L_80052B40:
    lfs f0, lbl_80387918
    fcmpo cr0, f2, f0
    bge L_80052B54
    fneg f0, f2
    b L_80052B58
    L_80052B54:
    fmr f0, f2
    L_80052B58:
    fcmpo cr0, f0, f1
    bge L_80052B64
    fmr f2, f4
    L_80052B64:
    fadds f1, f2, f31
    lfs f2, 0x2e0(r31)
    lfs f0, lbl_80387918
    fadds f1, f2, f1
    stfs f1, 0x2e0(r31)
    lfs f1, 0x13c(r31)
    fcmpo cr0, f1, f0
    bge L_80052B88
    fneg f1, f1
    L_80052B88:
    lfs f2, lbl_80387968
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_80052BB0
    lfs f0, lbl_80385B00
    lfs f1, 0x2e0(r31)
    fmuls f0, f0, f1
    fnmsubs f0, f2, f0, f1
    stfs f0, 0x2e0(r31)
    b L_80052BC4
    L_80052BB0:
    lfs f0, lbl_80385B00
    lfs f1, 0x2e0(r31)
    fmuls f0, f0, f1
    fnmsubs f0, f2, f0, f1
    stfs f0, 0x2e0(r31)
    L_80052BC4:
    lfs f1, 0x13c(r31)
    lfs f0, lbl_80387918
    fcmpo cr0, f1, f0
    bge L_80052BD8
    fneg f1, f1
    L_80052BD8:
    stfs f1, 0x2e4(r31)
    lfs f0, lbl_80387934
    lfs f1, 0x2e4(r31)
    fcmpo cr0, f1, f0
    ble L_80052BF0
    b L_80052BF4
    L_80052BF0:
    fmr f0, f1
    L_80052BF4:
    stfs f0, 0x2e4(r31)
    mr r3, r31
    bl fn_80054840
    mr r3, r31
    bl fn_80054264
    mr r3, r31
    bl fn_80053628
    lwz r6, 0x2b0(r31)
    addi r3, r1, 0x2c
    addi r4, r1, 0xc
    li r5, 0x4
    lwz r0, 0x20(r6)
    sth r0, 0xc(r1)
    lwz r0, 0x24(r6)
    sth r0, 0xe(r1)
    lwz r0, 0x28(r6)
    sth r0, 0x10(r1)
    bl fn_8001295C
    lwz r0, 0x34(r31)
    cmpwi r0, 0x1
    bne L_80052CB0
    lfs f1, 0x2b4(r31)
    addi r3, r1, 0x20
    lfs f0, 0x364(r31)
    addi r4, r1, 0x14
    addi r5, r1, 0x2c
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x2b8(r31)
    lfs f0, 0x368(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x2bc(r31)
    lfs f0, 0x36c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_800131C4
    lfs f1, 0x2d8(r31)
    lfs f0, 0x360(r31)
    lfs f2, lbl_8038796C
    fsubs f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    sth r0, 0xc(r1)
    b L_80052CDC
    L_80052CB0:
    addi r3, r1, 0x20
    addi r4, r31, 0x2b4
    addi r5, r1, 0x2c
    bl fn_800131C4
    lfs f1, lbl_8038796C
    lfs f0, 0x2d8(r31)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    sth r0, 0xc(r1)
    L_80052CDC:
    lfs f2, lbl_8038796C
    lis r3, 0x1
    lfs f1, 0x2dc(r31)
    addi r0, r3, -0x8000
    lfs f0, 0x20(r1)
    addi r3, r1, 0x50
    fmuls f1, f2, f1
    addi r4, r1, 0xc
    li r5, 0x4
    fctiwz f1, f1
    stfd f1, 0x98(r1)
    lwz r6, 0x9c(r1)
    subf r0, r6, r0
    sth r0, 0xe(r1)
    lfs f1, 0x2e0(r31)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0xa0(r1)
    lwz r0, 0xa4(r1)
    sth r0, 0x10(r1)
    lwz r6, 0x2b0(r31)
    lfs f1, 0x0(r6)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lwz r6, 0x2b0(r31)
    lfs f0, 0x24(r1)
    lfs f1, 0x4(r6)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lwz r6, 0x2b0(r31)
    lfs f0, 0x28(r1)
    lfs f1, 0x8(r6)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    bl fn_8001295C
    addi r3, r1, 0x74
    addi r4, r1, 0x50
    addi r5, r1, 0x2c
    bl fn_80013228
    addi r3, r1, 0x74
    addi r4, r1, 0xc
    bl fn_80011F78
    lha r0, 0xc(r1)
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x2c
    stw r0, 0x90(r31)
    lha r0, 0xe(r1)
    stw r0, 0x94(r31)
    lha r0, 0x10(r1)
    stw r0, 0x98(r31)
    lfs f0, 0x2b4(r31)
    stfs f0, 0x14(r1)
    lfs f0, 0x2b8(r31)
    stfs f0, 0x18(r1)
    lfs f0, 0x2bc(r31)
    stfs f0, 0x1c(r1)
    bl fn_800131C4
    lwz r5, 0x2b0(r31)
    addi r3, r1, 0x20
    lfs f1, 0x20(r1)
    addi r4, r1, 0x14
    lfs f2, 0x0(r5)
    addi r5, r1, 0x2c
    lfs f0, lbl_8038793C
    fadds f1, f2, f1
    stfs f1, 0x348(r31)
    lwz r6, 0x2b0(r31)
    lfs f1, 0x24(r1)
    lfs f2, 0x4(r6)
    fadds f1, f2, f1
    stfs f1, 0x34c(r31)
    lwz r6, 0x2b0(r31)
    lfs f1, 0x28(r1)
    lfs f2, 0x8(r6)
    fadds f1, f2, f1
    stfs f1, 0x350(r31)
    lfs f1, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x18(r1)
    bl fn_800131C4
    lwz r4, 0x2b0(r31)
    mr r3, r31
    lfs f0, 0x20(r1)
    lfs f1, 0x0(r4)
    fadds f0, f1, f0
    stfs f0, 0x338(r31)
    lwz r4, 0x2b0(r31)
    lfs f0, 0x24(r1)
    lfs f1, 0x4(r4)
    fadds f0, f1, f0
    stfs f0, 0x33c(r31)
    lwz r4, 0x2b0(r31)
    lfs f0, 0x28(r1)
    lfs f1, 0x8(r4)
    fadds f0, f1, f0
    stfs f0, 0x340(r31)
    bl fn_80052F80
    mr r3, r31
    bl fn_80046ABC
    bl fn_8001D1C4
    cmpwi r3, 0x0
    beq L_80052E94
    lha r3, 0x268(r31)
    li r0, 0x1
    cmpwi r3, 0x1
    blt L_80052E8C
    mr r0, r3
    L_80052E8C:
    sth r0, 0x268(r31)
    b L_80052ED0
    L_80052E94:
    lha r0, 0x268(r31)
    cmpwi r0, 0x0
    bgt L_80052ED0
    lfs f1, lbl_80387928
    bl fn_8001D100
    lis r3, lbl_802A2B60@ha
    li r4, 0x1
    addi r5, r3, lbl_802A2B60@l
    mr r3, r31
    lbz r0, 0x177(r5)
    rlwimi r0, r4, 0, 31, 31
    li r4, 0x3
    stb r0, 0x177(r5)
    bl fn_80047C18
    b L_80052F5C
    L_80052ED0:
    lhz r3, 0x132(r31)
    rlwinm. r0, r3, 0, 25, 25
    beq L_80052F20
    lfs f1, 0x380(r31)
    lfs f0, lbl_8038799C
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80052F20
    lbz r3, 0xe6(r31)
    li r4, 0x110
    lfs f1, lbl_80387934
    li r5, 0x0
    lfs f2, lbl_80387918
    li r6, 0x0
    li r7, 0x0
    bl fn_80091A44
    mr r3, r31
    li r4, 0x1
    bl fn_80047C18
    b L_80052F5C
    L_80052F20:
    rlwinm. r0, r3, 0, 20, 20
    beq L_80052F40
    lfs f0, lbl_803879A0
    mr r3, r31
    li r4, 0x2
    stfs f0, 0x304(r31)
    bl fn_80047C18
    b L_80052F5C
    L_80052F40:
    rlwinm. r0, r3, 0, 19, 19
    beq L_80052F5C
    lfs f0, lbl_803879A4
    mr r3, r31
    li r4, 0x2
    stfs f0, 0x304(r31)
    bl fn_80047C18
    L_80052F5C:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    lwz r0, 0xd4(r1)
    lwz r31, 0xac(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}
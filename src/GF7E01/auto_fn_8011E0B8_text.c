#include "types.h"

extern M2C_UNK lbl_8025F9BC;
extern M2C_UNK lbl_8025FA5C;
extern M2C_UNK lbl_80385B08;
extern M2C_UNK lbl_8038A6D8;
extern M2C_UNK lbl_8038A6E0;
extern M2C_UNK lbl_8038A6E4;
extern M2C_UNK lbl_8038A6EC;
extern M2C_UNK lbl_8038A6F4;
extern M2C_UNK lbl_8038A6FC;
extern M2C_UNK lbl_8038A710;
extern M2C_UNK lbl_8038A73C;
extern M2C_UNK lbl_8038A758;
extern M2C_UNK lbl_8038A778;
extern M2C_UNK lbl_8038A77C;
extern M2C_UNK lbl_8038A780;
extern M2C_UNK lbl_8038A784;
extern M2C_UNK lbl_8038A788;
extern M2C_UNK lbl_8038A78C;
extern void fn_8001DA20(void);
extern void fn_8006F028(void);
extern void fn_8006F160(void);
extern void fn_80106FBC(void);
extern void fn_8015ECE4(void);

asm void fn_8011E0B8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x140
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stmw r26, -0x48(r12)
    lwz r28, 0xc0(r3)
    mr r27, r3
    addi r4, r1, 0x50
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0x60
    bl fn_80106FBC
    lis r3, lbl_8025F9BC@ha
    lfs f30, lbl_8038A6D8
    lfs f31, lbl_8038A6E4
    addi r29, r3, lbl_8025F9BC@l
    lfs f29, lbl_8038A6E0
    mr r26, r27
    li r30, 0x0
    L_8011E124:
    lfs f1, 0x50(r1)
    addi r3, r1, 0x40
    lfs f0, 0x70(r28)
    lfs f2, 0x54(r1)
    fsubs f0, f1, f0
    lfs f1, 0x58(r1)
    stfs f0, 0x40(r1)
    lfs f0, 0x74(r28)
    fsubs f0, f2, f0
    stfs f0, 0x44(r1)
    lfs f0, 0x78(r28)
    fsubs f0, f1, f0
    stfs f0, 0x48(r1)
    bl fn_8015ECE4
    fcmpo cr0, f1, f30
    bge L_8011E174
    addi r3, r1, 0x40
    bl fn_8015ECE4
    fneg f1, f1
    b L_8011E17C
    L_8011E174:
    addi r3, r1, 0x40
    bl fn_8015ECE4
    L_8011E17C:
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne L_8011E194
    li r0, 0x3
    stb r0, 0xe0(r26)
    b L_8011E19C
    L_8011E194:
    li r0, 0x5
    stb r0, 0xe0(r26)
    L_8011E19C:
    lbz r0, 0xe0(r26)
    extsb r0, r0
    cmpwi r0, 0x4
    beq L_8011E218
    bge L_8011E1BC
    cmpwi r0, 0x3
    bge L_8011E1F0
    b L_8011E218
    L_8011E1BC:
    cmpwi r0, 0x6
    bge L_8011E218
    lfs f3, lbl_8038A6E0
    lfs f2, lbl_80385B08
    lfs f1, 0xd0(r26)
    lfs f0, lbl_8038A6D8
    fnmsubs f1, f3, f2, f1
    stfs f1, 0xd0(r26)
    lfs f1, 0xd0(r26)
    fcmpo cr0, f1, f0
    bge L_8011E218
    stfs f0, 0xd0(r26)
    b L_8011E218
    L_8011E1F0:
    lfs f3, lbl_8038A6E0
    lfs f2, lbl_80385B08
    lfs f1, 0xd0(r26)
    lfs f0, lbl_8038A6EC
    fmadds f1, f3, f2, f1
    stfs f1, 0xd0(r26)
    lfs f1, 0xd0(r26)
    fcmpo cr0, f1, f0
    ble L_8011E218
    stfs f0, 0xd0(r26)
    L_8011E218:
    lfs f1, 0x8(r29)
    addi r30, r30, 0x1
    lfs f0, 0xd0(r26)
    cmpwi r30, 0x2
    fmadds f0, f29, f1, f0
    stfs f0, 0x80(r28)
    lfs f1, 0x1c(r29)
    addi r29, r29, 0x28
    lfs f0, 0xd0(r26)
    addi r26, r26, 0x14
    fmsubs f0, f29, f1, f0
    stfs f0, 0x140(r28)
    addi r28, r28, 0x180
    blt L_8011E124
    lwz r0, 0x94(r28)
    lis r4, 0x4330
    lis r3, lbl_8025FA5C@ha
    stw r4, 0xe0(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_8038A710
    stw r0, 0xe4(r1)
    addi r30, r3, lbl_8025FA5C@l
    lfs f3, lbl_8038A778
    li r29, 0x0
    lfd f0, 0xe0(r1)
    lfs f2, lbl_80385B08
    fsubs f0, f0, f1
    stw r4, 0xe0(r1)
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r0, 0xec(r1)
    stw r0, 0x94(r28)
    lwz r0, 0x154(r28)
    lfs f2, lbl_80385B08
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    stw r4, 0xe0(r1)
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r0, 0xec(r1)
    stw r0, 0x154(r28)
    lwz r0, 0x214(r28)
    lfs f2, lbl_80385B08
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    stw r4, 0xe0(r1)
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r0, 0xec(r1)
    stw r0, 0x214(r28)
    lwz r0, 0x2d4(r28)
    lfs f2, lbl_80385B08
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r0, 0xec(r1)
    stw r0, 0x2d4(r28)
    addi r28, r28, 0x300
    L_8011E32C:
    lwz r3, 0x0(r30)
    bl fn_8006F160
    addi r0, r3, 0x1
    mr r31, r27
    stw r0, 0x10(r1)
    li r26, 0x0
    b L_8011E620
    L_8011E348:
    lwz r3, 0x0(r30)
    mr r4, r26
    addi r5, r1, 0x30
    addi r6, r1, 0x14
    bl fn_8006F028
    cmpwi r3, 0x0
    blt L_8011E618
    lfs f1, 0x50(r1)
    addi r3, r1, 0x20
    lfs f0, 0x30(r1)
    lfs f3, 0x54(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x58(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_8015ECE4
    lfs f0, lbl_8038A6D8
    fcmpo cr0, f1, f0
    bge L_8011E3B8
    addi r3, r1, 0x20
    bl fn_8015ECE4
    fneg f1, f1
    b L_8011E3C0
    L_8011E3B8:
    addi r3, r1, 0x20
    bl fn_8015ECE4
    L_8011E3C0:
    lwz r0, 0x0(r30)
    cmpwi r0, 0x13
    bge L_8011E3E4
    cmpwi r0, 0xe
    beq L_8011E57C
    blt L_8011E614
    cmpwi r0, 0x11
    bge L_8011E3F4
    b L_8011E614
    L_8011E3E4:
    cmpwi r0, 0x15
    beq L_8011E4EC
    bge L_8011E614
    b L_8011E498
    L_8011E3F4:
    lfs f0, lbl_8038A77C
    fcmpo cr0, f1, f0
    bge L_8011E450
    lis r3, 0x1
    lwz r4, 0x90(r28)
    addi r0, r3, -0x8000
    cmpw r4, r0
    bge L_8011E614
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0xec(r1)
    lfd f1, lbl_8038A710
    stw r0, 0xe8(r1)
    lfs f3, lbl_8038A73C
    lfd f0, 0xe8(r1)
    lfs f2, lbl_80385B08
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r0, 0xe4(r1)
    stw r0, 0x90(r28)
    b L_8011E614
    L_8011E450:
    lwz r0, 0x90(r28)
    cmpwi r0, 0x0
    ble L_8011E614
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0xec(r1)
    lfd f1, lbl_8038A710
    stw r0, 0xe8(r1)
    lfs f3, lbl_8038A73C
    lfd f0, 0xe8(r1)
    lfs f2, lbl_80385B08
    fsubs f0, f0, f1
    fnmsubs f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r0, 0xe4(r1)
    stw r0, 0x90(r28)
    b L_8011E614
    L_8011E498:
    lfs f0, lbl_8038A780
    fcmpo cr0, f1, f0
    bge L_8011E4C8
    lfs f2, 0x84(r28)
    lfs f0, lbl_8038A6D8
    fcmpo cr0, f2, f0
    bge L_8011E614
    lfs f1, lbl_8038A784
    lfs f0, lbl_80385B08
    fmadds f0, f1, f0, f2
    stfs f0, 0x84(r28)
    b L_8011E614
    L_8011E4C8:
    lfs f2, 0x84(r28)
    lfs f0, 0x34(r1)
    fcmpo cr0, f2, f0
    ble L_8011E614
    lfs f1, lbl_8038A784
    lfs f0, lbl_80385B08
    fnmsubs f0, f1, f0, f2
    stfs f0, 0x84(r28)
    b L_8011E614
    L_8011E4EC:
    lwz r3, 0xcc(r1)
    lis r0, 0x4330
    stw r0, 0xe8(r1)
    xoris r0, r3, 0x8000
    lfd f3, lbl_8038A710
    stw r0, 0xec(r1)
    lfs f2, 0xd0(r1)
    lfd f0, 0xe8(r1)
    lfs f1, lbl_8038A788
    fsubs f3, f0, f3
    lfs f0, lbl_8038A6D8
    fadds f2, f3, f2
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8011E54C
    lfs f2, 0xf8(r31)
    lfs f1, lbl_8038A78C
    fcmpo cr0, f2, f1
    bge L_8011E568
    lfs f0, lbl_80385B08
    fmadds f0, f1, f0, f2
    stfs f0, 0xf8(r31)
    b L_8011E568
    L_8011E54C:
    lfs f2, 0xf8(r31)
    fcmpo cr0, f2, f0
    ble L_8011E568
    lfs f1, lbl_8038A78C
    lfs f0, lbl_80385B08
    fnmsubs f0, f1, f0, f2
    stfs f0, 0xf8(r31)
    L_8011E568:
    lfs f1, 0x30(r1)
    lfs f0, 0xf8(r31)
    fsubs f0, f1, f0
    stfs f0, 0x80(r28)
    b L_8011E614
    L_8011E57C:
    lbz r3, 0xb1(r28)
    li r0, 0x1
    rlwimi r3, r0, 2, 29, 29
    lis r0, 0x4330
    stb r3, 0xb1(r28)
    lfd f4, lbl_8038A710
    lwz r3, 0xcc(r1)
    stw r0, 0xe8(r1)
    xoris r0, r3, 0x8000
    lfs f2, 0xd0(r1)
    stw r0, 0xec(r1)
    lfs f1, lbl_8038A788
    lfd f3, 0xe8(r1)
    lfs f0, lbl_8038A6D8
    fsubs f3, f3, f4
    fadds f2, f3, f2
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8011E5F0
    lfs f2, 0x138(r31)
    lfs f0, lbl_8038A758
    fcmpo cr0, f2, f0
    bge L_8011E604
    lfs f1, lbl_8038A6F4
    lfs f0, lbl_80385B08
    fmadds f0, f1, f0, f2
    stfs f0, 0x138(r31)
    b L_8011E604
    L_8011E5F0:
    lfs f1, 0x138(r31)
    lfs f0, lbl_8038A6FC
    fcmpo cr0, f1, f0
    ble L_8011E604
    stfs f0, 0x138(r31)
    L_8011E604:
    lfs f1, 0x34(r1)
    lfs f0, 0x138(r31)
    fadds f0, f1, f0
    stfs f0, 0x84(r28)
    L_8011E614:
    addi r28, r28, 0xc0
    L_8011E618:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
    L_8011E620:
    lwz r0, 0x10(r1)
    cmpw r26, r0
    blt L_8011E348
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmplwi r29, 0x6
    blt L_8011E32C
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r26, -0x48(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
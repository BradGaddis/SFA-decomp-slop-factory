#include "types.h"

void fn_80067098(void);
extern u8 lbl_802B2CD0[];
extern u8 lbl_80387DA0[];
extern u8 lbl_80387DA4[];
asm void fn_80067098(void) {
    nofralloc
    cmpwi r3, 0x0
    lis r6, lbl_802B2CD0@ha
    stwu r1, -0x20(r1)
    addi r6, r6, lbl_802B2CD0@l
    blt L_800670CC
    cmpwi r3, 0x200
    bge L_800670CC
    mulli r0, r3, 0x24
    addi r3, r6, 0xda0
    add r3, r3, r0
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne L_800670E8
L_800670CC:
    lfs f3, lbl_80387DA4@l(r0)
    li r3, -0x1
    lfs f1, lbl_80387DA0@l(r0)
    stfs f3, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f3, 0x8(r5)
    b L_800672D0
L_800670E8:
    lha r0, 0x18(r3)
    lwz r9, 0x8(r3)
    cmpwi r0, 0x0
    lwz r8, 0x4(r3)
    blt L_800672B8
    cmpwi r0, 0x2d0
    bge L_800672B8
    slwi r0, r0, 2
    addi r3, r6, 0x260
    lwzx r7, r3, r0
    cmplwi r7, 0x0
    beq L_800672B8
    cmpwi r4, 0x0
    blt L_800672B8
    lha r0, 0x20(r7)
    cmpw r4, r0
    bge L_800672B8
    slwi r0, r4, 4
    lwz r4, 0x50(r7)
    mfspr r10, GQR5
    lis r3, 0x605
    addi r6, r6, 0x59a0
    addi r3, r3, 0x605
    stw r10, 0x14(r6)
    mtspr GQR5, r3
    lis r3, 0xe07
    addi r3, r3, 0xe07
    mtspr GQR6, r3
    lis r3, 0x606
    addi r3, r3, 0x606
    mtspr GQR7, r3
    lhax r3, r4, r0
    lwz r4, 0x58(r7)
    cmpwi r3, 0x0
    ble L_80067194
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r4, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    b L_800671B8
L_80067194:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r4
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
L_800671B8:
    lwz r0, 0x14(r6)
    mtspr GQR5, r0
    cmplwi r8, 0x0
    beq L_8006722C
    lfs f5, 0xc(r1)
    lfs f1, 0xc(r8)
    lfs f6, 0x8(r1)
    fmuls f1, f5, f1
    lfs f3, 0x0(r8)
    lfs f7, 0x10(r1)
    lfs f4, 0x18(r8)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x0(r5)
    lfs f1, 0x10(r8)
    lfs f3, 0x4(r8)
    fmuls f1, f5, f1
    lfs f4, 0x1c(r8)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x4(r5)
    lfs f1, 0x14(r8)
    lfs f3, 0x8(r8)
    fmuls f1, f5, f1
    lfs f4, 0x20(r8)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x8(r5)
    b L_800672B0
L_8006722C:
    cmplwi r9, 0x0
    beq L_80067298
    lfs f5, 0xc(r1)
    lfs f1, 0x10(r9)
    lfs f6, 0x8(r1)
    fmuls f1, f5, f1
    lfs f3, 0x0(r9)
    lfs f7, 0x10(r1)
    lfs f4, 0x20(r9)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x0(r5)
    lfs f1, 0x14(r9)
    lfs f3, 0x4(r9)
    fmuls f1, f5, f1
    lfs f4, 0x24(r9)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x4(r5)
    lfs f1, 0x18(r9)
    lfs f3, 0x8(r9)
    fmuls f1, f5, f1
    lfs f4, 0x28(r9)
    fmadds f1, f6, f3, f1
    fmadds f1, f7, f4, f1
    stfs f1, 0x8(r5)
    b L_800672B0
L_80067298:
    lfs f1, 0x8(r1)
    lfs f3, 0xc(r1)
    stfs f1, 0x0(r5)
    lfs f1, 0x10(r1)
    stfs f3, 0x4(r5)
    stfs f1, 0x8(r5)
L_800672B0:
    li r3, 0x0
    b L_800672D0
L_800672B8:
    lfs f3, lbl_80387DA4@l(r0)
    li r3, -0x1
    lfs f1, lbl_80387DA0@l(r0)
    stfs f3, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f3, 0x8(r5)
L_800672D0:
    addi r1, r1, 0x20
    blr
}

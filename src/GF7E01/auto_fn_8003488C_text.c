#include "types.h"

extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D0C;
extern M2C_UNK lbl_802A2E54;
extern M2C_UNK lbl_80385CE8;
extern M2C_UNK lbl_80385CEC;
extern M2C_UNK lbl_8038736C;
extern M2C_UNK lbl_80387370;
extern M2C_UNK lbl_80387378;
extern M2C_UNK lbl_80387380;
extern M2C_UNK lbl_803873E8;
extern void fn_8002045C(void);
extern void fn_80024BF4(void);
extern void fn_80030E34(void);
extern void fn_80061F84(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);

asm void fn_8003488C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x160
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    mr r11, r12
    stmw r16, -0x70(r12)
    mr r28, r10
    lis r10, lbl_802A2B60@ha
    lwz r29, 0x8(r11)
    fmr f29, f1
    lfs f0, 0x0(r28)
    addi r10, r10, lbl_802A2B60@l
    lwz r30, 0xc(r11)
    mr r21, r3
    stfs f0, 0x0(r29)
    lwz r31, 0x10(r11)
    mr r22, r4
    lfs f0, 0x4(r28)
    mr r23, r5
    mr r24, r6
    mr r25, r7
    stfs f0, 0x4(r29)
    mr r26, r8
    mr r27, r9
    li r18, -0x1
    lfs f0, 0x8(r28)
    li r6, 0x0
    stfs f0, 0x8(r29)
    stfs f29, 0x0(r30)
    lbz r0, 0x13d(r10)
    lbz r7, 0xe6(r3)
    cmplwi r0, 0x1
    beq L_80034938
    li r6, 0xf
    b L_80034A48
    L_80034938:
    cmplwi r7, 0x4
    bge L_80034A48
    lis r4, lbl_802A2E54@ha
    li r3, 0x1
    addi r5, r4, lbl_802A2E54@l
    lbz r0, 0x0(r5)
    add r4, r5, r7
    lbz r4, 0x14(r4)
    clrlwi. r11, r0, 31
    beq L_80034968
    lha r7, 0x18(r10)
    b L_8003496C
    L_80034968:
    lha r7, 0x1c(r10)
    L_8003496C:
    lbz r0, 0x14(r5)
    cmpw r4, r0
    beq L_80034980
    extsh. r0, r7
    bgt L_80034988
    L_80034980:
    slw r0, r3, r6
    clrlwi r6, r0, 16
    L_80034988:
    cmpwi r11, 0x0
    addi r8, r10, 0x48
    addi r9, r5, 0x1
    li r5, 0x1
    beq L_800349A4
    lha r7, 0x18(r8)
    b L_800349A8
    L_800349A4:
    lha r7, 0x1c(r8)
    L_800349A8:
    lbz r0, 0x14(r9)
    cmpw r4, r0
    beq L_800349BC
    extsh. r0, r7
    bgt L_800349C8
    L_800349BC:
    slw r0, r3, r5
    or r0, r6, r0
    clrlwi r6, r0, 16
    L_800349C8:
    cmpwi r11, 0x0
    li r5, 0x2
    addi r8, r8, 0x48
    addi r9, r9, 0x1
    beq L_800349E4
    lha r7, 0x18(r8)
    b L_800349E8
    L_800349E4:
    lha r7, 0x1c(r8)
    L_800349E8:
    lbz r0, 0x14(r9)
    cmpw r4, r0
    beq L_800349FC
    extsh. r0, r7
    bgt L_80034A08
    L_800349FC:
    slw r0, r3, r5
    or r0, r6, r0
    clrlwi r6, r0, 16
    L_80034A08:
    cmpwi r11, 0x0
    li r5, 0x3
    addi r8, r8, 0x48
    addi r9, r9, 0x1
    beq L_80034A24
    lha r7, 0x18(r8)
    b L_80034A28
    L_80034A24:
    lha r7, 0x1c(r8)
    L_80034A28:
    lbz r0, 0x14(r9)
    cmpw r4, r0
    beq L_80034A3C
    extsh. r0, r7
    bgt L_80034A48
    L_80034A3C:
    slw r0, r3, r5
    or r0, r6, r0
    clrlwi r6, r0, 16
    L_80034A48:
    li r0, 0x0
    lfs f0, lbl_80387380
    stw r0, 0x10(r1)
    extsh r0, r25
    fadds f31, f0, f29
    clrlwi r20, r6, 16
    lfs f0, 0x0(r28)
    neg r19, r0
    li r16, 0x0
    stfs f0, 0x70(r1)
    lfs f0, 0x4(r28)
    stfs f0, 0x74(r1)
    lfs f0, 0x8(r28)
    stfs f0, 0x78(r1)
    b L_80034CAC
    L_80034A84:
    lwz r4, 0x0(r17)
    lhz r3, 0xc8(r4)
    rlwinm. r0, r3, 0, 21, 27
    beq L_80034CAC
    and. r0, r3, r20
    bne L_80034CAC
    rlwinm. r0, r3, 0, 17, 17
    beq L_80034CAC
    cmplw r21, r4
    beq L_80034CAC
    lwz r3, 0x10(r4)
    cmplwi r3, 0x0
    beq L_80034ACC
    lbz r0, 0x4(r3)
    cmplwi r0, 0x6
    bne L_80034ACC
    cmplw r21, r3
    beq L_80034CAC
    L_80034ACC:
    lfs f0, 0x40(r17)
    mr r5, r26
    addi r3, r1, 0x50
    addi r4, r1, 0x60
    stfs f0, 0x60(r1)
    lfs f0, 0x44(r17)
    stfs f0, 0x64(r1)
    lfs f0, 0x48(r17)
    stfs f0, 0x68(r1)
    bl fn_8015E8A8
    addi r3, r1, 0x50
    bl fn_8015ECE4
    fmr f30, f1
    fcmpo cr0, f30, f31
    bgt L_80034CAC
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8002045C
    mr r4, r26
    addi r3, r1, 0x40
    bl fn_8002045C
    lfs f1, 0x68(r1)
    lfs f0, 0x48(r1)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    beq L_80034CAC
    extsh r0, r23
    lis r6, 0x4330
    xoris r3, r0, 0x8000
    extsh r0, r24
    stw r3, 0xbc(r1)
    xoris r0, r0, 0x8000
    xoris r4, r19, 0x8000
    lfd f0, lbl_80387378
    stw r6, 0xb8(r1)
    lfs f3, 0x60(r1)
    lfd f2, 0xb8(r1)
    stw r0, 0xcc(r1)
    fsubs f2, f2, f0
    lfs f4, 0x64(r1)
    stw r6, 0xc8(r1)
    lfs f6, lbl_80385CE8
    fsubs f5, f3, f2
    lfd f2, 0xc8(r1)
    stw r4, 0xe4(r1)
    fsubs f3, f2, f0
    fctiwz f5, f5
    stw r6, 0xe0(r1)
    lfd f2, 0xe0(r1)
    fsubs f3, f4, f3
    stfd f5, 0xc0(r1)
    fsubs f2, f2, f0
    lwz r0, 0xc4(r1)
    fctiwz f3, f3
    stw r6, 0xd8(r1)
    extsh r0, r0
    fmuls f2, f2, f6
    xoris r5, r0, 0x8000
    stfd f3, 0xd0(r1)
    stw r5, 0xdc(r1)
    lwz r7, 0xd4(r1)
    lfd f3, 0xd8(r1)
    fsubs f3, f3, f0
    fcmpo cr0, f3, f2
    blt L_80034CAC
    extsh r0, r25
    stw r6, 0xd8(r1)
    xoris r3, r0, 0x8000
    stw r3, 0xdc(r1)
    lfd f2, 0xd8(r1)
    stw r5, 0xe4(r1)
    fsubs f2, f2, f0
    stw r6, 0xe0(r1)
    lfd f3, 0xe0(r1)
    fmuls f2, f2, f6
    fsubs f3, f3, f0
    fcmpo cr0, f3, f2
    bgt L_80034CAC
    stw r4, 0xdc(r1)
    extsh r0, r7
    xoris r0, r0, 0x8000
    lfs f4, lbl_80385CEC
    stw r6, 0xd8(r1)
    lfd f2, 0xd8(r1)
    stw r0, 0xe4(r1)
    fsubs f2, f2, f0
    stw r6, 0xe0(r1)
    lfd f3, 0xe0(r1)
    fmuls f2, f2, f4
    fsubs f3, f3, f0
    fcmpo cr0, f3, f2
    blt L_80034CAC
    stw r3, 0xdc(r1)
    stw r6, 0xd8(r1)
    lfd f2, 0xd8(r1)
    stw r0, 0xe4(r1)
    fsubs f2, f2, f0
    stw r6, 0xe0(r1)
    lfd f3, 0xe0(r1)
    fmuls f2, f2, f4
    fsubs f0, f3, f0
    fcmpo cr0, f0, f2
    bgt L_80034CAC
    lfs f0, lbl_80387370
    fcmpo cr0, f1, f0
    blt L_80034CAC
    lfs f2, 0x50(r1)
    fmr f31, f30
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    stfs f2, 0x70(r1)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    lwz r3, 0x0(r17)
    cmplwi r3, 0x0
    beq L_80034CA8
    lwz r18, 0x0(r3)
    mr r16, r17
    b L_80034CAC
    L_80034CA8:
    li r18, -0x1
    L_80034CAC:
    addi r3, r1, 0x10
    bl fn_80024BF4
    mr. r17, r3
    bne L_80034A84
    cmplwi r16, 0x0
    bne L_80034CCC
    li r3, -0x1
    b L_80034E54
    L_80034CCC:
    fcmpo cr0, f31, f29
    ble L_80034CDC
    li r3, -0x1
    b L_80034E54
    L_80034CDC:
    lwz r3, 0x0(r16)
    lwz r0, 0x0(r3)
    cmplw r0, r18
    bne L_80034D00
    lhz r0, 0xc8(r3)
    rlwinm. r0, r0, 0, 17, 17
    bne L_80034D00
    li r3, -0x1
    b L_80034E54
    L_80034D00:
    addi r3, r1, 0x30
    addi r4, r1, 0x70
    bl fn_8015E904
    lwz r17, 0x0(r16)
    addi r3, r1, 0x14
    addi r4, r1, 0x30
    bl fn_8015E904
    fmr f2, f31
    lfs f1, lbl_8038736C
    mr r3, r26
    mr r6, r21
    addi r4, r1, 0x14
    addi r5, r1, 0x80
    li r7, 0x40
    bl fn_80061F84
    lfs f0, lbl_80387370
    fcmpo cr0, f1, f0
    ble L_80034D5C
    lwz r0, 0xb0(r1)
    cmplw r0, r17
    beq L_80034D5C
    li r0, 0x0
    b L_80034D60
    L_80034D5C:
    li r0, 0x1
    L_80034D60:
    cmplwi r0, 0x0
    bne L_80034D70
    li r3, -0x1
    b L_80034E54
    L_80034D70:
    stfs f31, 0x0(r30)
    mr r3, r28
    addi r4, r1, 0x70
    bl fn_8015E904
    lfs f0, 0x0(r28)
    cmpwi r31, 0x0
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r28)
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r28)
    stfs f0, 0x8(r29)
    beq L_80034E50
    lwz r3, 0x0(r16)
    lwz r0, 0x0(r3)
    cmplw r0, r18
    bne L_80034E48
    mr r5, r27
    addi r3, r1, 0x20
    addi r4, r16, 0x90
    bl fn_8015E8A8
    lha r4, 0x0(r22)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    mr r3, r28
    xoris r0, r4, 0x8000
    lfd f2, lbl_80387378
    stw r0, 0xe4(r1)
    mr r4, r26
    lfs f0, lbl_803873E8
    addi r5, r1, 0x20
    lfd f1, 0xe0(r1)
    addi r6, r16, 0x40
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    bl fn_80030E34
    lfs f0, lbl_80387370
    fcmpo cr0, f1, f0
    blt L_80034E28
    mr r3, r28
    mr r4, r29
    bl fn_8015ECBC
    lis r3, lbl_802A2D0C@ha
    addi r3, r3, lbl_802A2D0C@l
    lfs f0, 0x8(r3)
    fcmpo cr0, f1, f0
    bge L_80034E50
    L_80034E28:
    lfs f0, 0x0(r29)
    li r3, -0x1
    stfs f0, 0x0(r28)
    lfs f0, 0x4(r29)
    stfs f0, 0x4(r28)
    lfs f0, 0x8(r29)
    stfs f0, 0x8(r28)
    b L_80034E54
    L_80034E48:
    li r3, -0x1
    b L_80034E54
    L_80034E50:
    mr r3, r18
    L_80034E54:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r16, -0x70(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
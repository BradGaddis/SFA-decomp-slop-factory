#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_11_data_0[];
extern u8 lbl_11_bss_0[];
extern u8 lbl_11_rodata_348[];
extern u8 lbl_11_rodata_34C[];
extern u8 lbl_80223560[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void fn_11_31198(void);
extern void fn_11_34918(void);
extern void fn_11_D50(void);
extern void fn_8001AF34(void);
extern void fn_8001D100(void);
extern void fn_8001D398(void);
extern void fn_8001D458(void);
extern void fn_8001D4F8(void);
extern void fn_8001DCD4(void);
extern void fn_8001E04C(void);
extern void fn_8003AB80(void);
extern void fn_8003CE84(void);
extern void fn_8003E828(void);
extern void fn_8003E878(void);
extern void fn_80040EFC(void);
extern void fn_80042068(void);
extern void fn_80042DE4(void);
extern void fn_80057E9C(void);
extern void fn_80059138(void);
extern void fn_8007323C(void);
extern void fn_80073C40(void);
extern void fn_800796A4(void);
extern void fn_8008FD50(void);
extern void fn_80096ECC(void);
extern void fn_800A9C40(void);
extern void fn_800B4028(void);
extern void fn_8010C758(void);
extern void fn_80114188(void);
extern void fn_801143CC(void);
extern void fn_80114404(void);
extern void fn_8011442C(void);
extern void fn_80114454(void);
extern void fn_80177900(void);

asm void fn_11_500(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r29, r3
    stw r28, 0x30(r1)
    bl fn_8001DCD4
    lis r3, lbl_802A2B60@ha
    addi r31, r3, lbl_802A2B60@l
    lbz r0, 0x14c(r31)
    cmplwi r0, 0x0
    beq L_00000544
    li r3, 0x7
    bl fn_8001D398
    b L_00000D30
    L_00000544:
    lhz r0, 0x148(r31)
    cmplwi r0, 0x0
    bne L_0000055C
    lwz r3, 0x15c(r31)
    addi r0, r3, 0x1
    stw r0, 0x15c(r31)
    L_0000055C:
    lhz r0, 0x148(r31)
    clrlwi. r0, r0, 31
    bne L_00000D30
    lis r3, lbl_11_bss_0@ha
    lwz r0, lbl_11_bss_0@l(r3)
    cmplwi r0, 0x0
    beq L_00000598
    bl fn_8001AF34
    cmpwi r3, 0x0
    bgt L_00000598
    li r3, 0x1000
    bl fn_80059138
    cmpwi r3, 0x0
    beq L_00000598
    bl fn_80057E9C
    L_00000598:
    lhz r0, 0x148(r31)
    clrlwi. r0, r0, 31
    bne L_00000D30
    lwz r0, 0x34(r29)
    cmplwi r0, 0x9
    bgt L_00000D30
    lis r3, jumptable_11_data_0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_11_data_0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x1
    bl fn_8001D398
    lis r3, lbl_802A2B60@ha
    li r0, 0x0
    addi r4, r3, lbl_802A2B60@l
    mr r3, r29
    stw r0, 0x15c(r4)
    bl fn_11_D50
    li r3, 0x0
    bl fn_8003E878
    li r3, 0x0
    bl fn_8003E828
    bl fn_8010C758
    bl fn_80114454
    lwz r4, 0x38(r29)
    li r3, 0x1
    li r0, 0x0
    addi r4, r4, 0x1
    stw r4, 0x38(r29)
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x3
    blt L_00000D30
    li r3, 0x1
    bl fn_8003E878
    li r3, 0x4
    bl fn_8001D398
    li r3, 0x5
    bl fn_8001D398
    li r3, 0x2
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x1
    beq L_000006B0
    bge L_00000D30
    cmpwi r0, 0x0
    bge L_00000678
    b L_00000D30
    L_00000678:
    li r3, 0x1
    bl fn_8003E828
    lis r3, lbl_11_bss_0@ha
    li r0, 0x1
    stw r0, lbl_11_bss_0@l(r3)
    bl fn_8001D4F8
    lis r3, lbl_802A2D20@ha
    li r0, 0x0
    addi r3, r3, lbl_802A2D20@l
    sth r0, 0x148(r31)
    stb r0, 0xb8(r3)
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    L_000006B0:
    lis r3, lbl_802A2B60@ha
    addi r6, r3, lbl_802A2B60@l
    lbz r0, 0x142(r6)
    cmplwi r0, 0x5
    bne L_00000764
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_34C@ha
    lfs f1, 0x160(r6)
    lis r5, lbl_11_bss_0@ha
    lfs f2, lbl_80385B08@l(r4)
    li r0, 0x1
    lfs f0, lbl_11_rodata_34C@l(r3)
    fadds f1, f1, f2
    stw r0, lbl_11_bss_0@l(r5)
    fcmpo cr0, f1, f0
    stfs f1, 0x160(r6)
    ble L_000006F8
    stfs f0, 0x160(r6)
    L_000006F8:
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_11_rodata_348@ha
    addi r4, r4, lbl_802A2B60@l
    lfs f0, lbl_11_rodata_348@l(r3)
    lfs f1, 0x164(r4)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    stfs f1, 0x164(r4)
    bge L_00000720
    stfs f0, 0x164(r4)
    L_00000720:
    lis r3, lbl_802A2B60@ha
    addi r4, r3, lbl_802A2B60@l
    lwz r5, 0x0(r4)
    cmplwi r5, 0x0
    beq L_00000748
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r4)
    cmplw r3, r0
    bne L_00000748
    b L_0000074C
    L_00000748:
    li r5, 0x0
    L_0000074C:
    cmplwi r5, 0x0
    bne L_00000D30
    lis r3, lbl_11_rodata_348@ha
    lfs f1, lbl_11_rodata_348@l(r3)
    bl fn_8001D100
    b L_00000D30
    L_00000764:
    lis r3, lbl_11_bss_0@ha
    li r4, 0x0
    cmplwi r0, 0x6
    stw r4, lbl_11_bss_0@l(r3)
    blt L_000007EC
    lis r3, lbl_802A2D20@ha
    addi r3, r3, lbl_802A2D20@l
    lbz r0, 0xa8(r3)
    cmplwi r0, 0x0
    beq L_000007DC
    lbz r0, 0x13c(r6)
    cmplwi r0, 0x19
    beq L_000007A0
    cmplwi r0, 0x1a
    bne L_000007C8
    L_000007A0:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lha r0, 0x1c(r3)
    cmpwi r0, 0x0
    ble L_000007C8
    li r3, 0x9
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    L_000007C8:
    li r3, 0x4
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    L_000007DC:
    li r0, 0x3
    stw r0, 0x34(r29)
    stw r4, 0x38(r29)
    b L_00000D30
    L_000007EC:
    cmplwi r0, 0x5
    bge L_00000D30
    li r0, 0x1
    stw r0, 0x34(r29)
    stw r4, 0x38(r29)
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x1
    beq L_0000087C
    bge L_00000D30
    cmpwi r0, 0x0
    bge L_00000820
    b L_00000D30
    L_00000820:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x16f(r3)
    extrwi. r0, r0, 1, 30
    bne L_00000D30
    lis r3, lbl_802A2D20@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_802A2D20@l
    lfs f1, lbl_80385B08@l(r4)
    lfs f2, 0xb4(r5)
    lis r3, lbl_11_rodata_348@ha
    lfs f0, lbl_11_rodata_348@l(r3)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0xb4(r5)
    cror eq, lt, eq
    bne L_00000D30
    stfs f0, 0xb4(r5)
    li r3, 0x7
    bl fn_8001D398
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    L_0000087C:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x9
    bge L_00000898
    cmplwi r0, 0x5
    bgt L_00000D30
    L_00000898:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x1
    beq L_00000928
    bge L_000008C8
    cmpwi r0, 0x0
    bge L_000008D4
    b L_00000D30
    L_000008C8:
    cmpwi r0, 0x3
    bge L_00000D30
    b L_000009B4
    L_000008D4:
    lis r3, lbl_802A2D20@ha
    lbzu r0, lbl_802A2D20@l(r3)
    extsb. r0, r0
    bgt L_000008EC
    li r0, 0x1
    stb r0, 0x1(r3)
    L_000008EC:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x16f(r3)
    extrwi. r0, r0, 1, 30
    bne L_00000D30
    lis r3, lbl_802A2D20@ha
    lbz r0, lbl_802A2D20@l(r3)
    extsb. r0, r0
    bgt L_0000091C
    li r3, 0x6
    li r4, 0x2
    bl fn_8008FD50
    L_0000091C:
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    L_00000928:
    lis r3, lbl_802A2D20@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_802A2D20@l
    lfs f1, lbl_80385B08@l(r4)
    lfs f2, 0xb4(r5)
    lis r3, lbl_11_rodata_348@ha
    lfs f0, lbl_11_rodata_348@l(r3)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0xb4(r5)
    cror eq, lt, eq
    bne L_00000D30
    lis r3, lbl_802A2B60@ha
    stfs f0, 0xb4(r5)
    addi r3, r3, lbl_802A2B60@l
    lha r0, 0x18(r3)
    cmpwi r0, 0x0
    bgt L_0000097C
    lha r0, 0x1c(r3)
    cmpwi r0, 0x0
    ble L_000009A0
    L_0000097C:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lhz r0, 0x14a(r3)
    ori r0, r0, 0x400
    sth r0, 0x14a(r3)
    bl fn_80114188
    li r0, 0x2
    stw r0, 0x38(r29)
    b L_00000D30
    L_000009A0:
    li r3, 0x6
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    L_000009B4:
    bl fn_80114404
    cmpwi r3, 0x0
    bne L_00000D30
    li r3, 0x6
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    beq L_000009E4
    b L_00000A20
    L_000009E4:
    lis r3, lbl_802A2D20@ha
    lbzu r0, lbl_802A2D20@l(r3)
    extsb. r0, r0
    bgt L_000009FC
    li r0, 0x1
    stb r0, 0x1(r3)
    L_000009FC:
    li r3, 0x21
    bl fn_800A9C40
    li r3, 0x1
    bl fn_8001D398
    bl fn_80114188
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    b L_00000D30
    L_00000A20:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x3
    blt L_00000D30
    li r3, 0x6
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    bl fn_80114454
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x1
    beq L_00000C50
    bge L_00000D30
    cmpwi r0, 0x0
    bge L_00000A68
    b L_00000D30
    L_00000A68:
    lis r3, lbl_802A2B60@ha
    lis r4, lbl_802B2900@ha
    addi r31, r3, lbl_802A2B60@l
    addi r3, r4, lbl_802B2900@l
    lwz r4, 0x17c(r31)
    bl fn_8003CE84
    lis r3, lbl_802A2B60@ha
    lis r5, lbl_802B2900@ha
    addi r4, r3, lbl_802A2B60@l
    lwz r4, 0x188(r4)
    addi r3, r5, lbl_802B2900@l
    bl fn_8003CE84
    bl fn_8001E04C
    lis r3, lbl_802A2D20@ha
    addi r5, r3, lbl_802A2D20@l
    lbz r4, 0x0(r5)
    extsb. r0, r4
    bgt L_00000AC4
    li r3, 0x7
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    L_00000AC4:
    lis r3, lbl_802A2B60@ha
    subi r0, r4, 0x1
    addi r28, r3, lbl_802A2B60@l
    stb r0, 0x0(r5)
    stb r0, 0x15(r28)
    bl fn_80073C40
    lis r3, lbl_802A2D20@ha
    li r30, 0x0
    lbz r0, lbl_802A2D20@l(r3)
    extsb. r0, r0
    blt L_00000C30
    li r3, 0x0
    bl fn_8001D458
    lis r4, lbl_802A2D20@ha
    addi r3, r1, 0x10
    addi r5, r4, lbl_802A2D20@l
    lbz r0, 0x0(r5)
    addi r4, r1, 0x1c
    stb r0, 0x15(r28)
    bl fn_11_34918
    lis r3, lbl_802A2B60@ha
    lis r4, lbl_80223560@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    addi r3, r4, lbl_80223560@l
    mulli r0, r0, 0x14
    add r3, r3, r0
    lbz r3, 0x6(r3)
    rlwinm. r0, r3, 0, 29, 29
    beq L_00000B44
    li r28, 0x1
    b L_00000B58
    L_00000B44:
    rlwinm. r0, r3, 0, 30, 30
    beq L_00000B54
    li r28, 0x3
    b L_00000B58
    L_00000B54:
    li r28, 0x0
    L_00000B58:
    cmpwi r28, 0x0
    beq L_00000B7C
    mr r5, r28
    addi r3, r1, 0x10
    addi r4, r1, 0x1c
    bl fn_8003AB80
    mr. r30, r3
    bne L_00000B7C
    li r28, 0x0
    L_00000B7C:
    lwz r6, 0x1c(r1)
    lis r3, lbl_802A2B60@ha
    lwz r5, 0x20(r1)
    addi r4, r3, lbl_802A2B60@l
    lwz r0, 0x24(r1)
    mr r8, r30
    sth r6, 0x8(r1)
    addi r6, r1, 0x10
    lwz r3, 0x17c(r31)
    addi r7, r1, 0x8
    sth r5, 0xa(r1)
    lbz r5, 0x143(r4)
    li r4, 0x0
    sth r0, 0xc(r1)
    bl fn_800796A4
    cmpwi r28, 0x2
    beq L_00000C1C
    bge L_00000BD4
    cmpwi r28, 0x0
    beq L_00000C1C
    bge L_00000BE0
    b L_00000C1C
    L_00000BD4:
    cmpwi r28, 0x4
    bge L_00000C1C
    b L_00000C00
    L_00000BE0:
    lis r3, lbl_11_rodata_348@ha
    mr r4, r30
    addi r5, r3, lbl_11_rodata_348@l
    li r3, 0x0
    lfs f1, 0x0(r5)
    li r5, 0x0
    bl fn_80042068
    b L_00000C30
    L_00000C00:
    lis r3, lbl_11_rodata_348@ha
    mr r4, r30
    addi r5, r3, lbl_11_rodata_348@l
    li r3, 0x0
    lfs f1, 0x0(r5)
    bl fn_80042DE4
    b L_00000C30
    L_00000C1C:
    lis r5, lbl_11_rodata_348@ha
    mr r4, r3
    lfs f1, lbl_11_rodata_348@l(r5)
    li r3, 0x0
    bl fn_80040EFC
    L_00000C30:
    li r3, 0x1
    bl fn_8003E828
    li r3, 0x1
    bl fn_8003E878
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    b L_00000D30
    L_00000C50:
    li r3, 0x0
    bl fn_11_31198
    bl fn_800B4028
    bl fn_8010C758
    bl fn_80114454
    li r3, 0x0
    bl fn_8007323C
    li r3, 0x1
    bl fn_8007323C
    bl fn_80096ECC
    li r3, 0x7
    li r4, 0x0
    bl fn_8008FD50
    li r3, 0x3
    li r4, 0x1
    bl fn_80177900
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmpwi r0, 0xb
    bge L_00000CB8
    cmpwi r0, 0x9
    bge L_00000CB0
    b L_00000CB8
    L_00000CB0:
    li r0, 0x1
    stb r0, 0x154(r3)
    L_00000CB8:
    li r3, 0x4
    bl fn_8001D398
    li r3, 0x5
    bl fn_8001D398
    li r3, 0x2
    li r0, 0x0
    stw r3, 0x34(r29)
    stw r0, 0x38(r29)
    b L_00000D30
    lwz r0, 0x38(r29)
    cmpwi r0, 0x1
    beq L_00000D1C
    bge L_00000D30
    cmpwi r0, 0x0
    bge L_00000CF8
    b L_00000D30
    L_00000CF8:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lhz r0, 0x14a(r3)
    ori r0, r0, 0x400
    sth r0, 0x14a(r3)
    bl fn_801143CC
    lwz r3, 0x38(r29)
    addi r0, r3, 0x1
    stw r0, 0x38(r29)
    L_00000D1C:
    bl fn_8011442C
    cmpwi r3, 0x0
    bne L_00000D30
    li r3, 0x7
    bl fn_8001D398
    L_00000D30:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

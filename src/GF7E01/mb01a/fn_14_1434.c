#include "types.h"

extern void fn_80091E9C();
extern void fn_800940CC();
extern void fn_80094654();
extern void fn_80094B80();
extern void fn_80094D18();
extern void fn_800C25B8();
extern void fn_800FCD0C();
extern u8 jumptable_14_data_3D0[];
extern u8 jumptable_14_data_3EC[];
extern u8 lbl_14_data_17C[];
extern u8 lbl_14_data_C8[];
extern u8 lbl_14_rodata_10C[];
extern u8 lbl_14_rodata_110[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B0[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_14_rodata_C0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_80385418[];
extern u8 lbl_80385B00[];

asm void fn_14_1434(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r27, 0x1c(r1)
    mr r28, r3
    li r29, 0x0
    lwz r30, 0x10(r3)
    lbz r0, 0x110(r30)
    cmplwi r0, 0x3
    beq L_000014FC
    lis r3, lbl_14_rodata_B8@ha
    addi r31, r28, 0xd0
    lfs f1, lbl_14_rodata_B8@l(r3)
    li r27, 0x0
    mr r3, r31
    bl fn_80094654
    lis r3, lbl_80385B00@ha
    lfs f1, 0xcc(r28)
    lfs f0, lbl_80385B00@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xcc(r28)
    lwz r5, 0xc8(r28)
    lha r3, 0x2(r5)
    extsh. r0, r3
    blt L_000014DC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r4, lbl_14_rodata_C0@ha
    lfd f1, lbl_14_rodata_C0@l(r4)
    stw r0, 0x8(r1)
    lfs f2, 0xcc(r28)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_000014DC
    addi r0, r5, 0x4
    li r27, 0x1
    stw r0, 0xc8(r28)
    L_000014DC:
    cmplwi r27, 0x0
    beq L_000014F4
    lwz r4, 0xc8(r28)
    mr r3, r31
    lha r4, 0x0(r4)
    bl fn_80094D18
    L_000014F4:
    li r0, 0x0
    stb r0, 0xc6(r28)
    L_000014FC:
    lbz r0, 0xf9(r30)
    cmplwi r0, 0x0
    beq L_000015B0
    lbz r6, 0xf8(r30)
    lis r3, lbl_14_rodata_A8@ha
    addi r5, r3, lbl_14_rodata_A8@l
    lis r4, lbl_14_data_C8@ha
    sth r6, 0xc4(r28)
    li r0, 0x1
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_10C@ha
    stb r0, 0xc6(r28)
    mulli r5, r6, 0xc
    addi r4, r4, lbl_14_data_C8@l
    lfs f1, lbl_14_rodata_10C@l(r3)
    stfs f0, 0xcc(r28)
    addi r3, r28, 0xd0
    add r4, r4, r5
    lbz r0, 0xc7(r28)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0xc8(r28)
    lwz r4, 0xc8(r28)
    lha r4, 0x0(r4)
    bl fn_80094B80
    li r0, 0x0
    lis r3, lbl_14_data_17C@ha
    stb r0, 0xf9(r30)
    addi r3, r3, lbl_14_data_17C@l
    li r29, 0x1
    lbz r0, 0xf8(r30)
    slwi r0, r0, 1
    lhax r3, r3, r0
    extsh. r0, r3
    blt L_00001620
    lis r5, lbl_14_rodata_B8@ha
    lis r4, lbl_14_rodata_A8@ha
    lfs f1, lbl_14_rodata_B8@l(r5)
    li r5, 0x0
    lfs f2, lbl_14_rodata_A8@l(r4)
    li r4, 0x0
    li r6, 0x0
    bl fn_80091E9C
    stw r3, 0x138(r30)
    b L_00001620
    L_000015B0:
    lha r5, 0xc4(r28)
    extsh. r0, r5
    beq L_00001620
    lbz r0, 0xf0(r28)
    extsb. r0, r0
    beq L_00001620
    sth r5, 0xc4(r28)
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x1
    lfs f0, lbl_14_rodata_A8@l(r3)
    stb r0, 0xc6(r28)
    lis r4, lbl_14_data_C8@ha
    lis r3, lbl_14_rodata_10C@ha
    stfs f0, 0xcc(r28)
    mulli r5, r5, 0xc
    addi r4, r4, lbl_14_data_C8@l
    lfs f1, lbl_14_rodata_10C@l(r3)
    lbz r0, 0xc7(r28)
    addi r3, r28, 0xd0
    add r4, r4, r5
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0xc8(r28)
    lwz r4, 0xc8(r28)
    lha r4, 0x0(r4)
    bl fn_80094B80
    li r0, 0x0
    stb r0, 0xfa(r30)
    L_00001620:
    lis r4, lbl_80385418+0x10@ha
    addi r3, r28, 0xf4
    addi r5, r4, lbl_80385418+0x10@l
    addi r4, r28, 0xd0
    bl fn_800940CC
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_000019BC
    lbz r0, 0x177(r3)
    clrlwi. r0, r0, 31
    bne L_000019BC
    cmplwi r29, 0x0
    beq L_0000166C
    li r0, 0x1
    stb r0, 0x246(r28)
    stb r0, 0x245(r28)
    stb r0, 0x244(r28)
    L_0000166C:
    lha r0, 0xc4(r28)
    lfs f31, 0xcc(r28)
    cmplwi r0, 0xe
    bgt L_000019BC
    lis r3, jumptable_14_data_3EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_14_data_3EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x248(r28)
    cmplwi r0, 0x0
    bne L_000016E8
    li r3, 0x1
    bl fn_800FCD0C
    li r3, 0x14
    bl fn_800C25B8
    lis r3, lbl_802A2D20@ha
    addi r3, r3, lbl_802A2D20@l
    lbz r0, 0x35(r3)
    cmplwi r0, 0x0
    bne L_000016E8
    li r3, 0x41
    bl fn_800C25B8
    li r3, 0x42
    bl fn_800C25B8
    L_000016E8:
    lwz r3, 0x248(r28)
    addi r0, r3, 0x1
    stw r0, 0x248(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x24c(r28)
    cmplwi r0, 0x0
    beq L_00001728
    clrlwi. r0, r0, 31
    beq L_00001728
    li r3, 0x59
    bl fn_800C25B8
    L_00001728:
    lwz r0, 0x24c(r28)
    clrlwi r0, r0, 30
    cmplwi r0, 0x2
    bne L_00001740
    li r3, 0x44
    bl fn_800C25B8
    L_00001740:
    lwz r3, 0x24c(r28)
    addi r0, r3, 0x1
    stw r0, 0x24c(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    lis r3, 0xaaab
    stb r0, 0x244(r28)
    subi r0, r3, 0x5555
    lwz r3, 0x250(r28)
    mulhwu r0, r0, r3
    srwi r0, r0, 1
    mulli r0, r0, 0x3
    subf r0, r0, r3
    cmplwi r0, 0x2
    beq L_00001794
    li r3, 0x47
    bl fn_800C25B8
    b L_0000179C
    L_00001794:
    li r3, 0x10
    bl fn_800C25B8
    L_0000179C:
    lwz r3, 0x250(r28)
    addi r0, r3, 0x1
    stw r0, 0x250(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    li r3, 0x49
    stb r0, 0x244(r28)
    bl fn_800C25B8
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_00001814
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x254(r28)
    cmplwi r0, 0x0
    bne L_00001814
    lis r3, lbl_14_rodata_110@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_14_rodata_110@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000180C
    li r3, 0x22
    bl fn_800C25B8
    b L_00001814
    L_0000180C:
    li r3, 0x5b
    bl fn_800C25B8
    L_00001814:
    lbz r0, 0x245(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    lis r3, lbl_14_rodata_B0@ha
    lfs f0, lbl_14_rodata_B0@l(r3)
    fcmpo cr0, f31, f0
    ble L_000019BC
    li r0, 0x0
    stb r0, 0x245(r28)
    lwz r0, 0x254(r28)
    cmplwi r0, 0x0
    bne L_0000184C
    li r3, 0x48
    bl fn_800C25B8
    L_0000184C:
    lwz r3, 0x254(r28)
    addi r0, r3, 0x1
    stw r0, 0x254(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x258(r28)
    clrlwi r0, r0, 29
    cmpwi r0, 0x4
    beq L_0000189C
    bge L_000018A4
    cmpwi r0, 0x0
    beq L_00001890
    b L_000018A4
    L_00001890:
    li r3, 0x58
    bl fn_800C25B8
    b L_000018A4
    L_0000189C:
    li r3, 0x5a
    bl fn_800C25B8
    L_000018A4:
    lwz r3, 0x258(r28)
    addi r0, r3, 0x1
    stw r0, 0x258(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x25c(r28)
    clrlwi r0, r0, 29
    cmpwi r0, 0x5
    beq L_000018F4
    bge L_000018FC
    cmpwi r0, 0x1
    beq L_000018E8
    b L_000018FC
    L_000018E8:
    li r3, 0x57
    bl fn_800C25B8
    b L_000018FC
    L_000018F4:
    li r3, 0x12
    bl fn_800C25B8
    L_000018FC:
    lwz r3, 0x25c(r28)
    addi r0, r3, 0x1
    stw r0, 0x25c(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x260(r28)
    clrlwi r0, r0, 30
    cmplwi r0, 0x3
    bne L_00001938
    li r3, 0x43
    bl fn_800C25B8
    L_00001938:
    lwz r3, 0x260(r28)
    addi r0, r3, 0x1
    stw r0, 0x260(r28)
    b L_000019BC
    lbz r0, 0x244(r28)
    cmplwi r0, 0x0
    beq L_000019BC
    li r0, 0x0
    stb r0, 0x244(r28)
    lwz r0, 0x264(r28)
    clrlwi r0, r0, 29
    cmplwi r0, 0x6
    bgt L_000019B0
    lis r3, jumptable_14_data_3D0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_14_data_3D0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x5c
    bl fn_800C25B8
    b L_000019B0
    li r3, 0x58
    bl fn_800C25B8
    b L_000019B0
    li r3, 0x45
    bl fn_800C25B8
    b L_000019B0
    li r3, 0x12
    bl fn_800C25B8
    L_000019B0:
    lwz r3, 0x264(r28)
    addi r0, r3, 0x1
    stw r0, 0x264(r28)
    L_000019BC:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r27, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

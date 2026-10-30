#include "types.h"

extern void fn_15_AE8();
extern void fn_800C25B8();
extern void fn_800FCC9C();
extern void fn_800FCD0C();
extern u8 lbl_15_rodata_C8[];
extern u8 lbl_15_rodata_CC[];
extern u8 lbl_15_rodata_D0[];
extern u8 lbl_15_rodata_D4[];
extern u8 lbl_15_rodata_D8[];
extern u8 lbl_15_rodata_E0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_80385B08[];

asm void fn_15_474(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lbz r0, 0x12b(r3)
    cmplwi r0, 0x0
    bne L_000004A8
    lis r3, lbl_80385B08@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x134(r31)
    L_000004A8:
    lwz r4, 0xc8(r31)
    lwz r0, 0xcc(r31)
    lwz r3, 0x0(r4)
    cmplw r3, r0
    bne L_00000530
    lfs f0, 0x2b4(r4)
    li r0, 0x1
    stfs f0, 0xd0(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x2b8(r3)
    stfs f0, 0xd4(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x2bc(r3)
    stfs f0, 0xd8(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x80(r3)
    stfs f0, 0xdc(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x84(r3)
    stfs f0, 0xe0(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x88(r3)
    stfs f0, 0xe4(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x2cc(r3)
    stfs f0, 0xe8(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x2d0(r3)
    stfs f0, 0xec(r31)
    lwz r3, 0xc8(r31)
    lfs f0, 0x2d4(r3)
    stfs f0, 0xf0(r31)
    stb r0, 0xf5(r31)
    b L_00000538
    L_00000530:
    li r0, 0x0
    stb r0, 0xf5(r31)
    L_00000538:
    lbz r0, 0xf5(r31)
    cmplwi r0, 0x0
    beq L_000005A8
    lwz r3, 0xc8(r31)
    lbz r0, 0x2ec(r3)
    cmplwi r0, 0x0
    beq L_0000055C
    li r0, 0x1
    stb r0, 0x150(r31)
    L_0000055C:
    lwz r4, 0x174(r31)
    cmpwi r4, 0x0
    bne L_00000590
    lwz r3, 0xc8(r31)
    lbz r0, 0x2ec(r3)
    cmplwi r0, 0x2
    blt L_000005A8
    li r0, 0x1
    stb r0, 0x14f(r31)
    lwz r3, 0x174(r31)
    addi r0, r3, 0x1
    stw r0, 0x174(r31)
    b L_000005A8
    L_00000590:
    lwz r3, 0xc8(r31)
    lbz r0, 0x2ec(r3)
    cmplwi r0, 0x0
    bne L_000005A8
    subi r0, r4, 0x1
    stw r0, 0x174(r31)
    L_000005A8:
    mr r3, r31
    bl fn_15_AE8
    lfs f1, 0x10c(r31)
    lis r3, lbl_802A2B60@ha
    lfs f0, 0x118(r31)
    addi r3, r3, lbl_802A2B60@l
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x110(r31)
    lfs f0, 0x11c(r31)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x114(r31)
    lfs f0, 0x120(r31)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_00000A74
    lbz r0, 0x177(r3)
    clrlwi. r0, r0, 31
    bne L_00000A74
    lbz r0, 0x12b(r31)
    cmplwi r0, 0x0
    bne L_00000A74
    lbz r0, 0x144(r31)
    cmplwi r0, 0x0
    beq L_00000628
    li r3, 0x4a
    bl fn_800C25B8
    li r0, 0x0
    stb r0, 0x144(r31)
    L_00000628:
    lbz r0, 0x145(r31)
    cmplwi r0, 0x0
    beq L_0000064C
    li r3, 0x40
    bl fn_800C25B8
    li r3, 0xa7
    bl fn_800C25B8
    li r0, 0x0
    stb r0, 0x145(r31)
    L_0000064C:
    lbz r0, 0x146(r31)
    cmplwi r0, 0x0
    beq L_000006C8
    lwz r3, 0x154(r31)
    addi r0, r3, 0x1
    stw r0, 0x154(r31)
    lwz r4, 0x154(r31)
    cmplwi r4, 0x2
    beq L_000006C0
    lis r3, 0xaaab
    subi r0, r3, 0x5555
    mulhwu r0, r0, r4
    srwi r0, r0, 1
    mulli r0, r0, 0x3
    subf r0, r0, r4
    cmpwi r0, 0x1
    beq L_000006C0
    bge L_000006A0
    cmpwi r0, 0x0
    bge L_000006AC
    b L_000006C0
    L_000006A0:
    cmpwi r0, 0x3
    bge L_000006C0
    b L_000006B8
    L_000006AC:
    li r3, 0x4b
    bl fn_800C25B8
    b L_000006C0
    L_000006B8:
    li r3, 0x4c
    bl fn_800C25B8
    L_000006C0:
    li r0, 0x0
    stb r0, 0x146(r31)
    L_000006C8:
    lbz r0, 0x147(r31)
    cmplwi r0, 0x0
    beq L_00000740
    lwz r3, 0x158(r31)
    addi r0, r3, 0x1
    stw r0, 0x158(r31)
    lbz r0, 0x124(r31)
    cmplwi r0, 0xa
    blt L_000006F8
    li r3, 0x56
    bl fn_800C25B8
    b L_00000738
    L_000006F8:
    lwz r0, 0x158(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq L_00000738
    bge L_00000718
    cmpwi r0, 0x0
    bge L_00000724
    b L_00000738
    L_00000718:
    cmpwi r0, 0x3
    bge L_00000738
    b L_00000730
    L_00000724:
    li r3, 0x60
    bl fn_800C25B8
    b L_00000738
    L_00000730:
    li r3, 0x5f
    bl fn_800C25B8
    L_00000738:
    li r0, 0x0
    stb r0, 0x147(r31)
    L_00000740:
    lbz r0, 0x148(r31)
    cmplwi r0, 0x0
    beq L_000007D4
    lbz r0, 0x131(r31)
    cmpwi r0, 0x6
    beq L_00000780
    bge L_00000768
    cmpwi r0, 0x2
    beq L_00000774
    b L_000007CC
    L_00000768:
    cmpwi r0, 0x8
    beq L_000007A4
    b L_000007CC
    L_00000774:
    li r3, 0x4f
    bl fn_800C25B8
    b L_000007CC
    L_00000780:
    lis r3, lbl_15_rodata_C8@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_15_rodata_C8@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000007CC
    li r3, 0x54
    bl fn_800C25B8
    b L_000007CC
    L_000007A4:
    lis r3, lbl_15_rodata_CC@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_15_rodata_CC@l(r3)
    fcmpo cr0, f1, f0
    bge L_000007C4
    li r3, 0x21
    bl fn_800C25B8
    b L_000007CC
    L_000007C4:
    li r3, 0x51
    bl fn_800C25B8
    L_000007CC:
    li r0, 0x0
    stb r0, 0x148(r31)
    L_000007D4:
    lbz r0, 0x149(r31)
    cmplwi r0, 0x0
    beq L_00000810
    lwz r3, 0x15c(r31)
    addi r0, r3, 0x1
    stw r0, 0x15c(r31)
    lwz r0, 0x15c(r31)
    cmplwi r0, 0x1
    bne L_00000808
    li r3, 0x52
    bl fn_800C25B8
    li r3, 0xa2
    bl fn_800C25B8
    L_00000808:
    li r0, 0x0
    stb r0, 0x149(r31)
    L_00000810:
    lbz r0, 0x14a(r31)
    cmplwi r0, 0x0
    beq L_00000880
    lwz r3, 0x160(r31)
    addi r0, r3, 0x1
    stw r0, 0x160(r31)
    lwz r0, 0x160(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq L_00000870
    bge L_0000084C
    cmpwi r0, 0x0
    beq L_00000858
    bge L_00000864
    b L_00000878
    L_0000084C:
    cmpwi r0, 0x4
    bge L_00000878
    b L_00000864
    L_00000858:
    li r3, 0xa6
    bl fn_800C25B8
    b L_00000878
    L_00000864:
    li r3, 0xa4
    bl fn_800C25B8
    b L_00000878
    L_00000870:
    li r3, 0xa3
    bl fn_800C25B8
    L_00000878:
    li r0, 0x0
    stb r0, 0x14a(r31)
    L_00000880:
    lbz r0, 0x14b(r31)
    cmplwi r0, 0x0
    beq L_000008D0
    lwz r3, 0x164(r31)
    addi r0, r3, 0x1
    stw r0, 0x164(r31)
    lwz r0, 0x164(r31)
    cmpwi r0, 0x2
    beq L_000008C0
    bge L_000008C8
    cmpwi r0, 0x1
    bge L_000008B4
    b L_000008C8
    L_000008B4:
    li r3, 0x5d
    bl fn_800C25B8
    b L_000008C8
    L_000008C0:
    li r3, 0xa1
    bl fn_800C25B8
    L_000008C8:
    li r0, 0x0
    stb r0, 0x14b(r31)
    L_000008D0:
    lbz r0, 0x14c(r31)
    cmplwi r0, 0x0
    beq L_00000904
    lwz r3, 0x168(r31)
    addi r0, r3, 0x1
    stw r0, 0x168(r31)
    lwz r0, 0x168(r31)
    cmplwi r0, 0x1
    bne L_000008FC
    li r3, 0x53
    bl fn_800C25B8
    L_000008FC:
    li r0, 0x0
    stb r0, 0x14c(r31)
    L_00000904:
    lbz r0, 0x14d(r31)
    cmplwi r0, 0x0
    beq L_000009A0
    lwz r3, 0x16c(r31)
    addi r0, r3, 0x1
    stw r0, 0x16c(r31)
    lwz r0, 0x16c(r31)
    cmpwi r0, 0x2
    beq L_00000998
    bge L_00000938
    cmpwi r0, 0x1
    bge L_00000944
    b L_00000998
    L_00000938:
    cmpwi r0, 0x4
    bge L_00000998
    b L_00000950
    L_00000944:
    li r3, 0x50
    bl fn_800C25B8
    b L_00000998
    L_00000950:
    lis r3, lbl_15_rodata_D0@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_15_rodata_D0@l(r3)
    fcmpo cr0, f1, f0
    bge L_00000990
    lbz r0, 0x150(r31)
    cmplwi r0, 0x0
    beq L_0000097C
    li r3, 0x22
    bl fn_800C25B8
    b L_00000998
    L_0000097C:
    li r3, 0x23
    bl fn_800C25B8
    li r3, 0x24
    bl fn_800C25B8
    b L_00000998
    L_00000990:
    li r3, 0x4e
    bl fn_800C25B8
    L_00000998:
    li r0, 0x0
    stb r0, 0x14d(r31)
    L_000009A0:
    lbz r0, 0x170(r31)
    cmpwi r0, 0x1
    beq L_000009EC
    bge L_00000A18
    cmpwi r0, 0x0
    bge L_000009BC
    b L_00000A18
    L_000009BC:
    lis r3, lbl_15_rodata_D4@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_15_rodata_D4@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00000A18
    li r3, 0x45
    bl fn_800C25B8
    lbz r3, 0x170(r31)
    addi r0, r3, 0x1
    stb r0, 0x170(r31)
    b L_00000A18
    L_000009EC:
    lis r3, lbl_15_rodata_D8@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_15_rodata_D8@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00000A18
    li r3, 0x44
    bl fn_800C25B8
    lbz r3, 0x170(r31)
    addi r0, r3, 0x1
    stb r0, 0x170(r31)
    L_00000A18:
    lbz r0, 0x14f(r31)
    cmplwi r0, 0x0
    beq L_00000A74
    lbz r3, 0x171(r31)
    addi r0, r3, 0x1
    stb r0, 0x171(r31)
    lbz r0, 0x171(r31)
    cmpwi r0, 0x2
    beq L_00000A6C
    bge L_00000A4C
    cmpwi r0, 0x1
    bge L_00000A58
    b L_00000A6C
    L_00000A4C:
    cmpwi r0, 0x4
    bge L_00000A6C
    b L_00000A64
    L_00000A58:
    li r3, 0xe
    bl fn_800C25B8
    b L_00000A6C
    L_00000A64:
    li r3, 0x4d
    bl fn_800C25B8
    L_00000A6C:
    li r0, 0x0
    stb r0, 0x14f(r31)
    L_00000A74:
    lbz r0, 0x138(r31)
    cmplwi r0, 0x0
    beq L_00000ACC
    li r3, 0x1
    bl fn_800FCD0C
    lwz r4, 0x13c(r31)
    lis r3, 0x4330
    lwz r0, 0x140(r31)
    lis r5, lbl_15_rodata_E0@ha
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_15_rodata_E0@l(r5)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_800FCC9C
    L_00000ACC:
    li r0, 0x0
    stw r0, 0x13c(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

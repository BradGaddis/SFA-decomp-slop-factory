#include "types.h"

extern M2C_UNK lbl_6_bss_0;
extern M2C_UNK lbl_6_data_0;
extern M2C_UNK lbl_6_rodata_510;
extern M2C_UNK lbl_6_rodata_73C;
extern M2C_UNK lbl_6_rodata_744;
extern M2C_UNK lbl_6_rodata_74C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;
extern void fn_800A1160(void);
extern void fn_800A70E4(void);
extern void fn_800A70F4(void);
extern void fn_800A7134(void);
extern void fn_800A8278(void);
extern void fn_800A8774(void);
extern void fn_800A8D94(void);
extern void fn_800A8DA8(void);
extern void fn_800A8DF0(void);
extern void fn_800A8E04(void);
extern void fn_800A8E6C(void);
extern void fn_800A8E98(void);
extern void fn_801F7320(void);

asm void fn_6_A540(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r27, 0x1c(r1)
    lis r5, lbl_6_bss_0@ha
    lis r4, lbl_6_data_0@ha
    addi r29, r5, lbl_6_bss_0@l
    fmr f31, f1
    lbz r0, 0x424(r29)
    mr r31, r3
    addi r30, r4, lbl_6_data_0@l
    extsb. r0, r0
    bne L_0000A590
    lis r3, lbl_6_rodata_73C@ha
    li r0, 0x1
    addi r3, r3, lbl_6_rodata_73C@l
    stb r0, 0x424(r29)
    stw r3, 0x420(r29)
    L_0000A590:
    lis r3, lbl_6_rodata_510@ha
    fmr f4, f31
    lfs f1, lbl_6_rodata_510@l(r3)
    mulli r0, r31, 0xc
    addi r27, r30, 0x5dc
    fmr f2, f1
    fmr f3, f1
    add r27, r27, r0
    bl fn_800A8E04
    lis r3, lbl_6_rodata_510@ha
    fmr f4, f31
    lfs f1, lbl_6_rodata_510@l(r3)
    fmr f2, f1
    fmr f3, f1
    bl fn_800A7134
    lis r3, lbl_6_rodata_510@ha
    lfs f1, lbl_6_rodata_510@l(r3)
    fmr f2, f1
    bl fn_800A70F4
    li r3, 0x0
    bl fn_800A70E4
    lis r4, lbl_6_rodata_744@ha
    addi r3, r1, 0x8
    addi r4, r4, lbl_6_rodata_744@l
    addi r5, r31, 0x1
    crxor 1, 1, 1
    bl fn_801F7320
    li r3, 0x0
    li r4, 0x34
    bl fn_800A8E6C
    lis r3, lbl_802A2D0C@ha
    addi r31, r3, lbl_802A2D0C@l
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A620
    b L_0000A638
    L_0000A620:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A64C
    L_0000A638:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A64C:
    lbz r5, 0x6(r31)
    addi r4, r1, 0x8
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    mr r4, r3
    li r3, 0x280
    li r5, 0x3
    bl fn_800A8278
    li r3, 0x0
    bl fn_800A8DA8
    lis r3, lbl_6_rodata_510@ha
    lfs f1, lbl_6_rodata_510@l(r3)
    fmr f2, f1
    bl fn_800A8DF0
    lwz r3, 0x260(r29)
    lbz r4, 0x50(r3)
    cmpwi r4, 0x41
    beq L_0000A6B8
    bge L_0000AC0C
    cmpwi r4, 0x40
    bge L_0000A73C
    b L_0000AC0C
    L_0000A6B8:
    li r3, 0x1c
    li r4, 0x13b
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A6D4
    b L_0000A6EC
    L_0000A6D4:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A700
    L_0000A6EC:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A700:
    lbz r5, 0x6(r31)
    lis r3, lbl_6_rodata_74C@ha
    lwz r6, 0x260(r29)
    addi r4, r3, lbl_6_rodata_74C@l
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000A73C:
    lbz r0, 0xff(r3)
    extsb r0, r0
    cmpwi r0, 0x2
    beq L_0000AA20
    bge L_0000A760
    cmpwi r0, 0x0
    beq L_0000A770
    bge L_0000A814
    b L_0000AC8C
    L_0000A760:
    cmpwi r0, 0x4
    beq L_0000AB68
    bge L_0000AC8C
    b L_0000AAC4
    L_0000A770:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lis r3, lbl_802995E0@ha
    addi r5, r30, 0x65c
    addi r4, r3, lbl_802995E0@l
    li r3, 0x1c
    lbz r0, 0x8(r4)
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A7B0
    b L_0000A7C8
    L_0000A7B0:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A7DC
    L_0000A7C8:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A7DC:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000A814:
    lis r3, lbl_802995E0@ha
    addi r3, r3, lbl_802995E0@l
    lbz r0, 0x8(r3)
    extsb r0, r0
    cmpwi r0, 0x1
    beq L_0000A8E4
    bge L_0000A83C
    cmpwi r0, 0x0
    bge L_0000A848
    b L_0000AC8C
    L_0000A83C:
    cmpwi r0, 0x3
    bge L_0000AC8C
    b L_0000A980
    L_0000A848:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lbz r0, 0xd(r3)
    addi r5, r30, 0x668
    li r3, 0x1c
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A880
    b L_0000A898
    L_0000A880:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A8AC
    L_0000A898:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A8AC:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000A8E4:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lbz r0, 0xe(r3)
    addi r5, r30, 0x67c
    li r3, 0x1c
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A91C
    b L_0000A934
    L_0000A91C:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A948
    L_0000A934:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A948:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000A980:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lbz r5, 0xf(r3)
    addi r3, r1, 0x8
    lwz r4, 0x420(r29)
    extsb r5, r5
    crxor 1, 1, 1
    bl fn_801F7320
    li r3, 0x1c
    li r4, 0x13b
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000A9BC
    b L_0000A9D4
    L_0000A9BC:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000A9E8
    L_0000A9D4:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000A9E8:
    lbz r5, 0x6(r31)
    addi r4, r1, 0x8
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000AA20:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lis r3, lbl_802995E0@ha
    addi r5, r30, 0x698
    addi r4, r3, lbl_802995E0@l
    li r3, 0x1c
    lbz r0, 0xa(r4)
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000AA60
    b L_0000AA78
    L_0000AA60:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000AA8C
    L_0000AA78:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000AA8C:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000AAC4:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lis r3, lbl_802995E0@ha
    addi r5, r30, 0x690
    addi r4, r3, lbl_802995E0@l
    li r3, 0x1c
    lbz r0, 0xb(r4)
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000AB04
    b L_0000AB1C
    L_0000AB04:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000AB30
    L_0000AB1C:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000AB30:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000AB68:
    cmplwi r4, 0x40
    bne L_0000AC8C
    lis r3, lbl_802995E0@ha
    addi r5, r30, 0x688
    addi r4, r3, lbl_802995E0@l
    li r3, 0x1c
    lbz r0, 0xc(r4)
    li r4, 0x13b
    extsb r0, r0
    slwi r0, r0, 2
    lwzx r30, r5, r0
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000ABA8
    b L_0000ABC0
    L_0000ABA8:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x27
    bl fn_800A8DA8
    b L_0000ABD4
    L_0000ABC0:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x18
    bl fn_800A8DA8
    L_0000ABD4:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    b L_0000AC8C
    L_0000AC0C:
    lwz r30, 0x8(r27)
    li r3, 0x1c
    li r4, 0x13b
    bl fn_800A8E6C
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    beq L_0000AC2C
    b L_0000AC44
    L_0000AC2C:
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x29
    bl fn_800A8DA8
    b L_0000AC58
    L_0000AC44:
    li r3, -0x2
    li r4, 0x0
    bl fn_800A8D94
    li r3, 0x1a
    bl fn_800A8DA8
    L_0000AC58:
    lbz r5, 0x6(r31)
    mr r4, r30
    lwz r6, 0x260(r29)
    subfic r3, r5, 0x1
    subi r0, r5, 0x1
    or r0, r3, r0
    lwz r3, 0x4c(r6)
    srwi r5, r0, 31
    bl fn_800A8E98
    li r4, 0x3
    bl fn_800A8774
    li r3, 0x0
    bl fn_800A8DA8
    L_0000AC8C:
    lbz r0, 0x0(r27)
    cmpwi r0, 0x1
    beq L_0000ACC0
    bge L_0000ACA8
    cmpwi r0, 0x0
    bge L_0000ACB4
    b L_0000ACD4
    L_0000ACA8:
    cmpwi r0, 0x3
    bge L_0000ACD4
    b L_0000ACCC
    L_0000ACB4:
    lis r3, 0x1002
    addi r28, r3, 0x76
    b L_0000ACD4
    L_0000ACC0:
    lis r3, 0x1002
    addi r28, r3, 0x57
    b L_0000ACD4
    L_0000ACCC:
    lis r3, 0x1002
    addi r28, r3, 0x56
    L_0000ACD4:
    fmr f1, f31
    mr r3, r28
    li r4, 0x8c
    li r5, 0xf3
    bl fn_800A1160
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r27, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
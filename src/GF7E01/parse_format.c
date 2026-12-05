#include "types.h"

extern u8 jumptable_80298C98[];
extern u8 jumptable_80298D78[];
extern u8 lbl_80298858[];
extern void __va_arg(void);

asm void parse_format_801F8FFC(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r7, 0x0
    lbz r6, 0x1(r3)
    stw r0, 0x34(r1)
    li r0, 0x1
    extsb r6, r6
    stw r31, 0x2c(r1)
    cmpwi r6, 0x25
    addi r31, r3, 0x1
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    mr r29, r4
    stb r7, 0x9(r1)
    stb r0, 0x8(r1)
    stb r7, 0xa(r1)
    stb r7, 0xb(r1)
    stb r7, 0xc(r1)
    stw r7, 0x10(r1)
    stw r7, 0x14(r1)
    bne L_801F9078
    stb r6, 0xd(r1)
    addi r3, r31, 0x1
    lwz r4, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r4, 0x0(r30)
    stw r0, 0x4(r30)
    stw r7, 0x8(r30)
    stw r7, 0xc(r30)
    b L_801F94E4
    L_801F9078:
    subi r0, r6, 0x20
    li r4, 0x1
    cmplwi r0, 0x10
    bgt L_801F90F4
    lis r3, jumptable_80298D78@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80298D78@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x0
    stb r0, 0x8(r1)
    b L_801F90F8
    li r0, 0x1
    stb r0, 0x9(r1)
    b L_801F90F8
    lbz r0, 0x9(r1)
    cmplwi r0, 0x1
    beq L_801F90F8
    li r0, 0x2
    stb r0, 0x9(r1)
    b L_801F90F8
    li r0, 0x1
    stb r0, 0xb(r1)
    b L_801F90F8
    lbz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq L_801F90F8
    li r0, 0x2
    stb r0, 0x8(r1)
    b L_801F90F8
    L_801F90F4:
    li r4, 0x0
    L_801F90F8:
    cmpwi r4, 0x0
    beq L_801F910C
    lbzu r6, 0x1(r31)
    extsb r6, r6
    b L_801F9078
    L_801F910C:
    cmpwi r6, 0x2a
    bne L_801F914C
    mr r3, r29
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    stw r0, 0x10(r1)
    bge L_801F9140
    neg r0, r0
    li r3, 0x0
    stb r3, 0x8(r1)
    stw r0, 0x10(r1)
    L_801F9140:
    lbzu r6, 0x1(r31)
    extsb r6, r6
    b L_801F9184
    L_801F914C:
    lis r3, lbl_80298858@ha
    addi r3, r3, lbl_80298858@l
    b L_801F9174
    L_801F9158:
    lwz r0, 0x10(r1)
    mulli r0, r0, 0xa
    add r4, r6, r0
    lbzu r6, 0x1(r31)
    subi r0, r4, 0x30
    stw r0, 0x10(r1)
    extsb r6, r6
    L_801F9174:
    clrlwi r0, r6, 24
    lbzx r0, r3, r0
    rlwinm. r0, r0, 0, 27, 27
    bne L_801F9158
    L_801F9184:
    lwz r5, 0x10(r1)
    cmpwi r5, 0x1fd
    ble L_801F91BC
    li r0, 0xff
    lwz r4, 0x8(r1)
    stb r0, 0xd(r1)
    addi r3, r31, 0x1
    lwz r0, 0x14(r1)
    stw r4, 0x0(r30)
    lwz r4, 0xc(r1)
    stw r4, 0x4(r30)
    stw r5, 0x8(r30)
    stw r0, 0xc(r30)
    b L_801F94E4
    L_801F91BC:
    cmpwi r6, 0x2e
    bne L_801F9244
    lbzu r6, 0x1(r31)
    li r0, 0x1
    stb r0, 0xa(r1)
    extsb r6, r6
    cmpwi r6, 0x2a
    bne L_801F920C
    mr r3, r29
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    stw r0, 0x14(r1)
    bge L_801F9200
    li r0, 0x0
    stb r0, 0xa(r1)
    L_801F9200:
    lbzu r6, 0x1(r31)
    extsb r6, r6
    b L_801F9244
    L_801F920C:
    lis r3, lbl_80298858@ha
    addi r3, r3, lbl_80298858@l
    b L_801F9234
    L_801F9218:
    lwz r0, 0x14(r1)
    mulli r0, r0, 0xa
    add r4, r6, r0
    lbzu r6, 0x1(r31)
    subi r0, r4, 0x30
    stw r0, 0x14(r1)
    extsb r6, r6
    L_801F9234:
    clrlwi r0, r6, 24
    lbzx r0, r3, r0
    rlwinm. r0, r0, 0, 27, 27
    bne L_801F9218
    L_801F9244:
    cmpwi r6, 0x68
    li r4, 0x1
    beq L_801F926C
    bge L_801F9260
    cmpwi r6, 0x4c
    beq L_801F92C0
    b L_801F92CC
    L_801F9260:
    cmpwi r6, 0x6c
    beq L_801F9294
    b L_801F92CC
    L_801F926C:
    lbz r0, 0x1(r31)
    li r3, 0x2
    stb r3, 0xc(r1)
    extsb r0, r0
    cmpwi r0, 0x68
    bne L_801F92D0
    stb r4, 0xc(r1)
    mr r6, r0
    addi r31, r31, 0x1
    b L_801F92D0
    L_801F9294:
    lbz r0, 0x1(r31)
    li r3, 0x3
    stb r3, 0xc(r1)
    extsb r3, r0
    cmpwi r3, 0x6c
    bne L_801F92D0
    li r0, 0x4
    mr r6, r3
    stb r0, 0xc(r1)
    addi r31, r31, 0x1
    b L_801F92D0
    L_801F92C0:
    li r0, 0x5
    stb r0, 0xc(r1)
    b L_801F92D0
    L_801F92CC:
    li r4, 0x0
    L_801F92D0:
    cmpwi r4, 0x0
    beq L_801F92E0
    lbzu r6, 0x1(r31)
    extsb r6, r6
    L_801F92E0:
    subi r0, r6, 0x41
    stb r6, 0xd(r1)
    cmplwi r0, 0x37
    bgt L_801F94B8
    lis r3, jumptable_80298C98@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80298C98@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0xc(r1)
    cmplwi r0, 0x5
    bne L_801F9320
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    L_801F9320:
    lbz r0, 0xa(r1)
    cmplwi r0, 0x0
    bne L_801F9338
    li r0, 0x1
    stw r0, 0x14(r1)
    b L_801F94C0
    L_801F9338:
    lbz r0, 0x8(r1)
    cmplwi r0, 0x2
    bne L_801F94C0
    li r0, 0x1
    stb r0, 0x8(r1)
    b L_801F94C0
    lbz r0, 0xc(r1)
    cmplwi r0, 0x2
    beq L_801F9364
    cmplwi r0, 0x4
    bne L_801F9370
    L_801F9364:
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    L_801F9370:
    lbz r0, 0xa(r1)
    cmplwi r0, 0x0
    bne L_801F94C0
    li r0, 0x6
    stw r0, 0x14(r1)
    b L_801F94C0
    lbz r0, 0xa(r1)
    cmplwi r0, 0x0
    bne L_801F939C
    li r0, 0xd
    stw r0, 0x14(r1)
    L_801F939C:
    lbz r0, 0xc(r1)
    cmplwi r0, 0x2
    beq L_801F93B8
    cmplwi r0, 0x4
    beq L_801F93B8
    cmplwi r0, 0x1
    bne L_801F94C0
    L_801F93B8:
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    bne L_801F93D8
    li r0, 0x1
    stw r0, 0x14(r1)
    L_801F93D8:
    lbz r0, 0xc(r1)
    cmplwi r0, 0x2
    beq L_801F93F4
    cmplwi r0, 0x4
    beq L_801F93F4
    cmplwi r0, 0x1
    bne L_801F9400
    L_801F93F4:
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    L_801F9400:
    lbz r0, 0xa(r1)
    cmplwi r0, 0x0
    bne L_801F94C0
    li r0, 0x6
    stw r0, 0x14(r1)
    b L_801F94C0
    li r5, 0x78
    li r4, 0x1
    li r3, 0x3
    li r0, 0x8
    stb r5, 0xd(r1)
    stb r4, 0xb(r1)
    stb r3, 0xc(r1)
    stw r0, 0x14(r1)
    b L_801F94C0
    lbz r3, 0xc(r1)
    cmplwi r3, 0x3
    bne L_801F9454
    li r0, 0x6
    stb r0, 0xc(r1)
    b L_801F94C0
    L_801F9454:
    lbz r0, 0xa(r1)
    cmplwi r0, 0x0
    bne L_801F9468
    cmplwi r3, 0x0
    beq L_801F94C0
    L_801F9468:
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    lbz r0, 0xc(r1)
    cmplwi r0, 0x3
    bne L_801F948C
    li r0, 0x6
    stb r0, 0xc(r1)
    b L_801F94C0
    L_801F948C:
    cmplwi r0, 0x0
    beq L_801F94C0
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    lbz r0, 0xc(r1)
    cmplwi r0, 0x5
    bne L_801F94C0
    li r0, 0xff
    stb r0, 0xd(r1)
    b L_801F94C0
    L_801F94B8:
    li r0, 0xff
    stb r0, 0xd(r1)
    L_801F94C0:
    lwz r4, 0x8(r1)
    addi r3, r31, 0x1
    lwz r0, 0xc(r1)
    stw r4, 0x0(r30)
    lwz r4, 0x10(r1)
    stw r0, 0x4(r30)
    lwz r0, 0x14(r1)
    stw r4, 0x8(r30)
    stw r0, 0xc(r30)
    L_801F94E4:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

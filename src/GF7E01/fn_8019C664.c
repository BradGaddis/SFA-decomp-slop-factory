#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_802169E8[];
extern u8 lbl_8034C550[];
extern void fn_8019DCD4(void);
extern void fn_8019DE54(void);
extern void fn_8019DF70(void);
extern void fn_8019E040(void);
extern void fn_8019E090(void);
extern void fn_8019E0D8(void);
extern void fn_8019E988(void);
extern void fn_801A4B38(void);
extern void fn_801A4B6C(void);
extern void fn_801A4B90(void);
extern void fn_801F7320(void);

asm void fn_8019C664(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r6, lbl_802169E8@ha
    stw r0, 0x64(r1)
    li r0, 0x1
    stmw r26, 0x48(r1)
    mr r29, r3
    mr r31, r5
    mr r30, r4
    lis r5, lbl_8034C550@ha
    addi r27, r6, lbl_802169E8@l
    addi r28, r5, lbl_8034C550@l
    mr r4, r31
    addi r5, r1, 0x12
    addi r6, r29, 0xc
    addi r7, r29, 0xd
    addi r8, r29, 0xf
    addi r9, r29, 0xe
    addi r10, r29, 0x14
    sth r0, 0x2(r3)
    addi r0, r29, 0x18
    mr r3, r30
    stw r0, 0x8(r1)
    addi r0, r29, 0x10
    stw r0, 0xc(r1)
    bl fn_8019E0D8
    cmpwi r3, 0x0
    bge L_8019C6DC
    li r3, 0x0
    b L_8019D1C0
    L_8019C6DC:
    lbz r0, 0xc(r29)
    extsb r0, r0
    cmpwi r0, 0x4
    ble L_8019CC30
    lwz r0, 0xb4(r29)
    cmplwi r0, 0x0
    bne L_8019C70C
    addi r3, r27, 0x838
    addi r4, r27, 0x858
    bl fn_8019E988
    li r3, -0x1
    b L_8019D1C0
    L_8019C70C:
    li r0, 0x8
    li r8, 0x60
    stb r0, 0xd(r29)
    li r7, 0xa
    li r0, 0x0
    mr r3, r30
    lbz r9, 0xe(r29)
    mr r4, r31
    addi r5, r1, 0x11
    addi r6, r1, 0x10
    mulli r9, r9, 0xc0
    stb r9, 0xf(r29)
    stw r8, 0x10(r29)
    sth r7, 0x98(r29)
    sth r0, 0x1c(r29)
    sth r0, 0x24(r29)
    sth r0, 0x26(r29)
    stw r0, 0x20(r29)
    stw r0, 0x28(r29)
    stw r0, 0x2c(r29)
    stw r0, 0x30(r29)
    stw r0, 0x34(r29)
    stw r0, 0x88(r29)
    bl fn_8019E040
    cmpwi r3, 0x0
    bge L_8019C77C
    li r3, 0x0
    b L_8019D1C0
    L_8019C77C:
    lbz r0, 0x11(r1)
    li r3, 0x0
    sth r3, 0x1c(r1)
    cmplwi r0, 0x4
    lbz r0, 0x10(r1)
    lwz r5, 0x18(r29)
    bge L_8019C7A8
    sth r3, 0x1e(r1)
    sth r3, 0x20(r1)
    sth r3, 0x22(r1)
    b L_8019CBFC
    L_8019C7A8:
    cmplwi r0, 0x10
    blt L_8019CB90
    addi r3, r1, 0x34
    addi r4, r27, 0x830
    crxor 6, 6, 6
    bl fn_801F7320
    lwz r3, 0x0(r28)
    cmpwi r3, 0x0
    bne L_8019C7D4
    addi r0, r3, 0x1
    stw r0, 0x0(r28)
    L_8019C7D4:
    lbz r4, 0x34(r1)
    li r0, 0x0
    addi r3, r27, 0x30
    lbz r5, 0x35(r1)
    extsb r4, r4
    lbz r6, 0x36(r1)
    slwi r8, r4, 1
    addi r4, r3, 0x100
    lha r9, 0x200(r3)
    extsb r7, r5
    lhax r5, r4, r8
    slwi r10, r7, 1
    extsb r8, r6
    lbz r7, 0x37(r1)
    mullw r26, r9, r5
    lbz r6, 0x38(r1)
    slwi r11, r8, 1
    lbz r8, 0x39(r1)
    extsb r9, r7
    lbz r7, 0x3a(r1)
    slwi r12, r26, 22
    srwi r27, r26, 31
    subf r26, r27, r12
    slwi r12, r9, 1
    rotlwi r26, r26, 10
    extsb r9, r6
    add r26, r26, r27
    lhax r6, r4, r10
    slwi r10, r26, 1
    slwi r9, r9, 1
    lhax r26, r3, r10
    extsb r8, r8
    slwi r10, r8, 1
    extsb r8, r7
    mullw r26, r26, r6
    lhax r7, r4, r11
    slwi r11, r8, 1
    lhax r8, r4, r12
    lhax r9, r4, r9
    lhax r10, r4, r10
    slwi r12, r26, 22
    srwi r26, r26, 31
    subf r12, r26, r12
    lhax r11, r4, r11
    rotlwi r12, r12, 10
    sth r0, 0x1e(r1)
    add r12, r12, r26
    slwi r12, r12, 1
    sth r0, 0x20(r1)
    lhax r12, r3, r12
    sth r0, 0x22(r1)
    mullw r12, r12, r7
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r8
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r9
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r10
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r11
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r12, r3, r0
    lha r0, 0x400(r3)
    extsh r30, r12
    lbz r27, 0x3b(r1)
    mullw r26, r0, r5
    lha r12, 0x600(r3)
    extsb r0, r27
    slwi r0, r0, 1
    lhax r4, r4, r0
    slwi r0, r26, 22
    srwi r26, r26, 31
    subf r0, r26, r0
    rotlwi r0, r0, 10
    add r0, r0, r26
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r27, r30, r4
    mullw r26, r0, r6
    slwi r0, r27, 22
    srwi r30, r27, 31
    subf r27, r30, r0
    slwi r0, r26, 22
    srwi r26, r26, 31
    rotlwi r27, r27, 10
    subf r0, r26, r0
    rotlwi r0, r0, 10
    add r27, r27, r30
    add r0, r0, r26
    slwi r0, r0, 1
    slwi r27, r27, 1
    lhax r26, r3, r0
    lhax r0, r3, r27
    mullw r27, r26, r7
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    mullw r27, r26, r8
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    mullw r27, r26, r9
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    mullw r27, r26, r10
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    mullw r27, r26, r11
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    mullw r27, r26, r4
    slwi r26, r27, 22
    srwi r27, r27, 31
    subf r26, r27, r26
    rotlwi r26, r26, 10
    add r26, r26, r27
    slwi r26, r26, 1
    lhax r26, r3, r26
    extsh r12, r12
    sth r0, 0x1e(r1)
    mullw r5, r12, r5
    sth r26, 0x20(r1)
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r6
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r7
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r8
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r9
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r10
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r5, r0, r11
    slwi r0, r5, 22
    srwi r5, r5, 31
    subf r0, r5, r0
    rotlwi r0, r0, 10
    add r0, r0, r5
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r4, r0, r4
    slwi r0, r4, 22
    srwi r4, r4, 31
    subf r0, r4, r0
    rotlwi r0, r0, 10
    add r0, r0, r4
    slwi r0, r0, 1
    lhax r0, r3, r0
    sth r0, 0x22(r1)
    b L_8019CBFC
    L_8019CB90:
    cmplwi r0, 0x8
    blt L_8019CBF0
    lha r0, 0xa0(r29)
    cmpwi r0, 0x0
    bne L_8019CBD4
    lha r0, 0xa2(r29)
    cmpwi r0, 0x0
    bne L_8019CBD4
    lha r0, 0xa4(r29)
    cmpwi r0, 0x0
    bne L_8019CBD4
    lha r0, 0x18(r28)
    sth r0, 0xa0(r29)
    lha r0, 0x1a(r28)
    sth r0, 0xa2(r29)
    lha r0, 0x1c(r28)
    sth r0, 0xa4(r29)
    L_8019CBD4:
    lha r0, 0xa0(r29)
    sth r0, 0x1e(r1)
    lha r0, 0xa2(r29)
    sth r0, 0x20(r1)
    lha r0, 0xa4(r29)
    sth r0, 0x22(r1)
    b L_8019CBFC
    L_8019CBF0:
    sth r3, 0x1e(r1)
    sth r3, 0x20(r1)
    sth r3, 0x22(r1)
    L_8019CBFC:
    li r0, 0x0
    cmpwi r0, 0x0
    bge L_8019CC10
    li r3, -0x1
    b L_8019D1C0
    L_8019CC10:
    lwz r12, 0xc(r28)
    cmplwi r12, 0x0
    beq L_8019D17C
    addi r4, r1, 0x1c
    lwz r3, 0xb4(r29)
    mtctr r12
    bctrl
    b L_8019D17C
    L_8019CC30:
    mr r3, r30
    mr r4, r31
    addi r5, r1, 0x11
    addi r6, r1, 0x10
    bl fn_8019E040
    cmpwi r3, 0x0
    bge L_8019CC54
    li r3, 0x0
    b L_8019D1C0
    L_8019CC54:
    lbz r0, 0x11(r1)
    lwz r5, 0x18(r29)
    cmplwi r0, 0x4
    lbz r0, 0x10(r1)
    bge L_8019CC78
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    b L_8019D0AC
    L_8019CC78:
    cmplwi r0, 0x10
    blt L_8019D04C
    addi r3, r1, 0x24
    addi r4, r27, 0x830
    crxor 6, 6, 6
    bl fn_801F7320
    lwz r3, 0x0(r28)
    cmpwi r3, 0x0
    bne L_8019CCA4
    addi r0, r3, 0x1
    stw r0, 0x0(r28)
    L_8019CCA4:
    lbz r0, 0x24(r1)
    addi r3, r27, 0x30
    lbz r5, 0x25(r1)
    addi r4, r3, 0x100
    extsb r6, r0
    lbz r0, 0x26(r1)
    slwi r6, r6, 1
    extsb r5, r5
    lha r7, 0x200(r3)
    slwi r10, r5, 1
    lhax r5, r4, r6
    extsb r0, r0
    slwi r11, r0, 1
    lbz r6, 0x27(r1)
    mullw r12, r7, r5
    lbz r0, 0x28(r1)
    extsb r8, r6
    lbz r7, 0x29(r1)
    extsb r6, r0
    lbz r0, 0x2a(r1)
    slwi r9, r12, 22
    srwi r26, r12, 31
    subf r9, r26, r9
    slwi r8, r8, 1
    rotlwi r12, r9, 10
    slwi r9, r6, 1
    add r12, r12, r26
    lhax r6, r4, r10
    slwi r10, r12, 1
    extsb r7, r7
    lhax r12, r3, r10
    slwi r10, r7, 1
    extsb r0, r0
    lhax r7, r4, r11
    mullw r12, r12, r6
    lhax r8, r4, r8
    slwi r0, r0, 1
    lhax r9, r4, r9
    lhax r10, r4, r10
    lhax r11, r4, r0
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r7
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r8
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r9
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r10
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r12, r0, r11
    slwi r0, r12, 22
    srwi r12, r12, 31
    subf r0, r12, r0
    rotlwi r0, r0, 10
    add r0, r0, r12
    slwi r0, r0, 1
    lhax r12, r3, r0
    lha r0, 0x400(r3)
    extsh r26, r12
    lbz r12, 0x2b(r1)
    mullw r28, r0, r5
    lha r27, 0x600(r3)
    extsb r0, r12
    slwi r0, r0, 1
    lhax r12, r4, r0
    slwi r0, r28, 22
    srwi r4, r28, 31
    subf r0, r4, r0
    rotlwi r0, r0, 10
    add r0, r0, r4
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r26, r26, r12
    mullw r4, r0, r6
    slwi r0, r26, 22
    srwi r26, r26, 31
    subf r28, r26, r0
    slwi r0, r4, 22
    srwi r4, r4, 31
    rotlwi r28, r28, 10
    subf r0, r4, r0
    rotlwi r0, r0, 10
    add r26, r28, r26
    add r0, r0, r4
    slwi r0, r0, 1
    slwi r28, r26, 1
    lhax r4, r3, r0
    lhax r0, r3, r28
    mullw r28, r4, r7
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r4, r3, r4
    mullw r28, r4, r8
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r4, r3, r4
    mullw r28, r4, r9
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r4, r3, r4
    mullw r28, r4, r10
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r4, r3, r4
    mullw r28, r4, r11
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r4, r3, r4
    mullw r28, r4, r12
    slwi r4, r28, 22
    srwi r28, r28, 31
    subf r4, r28, r4
    rotlwi r4, r4, 10
    add r4, r4, r28
    slwi r4, r4, 1
    lhax r28, r3, r4
    extsh r27, r27
    mr r4, r0
    mullw r27, r27, r5
    mr r5, r28
    slwi r0, r27, 22
    srwi r27, r27, 31
    subf r0, r27, r0
    rotlwi r0, r0, 10
    add r0, r0, r27
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r6
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r7
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r8
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r9
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r10
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r11
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r0, r3, r0
    mullw r6, r0, r12
    slwi r0, r6, 22
    srwi r6, r6, 31
    subf r0, r6, r0
    rotlwi r0, r0, 10
    add r0, r0, r6
    slwi r0, r0, 1
    lhax r6, r3, r0
    b L_8019D0AC
    L_8019D04C:
    cmplwi r0, 0x8
    blt L_8019D0A0
    lha r0, 0xa0(r29)
    cmpwi r0, 0x0
    bne L_8019D090
    lha r0, 0xa2(r29)
    cmpwi r0, 0x0
    bne L_8019D090
    lha r0, 0xa4(r29)
    cmpwi r0, 0x0
    bne L_8019D090
    lha r0, 0x18(r28)
    sth r0, 0xa0(r29)
    lha r0, 0x1a(r28)
    sth r0, 0xa2(r29)
    lha r0, 0x1c(r28)
    sth r0, 0xa4(r29)
    L_8019D090:
    lha r4, 0xa0(r29)
    lha r5, 0xa2(r29)
    lha r6, 0xa4(r29)
    b L_8019D0AC
    L_8019D0A0:
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    L_8019D0AC:
    li r0, 0x0
    cmpwi r0, 0x0
    bge L_8019D0C0
    li r3, -0x1
    b L_8019D1C0
    L_8019D0C0:
    lwz r3, 0x8(r29)
    bl fn_801A4B38
    mr r3, r30
    mr r4, r31
    addi r5, r29, 0x1c
    bl fn_8019E090
    cmpwi r3, 0x0
    bge L_8019D0E8
    li r3, 0x0
    b L_8019D1C0
    L_8019D0E8:
    mr r3, r30
    mr r4, r31
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl fn_8019DF70
    cmpwi r3, 0x0
    bge L_8019D10C
    li r3, 0x0
    b L_8019D1C0
    L_8019D10C:
    lwz r3, 0x8(r29)
    lwz r4, 0x14(r29)
    lha r5, 0x1c(r29)
    bl fn_801A4B90
    lwz r3, 0x8(r29)
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl fn_801A4B6C
    addi r0, r29, 0x34
    mr r3, r30
    stw r0, 0x8(r1)
    mr r4, r31
    addi r5, r29, 0x20
    addi r6, r29, 0x24
    addi r7, r29, 0x26
    addi r8, r29, 0x28
    addi r9, r29, 0x2c
    addi r10, r29, 0x30
    bl fn_8019DE54
    mr r3, r30
    mr r4, r31
    addi r5, r29, 0xc0
    addi r6, r29, 0xc4
    addi r7, r29, 0xd4
    addi r8, r29, 0xd6
    bl fn_8019DCD4
    li r0, 0x0
    sth r0, 0x98(r29)
    L_8019D17C:
    lbz r3, 0xe(r29)
    li r0, 0x0
    extsb r3, r3
    stw r3, 0x50(r29)
    lbz r3, 0xf(r29)
    extsb r3, r3
    stw r3, 0x54(r29)
    lwz r3, 0x10(r29)
    stw r3, 0x58(r29)
    lwz r3, 0x3c(r29)
    stw r3, 0x5c(r29)
    lwz r3, 0x40(r29)
    stw r3, 0x60(r29)
    lwz r3, 0x44(r29)
    stw r3, 0x64(r29)
    stw r0, 0x8c(r29)
    lha r3, 0x12(r1)
    L_8019D1C0:
    lmw r26, 0x48(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

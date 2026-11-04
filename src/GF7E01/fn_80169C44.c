#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_fn_8016B16C[];
extern u8 s10y_d_lbl_802952B8[];
extern u8 s10y_d_lbl_80336728[];
extern u8 s10y_d_lbl_80386968[];
extern u8 s10y_d_lbl_80386A94[];
extern void fn_8016A574(void);
extern void fn_8016A5EC(void);
extern void fn_8016A744(void);
extern void fn_8016A76C(void);
extern void fn_8016A9B0(void);
extern void fn_8016AB60(void);
extern void fn_8016B914(void);
extern void fn_8016BCEC(void);
extern void fn_8016C0A4(void);
extern void fn_8016C580(void);
extern void fn_8016C918(void);
extern void fn_8016CB8C(void);
extern void fn_8016D1EC(void);
extern void fn_8016D684(void);
extern void fn_8016DB14(void);
extern void fn_8016DF60(void);
extern void fn_8016E3A4(void);
extern void fn_80182604(void);
extern void fn_80182C18(void);
extern void fn_80184F1C(void);
extern void fn_80185830(void);
extern void fn_80185CE4(void);
extern void fn_801861BC(void);
extern void fn_801862C0(void);
extern void fn_80188110(void);
extern void fn_8018916C(void);
extern void fn_801899C8(void);

asm void fn_80169C44(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    li r0, 0x10
    stmw r23, 0x1c(r1)
    mr. r28, r6
    mr r30, r3
    lis r3, s10y_d_lbl_802952B8@ha
    addi r31, r3, s10y_d_lbl_802952B8@l
    li r6, 0x0
    mr r26, r7
    stw r0, s10y_d_lbl_80386968@l(r0)
    lwz r0, 0x10(r30)
    stw r6, 0x0(r31)
    extrwi r25, r0, 1, 29
    stw r6, 0x4(r31)
    stw r6, 0x70(r31)
    stw r6, 0x74(r31)
    stw r6, 0x20(r31)
    stw r6, 0x24(r31)
    stw r6, 0x28(r31)
    stw r6, 0x5c(r31)
    stw r6, 0x60(r31)
    stb r4, 0x64(r31)
    stw r28, 0x7c(r31)
    bne L_80169CC0
    lbz r0, 0x1b(r30)
    subfic r0, r0, 0x1
    cntlzw r0, r0
    srwi r6, r0, 5
    b L_80169CD8
    L_80169CC0:
    cmplwi r28, 0x1
    bne L_80169CCC
    b L_80169CD8
    L_80169CCC:
    subfic r0, r28, 0x3
    cntlzw r0, r0
    srwi r6, r0, 5
    L_80169CD8:
    lis r3, s10y_d_lbl_802952B8@ha
    lbz r0, 0x64(r31)
    addi r29, r3, s10y_d_lbl_802952B8@l
    li r4, 0x0
    stw r6, 0x8(r29)
    cmplwi r0, 0xff
    stw r30, 0x8c(r29)
    stw r5, 0x80(r29)
    lwz r3, 0x20(r30)
    stw r3, 0x88(r29)
    blt L_80169D1C
    lbz r0, 0x1b(r30)
    cmplwi r0, 0x0
    beq L_80169D20
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80169D20
    L_80169D1C:
    li r4, 0x1
    L_80169D20:
    neg r0, r4
    lis r3, s10y_d_lbl_802952B8@ha
    or r0, r0, r4
    srwi r0, r0, 31
    addi r27, r3, s10y_d_lbl_802952B8@l
    stw r0, 0xc(r27)
    b L_80169F40
    L_80169D3C:
    lwz r3, 0x20(r30)
    slwi r0, r4, 5
    li r4, 0x3
    add r3, r3, r0
    stw r3, 0x88(r29)
    bl fn_8016A574
    cmplwi r3, 0x0
    beq L_80169E04
    lwz r0, 0x4(r3)
    cmpwi r0, 0x1002
    beq L_80169DBC
    bge L_80169D7C
    cmpwi r0, 0x1000
    beq L_80169D8C
    bge L_80169DA4
    b L_80169F40
    L_80169D7C:
    cmpwi r0, 0x1004
    beq L_80169DEC
    bge L_80169F40
    b L_80169DD4
    L_80169D8C:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016D1EC
    b L_80169F40
    L_80169DA4:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016DB14
    b L_80169F40
    L_80169DBC:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016D684
    b L_80169F40
    L_80169DD4:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016DF60
    b L_80169F40
    L_80169DEC:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016E3A4
    b L_80169F40
    L_80169E04:
    lwz r3, 0x88(r29)
    lwz r4, 0x0(r3)
    rlwinm r0, r4, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80169E88
    bge L_80169E40
    cmpwi r0, 0x100
    beq L_80169E58
    bge L_80169E34
    cmpwi r0, 0x0
    beq L_80169ED0
    b L_80169F40
    L_80169E34:
    cmpwi r0, 0x200
    beq L_80169E70
    b L_80169F40
    L_80169E40:
    cmpwi r0, 0x500
    beq L_80169EB8
    bge L_80169F40
    cmpwi r0, 0x400
    beq L_80169EA0
    b L_80169F40
    L_80169E58:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016BCEC
    b L_80169F40
    L_80169E70:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016C0A4
    b L_80169F40
    L_80169E88:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016CB8C
    b L_80169F40
    L_80169EA0:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016C580
    b L_80169F40
    L_80169EB8:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016C918
    b L_80169F40
    L_80169ED0:
    lwz r0, 0x5c(r31)
    cmplwi r0, 0x0
    bne L_80169F2C
    lis r3, 0x8000
    rlwinm r4, r4, 0, 28, 0
    addi r0, r3, 0x3
    cmpw r4, r0
    beq L_80169F24
    bge L_80169F04
    addi r0, r3, 0x2
    cmpw r4, r0
    bge L_80169F1C
    b L_80169F2C
    L_80169F04:
    addi r0, r3, 0x7
    cmpw r4, r0
    beq L_80169F14
    b L_80169F2C
    L_80169F14:
    stw r0, 0x5c(r31)
    b L_80169F2C
    L_80169F1C:
    stw r0, 0x5c(r31)
    b L_80169F2C
    L_80169F24:
    addi r0, r3, 0x1
    stw r0, 0x5c(r31)
    L_80169F2C:
    cmplwi r28, 0x2
    bge L_80169F40
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016A744
    L_80169F40:
    lwz r4, 0x0(r27)
    lbz r0, 0x1b(r30)
    cmplw r4, r0
    blt L_80169D3C
    cmplwi r28, 0x0
    beq L_8016A01C
    lis r3, s10y_d_lbl_80336728@ha
    lis r4, s10y_d_lbl_802952B8@ha
    addi r6, r3, s10y_d_lbl_80336728@l
    lbz r7, 0x13(r6)
    addi r28, r4, s10y_d_lbl_802952B8@l
    stw r26, 0x84(r28)
    cmplwi r7, 0xff
    bge L_80169FBC
    lwz r3, 0x0(r26)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq L_80169FBC
    lbz r3, 0x10(r6)
    addi r4, r1, 0x10
    lbz r5, 0x11(r6)
    lbz r0, 0x12(r6)
    stb r3, 0x14(r1)
    lwz r3, 0x28(r31)
    stb r5, 0x15(r1)
    addi r3, r3, 0x1
    stb r0, 0x16(r1)
    stb r7, 0x17(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x10(r1)
    bl fn_80185830
    L_80169FBC:
    lis r3, s10y_d_lbl_802952B8@ha
    lis r4, s10y_d_lbl_80336728@ha
    addi r24, r3, s10y_d_lbl_802952B8@l
    li r23, 0x0
    lis r3, s10y_d_fn_8016B16C@ha
    addi r29, r4, s10y_d_lbl_80336728@l
    addi r26, r3, s10y_d_fn_8016B16C@l
    L_80169FD8:
    lwz r3, 0x84(r28)
    lwz r3, 0x0(r3)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq L_8016A01C
    mulli r0, r3, 0x120
    mr r3, r24
    mr r4, r26
    add r0, r29, r0
    stw r0, 0x90(r24)
    bl fn_8016B914
    lwz r3, 0x84(r28)
    addi r23, r23, 0x1
    cmpwi r23, 0x4
    addi r0, r3, 0x4
    stw r0, 0x84(r28)
    blt L_80169FD8
    L_8016A01C:
    lis r3, 0x8000
    lwz r4, 0x5c(r31)
    addi r0, r3, 0x2
    cmpw r4, r0
    beq L_8016A07C
    bge L_8016A044
    addi r0, r3, 0x1
    cmpw r4, r0
    bge L_8016A06C
    b L_8016A07C
    L_8016A044:
    addi r0, r3, 0x7
    cmpw r4, r0
    beq L_8016A054
    b L_8016A07C
    L_8016A054:
    li r0, 0x1
    lis r3, s10y_d_lbl_802952B8@ha
    stw r0, 0x60(r31)
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016A76C
    b L_8016A088
    L_8016A06C:
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016AB60
    b L_8016A088
    L_8016A07C:
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016A9B0
    L_8016A088:
    lis r3, s10y_d_lbl_802952B8@ha
    addi r3, r3, s10y_d_lbl_802952B8@l
    bl fn_8016A5EC
    lis r4, s10y_d_lbl_802952B8@ha
    lwz r3, 0x70(r31)
    addi r8, r4, s10y_d_lbl_802952B8@l
    lwz r0, 0x74(r31)
    lwz r6, 0x0(r8)
    mr r7, r25
    lwz r4, 0x6c(r8)
    clrlwi r5, r3, 24
    stw r6, 0x68(r8)
    clrlwi r3, r6, 24
    clrlwi r4, r4, 24
    clrlwi r6, r0, 24
    bl fn_80182604
    lis r3, s10y_d_lbl_802952B8@ha
    li r25, 0x0
    addi r24, r3, s10y_d_lbl_802952B8@l
    b L_8016A118
    L_8016A0D8:
    lwz r4, 0xb4(r24)
    mr r3, r25
    lwz r5, 0x104(r24)
    lwz r6, 0x154(r24)
    lwz r7, 0xb8(r24)
    lwz r8, 0x108(r24)
    lwz r9, 0x158(r24)
    bl fn_801862C0
    lwz r5, 0x194(r24)
    mr r3, r25
    lwz r7, 0x198(r24)
    li r4, 0x0
    li r6, 0x0
    bl fn_80185CE4
    addi r24, r24, 0x8
    addi r25, r25, 0x2
    L_8016A118:
    lwz r0, 0x70(r31)
    cmplw r25, r0
    blt L_8016A0D8
    lis r4, s10y_d_lbl_802952B8@ha
    li r3, 0x0
    addi r10, r4, s10y_d_lbl_802952B8@l
    lwz r0, 0xb0(r10)
    stw r0, 0x8(r1)
    lwz r4, 0x94(r10)
    lwz r5, 0x98(r10)
    lwz r6, 0x9c(r10)
    lwz r7, 0xa0(r10)
    lwz r8, 0xa4(r10)
    lwz r9, 0xa8(r10)
    lwz r10, 0xac(r10)
    bl fn_80188110
    lis r3, s10y_d_lbl_802952B8@ha
    addi r10, r3, s10y_d_lbl_802952B8@l
    lwz r3, 0xf4(r10)
    lwz r4, 0x144(r10)
    lwz r5, 0xf8(r10)
    lwz r6, 0x148(r10)
    lwz r7, 0xfc(r10)
    lwz r8, 0x14c(r10)
    lwz r9, 0x100(r10)
    lwz r10, 0x150(r10)
    bl fn_80182C18
    lwz r3, 0x20(r30)
    lbz r0, 0x18(r3)
    clrlwi. r0, r0, 30
    beq L_8016A2B0
    li r3, 0x0
    bl fn_8018916C
    lwz r0, s10y_d_lbl_80386A94@l(r0)
    cmplwi r0, 0x0
    beq L_8016A228
    cmpwi r0, 0x2
    beq L_8016A1CC
    bge L_8016A1C0
    cmpwi r0, 0x1
    bge L_8016A1E8
    b L_8016A388
    L_8016A1C0:
    cmpwi r0, 0x4
    bge L_8016A388
    b L_8016A204
    L_8016A1CC:
    li r3, 0x6
    li r4, 0xff
    li r5, 0x0
    li r6, 0x6
    li r7, 0xff
    bl fn_801861BC
    b L_8016A388
    L_8016A1E8:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl fn_801861BC
    b L_8016A388
    L_8016A204:
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl fn_801861BC
    li r3, 0x0
    bl fn_801899C8
    b L_8016A388
    L_8016A228:
    lwz r3, 0x20(r30)
    lbz r0, 0x18(r3)
    cmpwi r0, 0x2
    beq L_8016A254
    bge L_8016A248
    cmpwi r0, 0x1
    bge L_8016A270
    b L_8016A388
    L_8016A248:
    cmpwi r0, 0x4
    bge L_8016A388
    b L_8016A28C
    L_8016A254:
    li r3, 0x6
    li r4, 0xff
    li r5, 0x0
    li r6, 0x6
    li r7, 0xff
    bl fn_801861BC
    b L_8016A388
    L_8016A270:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl fn_801861BC
    b L_8016A388
    L_8016A28C:
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl fn_801861BC
    li r3, 0x0
    bl fn_801899C8
    b L_8016A388
    L_8016A2B0:
    lwz r0, 0xc(r27)
    cmplwi r0, 0x0
    beq L_8016A368
    li r3, 0x0
    bl fn_8018916C
    lwz r0, s10y_d_lbl_80386A94@l(r0)
    cmpwi r0, 0x2
    beq L_8016A2F0
    bge L_8016A2E4
    cmpwi r0, 0x0
    beq L_8016A34C
    bge L_8016A30C
    b L_8016A388
    L_8016A2E4:
    cmpwi r0, 0x4
    bge L_8016A388
    b L_8016A328
    L_8016A2F0:
    li r3, 0x6
    li r4, 0xff
    li r5, 0x0
    li r6, 0x6
    li r7, 0xff
    bl fn_801861BC
    b L_8016A388
    L_8016A30C:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl fn_801861BC
    b L_8016A388
    L_8016A328:
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl fn_801861BC
    li r3, 0x0
    bl fn_801899C8
    b L_8016A388
    L_8016A34C:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl fn_801861BC
    b L_8016A388
    L_8016A368:
    li r3, 0x1
    bl fn_8018916C
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl fn_801861BC
    L_8016A388:
    lwz r0, 0xc(r27)
    cmplwi r0, 0x0
    bne L_8016A3AC
    li r3, 0x0
    li r4, 0x4
    li r5, 0x5
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A3AC:
    lwz r6, 0x20(r30)
    lbz r3, 0x1b(r6)
    lbz r0, 0x1e(r6)
    lbz r4, 0x1a(r6)
    slwi r3, r3, 16
    lbz r5, 0x1c(r6)
    cmpwi r0, 0x1
    rlwimi r3, r4, 24, 0, 7
    lbz r4, 0x1d(r6)
    rlwimi r3, r5, 8, 16, 23
    or r4, r4, r3
    beq L_8016A50C
    bge L_8016A3EC
    cmpwi r0, 0x0
    bge L_8016A410
    b L_8016A55C
    L_8016A3EC:
    cmpwi r0, 0xff
    beq L_8016A3F8
    b L_8016A55C
    L_8016A3F8:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A410:
    lis r3, 0xf08
    addi r0, r3, 0x100
    cmpw r4, r0
    beq L_8016A4DC
    bge L_8016A45C
    lis r3, 0x8
    addi r0, r3, 0x90f
    cmpw r4, r0
    beq L_8016A47C
    bge L_8016A448
    addi r0, r3, 0x10f
    cmpw r4, r0
    beq L_8016A4C4
    b L_8016A55C
    L_8016A448:
    lis r3, 0xf00
    addi r0, r3, 0x90f
    cmpw r4, r0
    beq L_8016A4AC
    b L_8016A55C
    L_8016A45C:
    addi r0, r3, 0x900
    cmpw r4, r0
    beq L_8016A494
    bge L_8016A55C
    addi r0, r3, 0x10f
    cmpw r4, r0
    beq L_8016A4F4
    b L_8016A55C
    L_8016A47C:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A494:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A4AC:
    li r3, 0x1
    li r4, 0x0
    li r5, 0x4
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A4C4:
    li r3, 0x1
    li r4, 0x6
    li r5, 0x7
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A4DC:
    li r3, 0x1
    li r4, 0x6
    li r5, 0x1
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A4F4:
    li r3, 0x1
    li r4, 0x6
    li r5, 0x0
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A50C:
    lis r3, 0xf08
    addi r0, r3, 0x900
    cmpw r4, r0
    beq L_8016A530
    bge L_8016A55C
    addi r0, r3, 0x100
    cmpw r4, r0
    beq L_8016A548
    b L_8016A55C
    L_8016A530:
    li r3, 0x3
    li r4, 0x4
    li r5, 0x5
    li r6, 0x7
    bl fn_80184F1C
    b L_8016A55C
    L_8016A548:
    li r3, 0x3
    li r4, 0x4
    li r5, 0x5
    li r6, 0x7
    bl fn_80184F1C
    L_8016A55C:
    lwz r3, 0xc(r27)
    lmw r23, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

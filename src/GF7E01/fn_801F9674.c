#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_80298858[];
extern void __va_arg(void);
extern void fn_801F6CC4(void);
extern void fn_801FA020(void);
extern void fn_801FAB00(void);
extern void fn_801FBCBC(void);
extern void fn_801FC0C8(void);

asm void fn_801F9674(void) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    lis r7, lbl_80298858@ha
    stw r0, 0x84(r1)
    stmw r16, 0x40(r1)
    mr r30, r3
    mr r31, r4
    mr r16, r6
    mr r26, r5
    addi r18, r7, lbl_80298858@l
    li r29, 0x0
    li r28, 0x0
    li r27, 0x0
    b L_801F9FCC
    L_801F96AC:
    clrlwi r0, r17, 24
    lbzx r0, r18, r0
    rlwinm. r0, r0, 0, 29, 30
    beq L_801F9730
    lis r3, lbl_80298858@ha
    addi r3, r3, lbl_80298858@l
    L_801F96C4:
    lbzu r0, 0x1(r26)
    lbzx r0, r3, r0
    rlwinm. r0, r0, 0, 29, 30
    bne L_801F96C4
    lis r3, lbl_80298858@ha
    addi r17, r3, lbl_80298858@l
    b L_801F96E4
    L_801F96E0:
    addi r29, r29, 0x1
    L_801F96E4:
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    clrlwi r0, r3, 24
    stb r3, 0x8(r1)
    lbzx r0, r17, r0
    rlwinm. r0, r0, 0, 29, 30
    bne L_801F96E0
    clrlwi r4, r3, 24
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    extsb r4, r4
    mtctr r12
    bctrl
    b L_801F9FCC
    L_801F9730:
    cmpwi r17, 0x25
    beq L_801F9790
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    clrlwi r0, r17, 24
    extsb r4, r3
    cmpw r0, r4
    stb r3, 0x8(r1)
    beq L_801F9784
    clrlwi r4, r3, 24
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    extsb r4, r4
    mtctr r12
    bctrl
    b L_801F9FD8
    L_801F9784:
    addi r29, r29, 0x1
    addi r26, r26, 0x1
    b L_801F9FCC
    L_801F9790:
    mr r3, r26
    addi r4, r1, 0x18
    bl fn_801FA020
    lbz r0, 0x18(r1)
    mr r26, r3
    cmplwi r0, 0x0
    bne L_801F97CC
    lbz r0, 0x1b(r1)
    cmplwi r0, 0x25
    beq L_801F97CC
    mr r3, r16
    li r4, 0x1
    bl __va_arg
    lwz r22, 0x0(r3)
    b L_801F97D0
    L_801F97CC:
    li r22, 0x0
    L_801F97D0:
    lbz r0, 0x1b(r1)
    cmplwi r0, 0x6e
    beq L_801F97FC
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    bne L_801F9FD8
    L_801F97FC:
    lbz r0, 0x1b(r1)
    cmpwi r0, 0x64
    beq L_801F98C0
    bge L_801F9860
    cmpwi r0, 0x58
    beq L_801F9A04
    bge L_801F983C
    cmpwi r0, 0x45
    beq L_801F9B10
    bge L_801F9830
    cmpwi r0, 0x25
    beq L_801F9CA4
    b L_801F9FD8
    L_801F9830:
    cmpwi r0, 0x47
    beq L_801F9B10
    b L_801F9FD8
    L_801F983C:
    cmpwi r0, 0x61
    beq L_801F9B10
    bge L_801F9854
    cmpwi r0, 0x5b
    beq L_801F9D84
    b L_801F9FD8
    L_801F9854:
    cmpwi r0, 0x63
    bge L_801F9B8C
    b L_801F9FD8
    L_801F9860:
    cmpwi r0, 0x73
    beq L_801F9D10
    bge L_801F989C
    cmpwi r0, 0x6e
    beq L_801F9F68
    bge L_801F9890
    cmpwi r0, 0x69
    beq L_801F98C8
    bge L_801F9FD8
    cmpwi r0, 0x68
    bge L_801F9FD8
    b L_801F9B10
    L_801F9890:
    cmpwi r0, 0x70
    bge L_801F9FD8
    b L_801F99F4
    L_801F989C:
    cmpwi r0, 0x78
    beq L_801F9A04
    bge L_801F98B4
    cmpwi r0, 0x75
    beq L_801F99FC
    b L_801F9FD8
    L_801F98B4:
    cmpwi r0, 0xff
    beq L_801F9FD8
    b L_801F9FD8
    L_801F98C0:
    li r17, 0xa
    b L_801F98CC
    L_801F98C8:
    li r17, 0x0
    L_801F98CC:
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x4
    bne L_801F9900
    lwz r4, 0x1c(r1)
    mr r3, r17
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x14
    addi r8, r1, 0x10
    addi r9, r1, 0xc
    bl fn_801FBCBC
    mr r24, r4
    mr r23, r3
    L_801F9900:
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x4
    beq L_801F9930
    lwz r4, 0x1c(r1)
    mr r3, r17
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x14
    addi r8, r1, 0x10
    addi r9, r1, 0xc
    bl fn_801FC0C8
    mr r25, r3
    L_801F9930:
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801F9FD8
    lbz r4, 0x1a(r1)
    add r29, r29, r0
    cmplwi r4, 0x4
    bne L_801F9974
    lwz r0, 0x10(r1)
    cmpwi r0, 0x0
    beq L_801F9964
    subfic r20, r24, 0x0
    subfze r0, r23
    b L_801F996C
    L_801F9964:
    mr r20, r24
    mr r0, r23
    L_801F996C:
    mr r19, r0
    b L_801F998C
    L_801F9974:
    lwz r0, 0x10(r1)
    mr r3, r25
    cmpwi r0, 0x0
    beq L_801F9988
    neg r3, r25
    L_801F9988:
    mr r21, r3
    L_801F998C:
    cmplwi r22, 0x0
    beq L_801F99EC
    cmpwi r4, 0x2
    beq L_801F99D0
    bge L_801F99B0
    cmpwi r4, 0x0
    beq L_801F99C0
    bge L_801F99C8
    b L_801F99E8
    L_801F99B0:
    cmpwi r4, 0x4
    beq L_801F99E0
    bge L_801F99E8
    b L_801F99D8
    L_801F99C0:
    stw r21, 0x0(r22)
    b L_801F99E8
    L_801F99C8:
    stb r21, 0x0(r22)
    b L_801F99E8
    L_801F99D0:
    sth r21, 0x0(r22)
    b L_801F99E8
    L_801F99D8:
    stw r21, 0x0(r22)
    b L_801F99E8
    L_801F99E0:
    stw r20, 0x4(r22)
    stw r19, 0x0(r22)
    L_801F99E8:
    addi r28, r28, 0x1
    L_801F99EC:
    addi r27, r27, 0x1
    b L_801F9FCC
    L_801F99F4:
    li r17, 0x8
    b L_801F9A08
    L_801F99FC:
    li r17, 0xa
    b L_801F9A08
    L_801F9A04:
    li r17, 0x10
    L_801F9A08:
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x4
    bne L_801F9A3C
    lwz r4, 0x1c(r1)
    mr r3, r17
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x14
    addi r8, r1, 0x10
    addi r9, r1, 0xc
    bl fn_801FBCBC
    mr r24, r4
    mr r23, r3
    L_801F9A3C:
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x4
    beq L_801F9A6C
    lwz r4, 0x1c(r1)
    mr r3, r17
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x14
    addi r8, r1, 0x10
    addi r9, r1, 0xc
    bl fn_801FC0C8
    mr r25, r3
    L_801F9A6C:
    lwz r3, 0x14(r1)
    cmpwi r3, 0x0
    beq L_801F9FD8
    lwz r0, 0x10(r1)
    add r29, r29, r3
    cmpwi r0, 0x0
    beq L_801F9AA4
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x4
    bne L_801F9AA0
    subfic r24, r24, 0x0
    subfze r23, r23
    b L_801F9AA4
    L_801F9AA0:
    neg r25, r25
    L_801F9AA4:
    cmplwi r22, 0x0
    beq L_801F9B08
    lbz r0, 0x1a(r1)
    cmpwi r0, 0x2
    beq L_801F9AEC
    bge L_801F9ACC
    cmpwi r0, 0x0
    beq L_801F9ADC
    bge L_801F9AE4
    b L_801F9B04
    L_801F9ACC:
    cmpwi r0, 0x4
    beq L_801F9AFC
    bge L_801F9B04
    b L_801F9AF4
    L_801F9ADC:
    stw r25, 0x0(r22)
    b L_801F9B04
    L_801F9AE4:
    stb r25, 0x0(r22)
    b L_801F9B04
    L_801F9AEC:
    sth r25, 0x0(r22)
    b L_801F9B04
    L_801F9AF4:
    stw r25, 0x0(r22)
    b L_801F9B04
    L_801F9AFC:
    stw r24, 0x4(r22)
    stw r23, 0x0(r22)
    L_801F9B04:
    addi r28, r28, 0x1
    L_801F9B08:
    addi r27, r27, 0x1
    b L_801F9FCC
    L_801F9B10:
    lwz r3, 0x1c(r1)
    mr r4, r30
    mr r5, r31
    addi r6, r1, 0x14
    addi r7, r1, 0xc
    bl fn_801FAB00
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801F9FD8
    cmplwi r22, 0x0
    add r29, r29, r0
    beq L_801F9B84
    lbz r0, 0x1a(r1)
    cmpwi r0, 0x5
    beq L_801F9B74
    bge L_801F9B5C
    cmpwi r0, 0x0
    beq L_801F9B68
    b L_801F9B80
    L_801F9B5C:
    cmpwi r0, 0x7
    bge L_801F9B80
    b L_801F9B7C
    L_801F9B68:
    frsp f0, f1
    stfs f0, 0x0(r22)
    b L_801F9B80
    L_801F9B74:
    stfd f1, 0x0(r22)
    b L_801F9B80
    L_801F9B7C:
    stfd f1, 0x0(r22)
    L_801F9B80:
    addi r28, r28, 0x1
    L_801F9B84:
    addi r27, r27, 0x1
    b L_801F9FCC
    L_801F9B8C:
    lbz r0, 0x19(r1)
    cmplwi r0, 0x0
    bne L_801F9BA0
    li r0, 0x1
    stw r0, 0x1c(r1)
    L_801F9BA0:
    cmplwi r22, 0x0
    beq L_801F9C3C
    li r0, 0x0
    stw r0, 0x14(r1)
    b L_801F9BF0
    L_801F9BB4:
    lbz r0, 0x1a(r1)
    stb r3, 0x8(r1)
    cmplwi r0, 0x7
    bne L_801F9BDC
    mr r3, r22
    addi r4, r1, 0x8
    li r5, 0x1
    bl fn_801F6CC4
    addi r22, r22, 0x1
    b L_801F9BE4
    L_801F9BDC:
    stb r3, 0x0(r22)
    addi r22, r22, 0x1
    L_801F9BE4:
    lwz r3, 0x14(r1)
    addi r0, r3, 0x1
    stw r0, 0x14(r1)
    L_801F9BF0:
    lwz r3, 0x1c(r1)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, 0x1c(r1)
    beq L_801F9C24
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    cmpwi r3, -0x1
    bne L_801F9BB4
    L_801F9C24:
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801F9FD8
    add r29, r29, r0
    addi r28, r28, 0x1
    b L_801F9C9C
    L_801F9C3C:
    li r0, 0x0
    stw r0, 0x14(r1)
    b L_801F9C54
    L_801F9C48:
    lwz r3, 0x14(r1)
    addi r0, r3, 0x1
    stw r0, 0x14(r1)
    L_801F9C54:
    lwz r3, 0x1c(r1)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, 0x1c(r1)
    beq L_801F9C90
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    extsb r0, r3
    stb r3, 0x8(r1)
    cmpwi r0, -0x1
    bne L_801F9C48
    L_801F9C90:
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801F9FD8
    L_801F9C9C:
    addi r27, r27, 0x1
    b L_801F9FCC
    L_801F9CA4:
    lis r3, lbl_80298858@ha
    addi r17, r3, lbl_80298858@l
    b L_801F9CB4
    L_801F9CB0:
    addi r29, r29, 0x1
    L_801F9CB4:
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    clrlwi r0, r3, 24
    stb r3, 0x8(r1)
    lbzx r0, r17, r0
    rlwinm. r0, r0, 0, 29, 30
    bne L_801F9CB0
    clrlwi r0, r3, 24
    extsb r4, r0
    cmpwi r4, 0x25
    beq L_801F9D08
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    mtctr r12
    bctrl
    b L_801F9FD8
    L_801F9D08:
    addi r29, r29, 0x1
    b L_801F9FCC
    L_801F9D10:
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    lis r4, lbl_80298858@ha
    stb r3, 0x8(r1)
    addi r17, r4, lbl_80298858@l
    b L_801F9D58
    L_801F9D38:
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    addi r29, r29, 0x1
    bctrl
    stb r3, 0x8(r1)
    L_801F9D58:
    lbz r4, 0x8(r1)
    extsb r4, r4
    clrlwi r0, r4, 24
    lbzx r0, r17, r0
    rlwinm. r0, r0, 0, 29, 30
    bne L_801F9D38
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    mtctr r12
    bctrl
    L_801F9D84:
    cmplwi r22, 0x0
    beq L_801F9E8C
    li r0, 0x0
    addi r17, r1, 0x18
    stw r0, 0x14(r1)
    b L_801F9DD4
    L_801F9D9C:
    lbz r0, 0x1a(r1)
    cmplwi r0, 0x7
    bne L_801F9DC0
    mr r3, r22
    addi r4, r1, 0x8
    li r5, 0x1
    bl fn_801F6CC4
    addi r22, r22, 0x2
    b L_801F9DC8
    L_801F9DC0:
    stb r5, 0x0(r22)
    addi r22, r22, 0x1
    L_801F9DC8:
    lwz r3, 0x14(r1)
    addi r0, r3, 0x1
    stw r0, 0x14(r1)
    L_801F9DD4:
    lwz r3, 0x1c(r1)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, 0x1c(r1)
    beq L_801F9E34
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    extsb r0, r3
    stb r3, 0x8(r1)
    cmpwi r0, -0x1
    beq L_801F9E34
    clrlwi r5, r3, 24
    extrwi r3, r3, 5, 24
    addi r4, r3, 0x8
    li r3, 0x1
    clrlwi r0, r5, 29
    lbzx r4, r17, r4
    slw r0, r3, r0
    and. r0, r4, r0
    bne L_801F9D9C
    L_801F9E34:
    lwz r3, 0x14(r1)
    cmpwi r3, 0x0
    bne L_801F9E60
    lbz r4, 0x8(r1)
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    extsb r4, r4
    mtctr r12
    bctrl
    b L_801F9FD8
    L_801F9E60:
    lbz r0, 0x1a(r1)
    add r29, r29, r3
    cmplwi r0, 0x7
    bne L_801F9E7C
    li r0, 0x0
    sth r0, 0x0(r22)
    b L_801F9E84
    L_801F9E7C:
    li r0, 0x0
    stb r0, 0x0(r22)
    L_801F9E84:
    addi r28, r28, 0x1
    b L_801F9F38
    L_801F9E8C:
    li r0, 0x0
    addi r17, r1, 0x18
    stw r0, 0x14(r1)
    b L_801F9EA8
    L_801F9E9C:
    lwz r3, 0x14(r1)
    addi r0, r3, 0x1
    stw r0, 0x14(r1)
    L_801F9EA8:
    lwz r3, 0x1c(r1)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, 0x1c(r1)
    beq L_801F9F08
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    mtctr r12
    bctrl
    extsb r0, r3
    stb r3, 0x8(r1)
    cmpwi r0, -0x1
    beq L_801F9F08
    clrlwi r0, r3, 24
    extrwi r3, r3, 5, 24
    addi r4, r3, 0x8
    li r3, 0x1
    clrlwi r0, r0, 29
    lbzx r4, r17, r4
    slw r0, r3, r0
    and. r0, r4, r0
    bne L_801F9E9C
    L_801F9F08:
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    bne L_801F9F34
    lbz r4, 0x8(r1)
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    extsb r4, r4
    mtctr r12
    bctrl
    b L_801F9FCC
    L_801F9F34:
    add r29, r29, r0
    L_801F9F38:
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    blt L_801F9F60
    lbz r4, 0x8(r1)
    mr r12, r30
    mr r3, r31
    li r5, 0x1
    extsb r4, r4
    mtctr r12
    bctrl
    L_801F9F60:
    addi r27, r27, 0x1
    b L_801F9FCC
    L_801F9F68:
    cmplwi r22, 0x0
    beq L_801F9FCC
    lbz r0, 0x1a(r1)
    cmpwi r0, 0x2
    beq L_801F9FA8
    bge L_801F9F90
    cmpwi r0, 0x0
    beq L_801F9FA0
    bge L_801F9FB8
    b L_801F9FCC
    L_801F9F90:
    cmpwi r0, 0x4
    beq L_801F9FC0
    bge L_801F9FCC
    b L_801F9FB0
    L_801F9FA0:
    stw r29, 0x0(r22)
    b L_801F9FCC
    L_801F9FA8:
    sth r29, 0x0(r22)
    b L_801F9FCC
    L_801F9FB0:
    stw r29, 0x0(r22)
    b L_801F9FCC
    L_801F9FB8:
    stb r29, 0x0(r22)
    b L_801F9FCC
    L_801F9FC0:
    stw r29, 0x4(r22)
    srawi r0, r29, 31
    stw r0, 0x0(r22)
    L_801F9FCC:
    lbz r0, 0x0(r26)
    extsb. r17, r0
    bne L_801F96AC
    L_801F9FD8:
    mr r12, r30
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq L_801FA008
    cmpwi r27, 0x0
    bne L_801FA008
    li r3, -0x1
    b L_801FA00C
    L_801FA008:
    mr r3, r28
    L_801FA00C:
    lmw r16, 0x40(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

#include "types.h"

extern M2C_UNK lbl_802B2CD0;
extern M2C_UNK lbl_80385D80;
extern M2C_UNK lbl_80385D84;
extern M2C_UNK lbl_80385D88;
extern M2C_UNK lbl_80385D8C;
extern M2C_UNK lbl_80385DA4;
extern void fn_80011C68(void);
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_8001475C(void);
extern void fn_800147C0(void);
extern void fn_80014854(void);
extern void fn_80016388(void);
extern void fn_80016560(void);
extern void fn_80061478(void);
extern void fn_80063654(void);

asm void fn_80060AD8(void) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stmw r22, 0x28(r1)
    mr. r29, r5
    fmr f30, f1
    lis r5, lbl_802B2CD0@ha
    fmr f31, f2
    mr r27, r3
    mr r28, r4
    mr r30, r6
    mr r31, r7
    addi r26, r5, lbl_802B2CD0@l
    beq L_80060F70
    lha r0, 0x0(r29)
    extsh. r3, r0
    blt L_80060F70
    lha r3, lbl_80385D80(r0)
    cmpw r0, r3
    bge L_80060F70
    mfspr r4, GQR5
    lis r3, 0x605
    addi r22, r26, 0x59a0
    addi r3, r3, 0x605
    stw r4, 0x14(r22)
    mtspr GQR5, r3
    lis r3, 0xe07
    addi r3, r3, 0xe07
    mtspr GQR6, r3
    lis r3, 0x606
    addi r3, r3, 0x606
    mtspr GQR7, r3
    slwi r4, r0, 1
    addi r3, r26, 0x55a0
    addi r5, r26, 0xda0
    lhax r3, r3, r4
    cmplwi r30, 0x0
    mulli r3, r3, 0x24
    add r3, r5, r3
    lha r3, 0x1a(r3)
    and r4, r31, r3
    beq L_80060BA4
    mulli r3, r0, 0x24
    add r3, r5, r3
    lwz r3, 0xc(r3)
    cmplw r3, r30
    beq L_80060E34
    L_80060BA4:
    rlwinm. r3, r4, 0, 18, 19
    bne L_80060E34
    clrlwi. r3, r4, 20
    beq L_80060E34
    mulli r3, r0, 0x24
    addi r0, r26, 0xda0
    lfs f5, 0x0(r27)
    lfs f4, 0x4(r27)
    add r3, r0, r3
    lfs f3, 0x8(r27)
    lwz r23, 0x4(r3)
    lfs f2, 0x0(r28)
    lfs f1, 0x4(r28)
    cmplwi r23, 0x0
    lfs f0, 0x8(r28)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq L_80060C40
    mr r4, r23
    addi r3, r26, 0x59d8
    bl fn_8001475C
    mr r4, r23
    addi r3, r26, 0x5a08
    bl fn_800147C0
    li r0, 0x1
    addi r3, r1, 0x14
    sth r0, lbl_80385DA4(r0)
    mr r4, r3
    addi r5, r26, 0x5a08
    bl fn_80013454
    mr r4, r28
    addi r3, r1, 0x8
    addi r5, r26, 0x5a08
    bl fn_800131C4
    b L_80060CA4
    L_80060C40:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq L_80060C8C
    addi r3, r26, 0x59d8
    bl fn_80011C68
    addi r3, r26, 0x5a08
    addi r4, r26, 0x59d8
    bl fn_800147C0
    li r0, 0x1
    addi r3, r1, 0x14
    sth r0, lbl_80385DA4(r0)
    mr r4, r3
    addi r5, r26, 0x5a08
    bl fn_80013454
    mr r4, r28
    addi r3, r1, 0x8
    addi r5, r26, 0x5a08
    bl fn_800131C4
    b L_80060CA4
    L_80060C8C:
    addi r3, r26, 0x59d8
    bl fn_80014854
    addi r3, r26, 0x5a08
    bl fn_80014854
    li r0, 0x0
    sth r0, lbl_80385DA4(r0)
    L_80060CA4:
    lha r3, 0x0(r29)
    addi r4, r26, 0xda0
    lha r0, 0x4(r29)
    fmr f1, f30
    mulli r5, r3, 0x24
    fmr f2, f31
    slwi r0, r0, 4
    addi r3, r1, 0x14
    lwzx r6, r4, r5
    addi r4, r1, 0x8
    lwz r7, 0x50(r6)
    lwz r5, 0x4c(r6)
    lwz r6, 0x58(r6)
    add r7, r7, r0
    bl fn_80063654
    fcmpo cr0, f1, f31
    bge L_80060CF8
    lwz r0, 0x14(r22)
    mtspr GQR5, r0
    li r3, 0x1
    b L_800610A8
    L_80060CF8:
    li r3, 0x3
    li r4, 0x1
    li r5, -0xf78
    bl fn_80016560
    li r25, 0x0
    addi r22, r26, 0x55a0
    mr r24, r25
    b L_80060DC0
    L_80060D18:
    lha r23, 0x0(r22)
    li r0, -0x1
    stw r0, lbl_80385D84(r0)
    li r3, 0x0
    cmpwi r23, 0x0
    stw r0, lbl_80385D88(r0)
    stw r0, lbl_80385D8C(r0)
    blt L_80060D9C
    cmpwi r23, 0x200
    bge L_80060D9C
    mulli r0, r23, 0x24
    addi r5, r26, 0xda0
    cmplwi r30, 0x0
    add r5, r5, r0
    beq L_80060D60
    lwz r0, 0xc(r5)
    cmplw r0, r30
    beq L_80060D9C
    L_80060D60:
    lha r0, 0x1a(r5)
    and r4, r0, r31
    rlwinm. r0, r4, 0, 18, 19
    bne L_80060D9C
    clrlwi. r0, r4, 20
    beq L_80060D9C
    fmr f1, f30
    lha r3, 0x18(r5)
    fmr f2, f31
    lwz r4, 0x4(r5)
    lwz r5, 0x8(r5)
    mr r6, r27
    mr r7, r28
    li r8, 0x0
    bl fn_80061478
    L_80060D9C:
    cmpwi r3, 0x0
    beq L_80060DA8
    stw r23, lbl_80385D84(r0)
    L_80060DA8:
    cmpwi r3, 0x0
    beq L_80060DB8
    li r25, 0x1
    b L_80060DCC
    L_80060DB8:
    addi r22, r22, 0x2
    addi r24, r24, 0x1
    L_80060DC0:
    lha r0, lbl_80385D80(r0)
    cmpw r24, r0
    blt L_80060D18
    L_80060DCC:
    cmplwi r29, 0x0
    beq L_80060E20
    lwz r0, lbl_80385D84(r0)
    sth r0, 0x0(r29)
    lwz r0, lbl_80385D88(r0)
    sth r0, 0x4(r29)
    lwz r0, lbl_80385D84(r0)
    cmpwi r0, 0x0
    blt L_80060E0C
    cmpwi r0, 0x200
    bge L_80060E0C
    mulli r4, r0, 0x24
    addi r3, r26, 0xda0
    lwzx r0, r3, r4
    cmplwi r0, 0x0
    bne L_80060E14
    L_80060E0C:
    li r0, -0x1
    b L_80060E1C
    L_80060E14:
    add r3, r3, r4
    lha r0, 0x20(r3)
    L_80060E1C:
    sth r0, 0x2(r29)
    L_80060E20:
    li r3, 0x3
    li r4, 0x1
    bl fn_80016388
    mr r3, r25
    b L_800610A8
    L_80060E34:
    li r3, 0x3
    li r4, 0x1
    li r5, -0xf78
    bl fn_80016560
    li r24, 0x0
    addi r22, r26, 0x55a0
    mr r25, r24
    b L_80060EFC
    L_80060E54:
    lha r23, 0x0(r22)
    li r0, -0x1
    stw r0, lbl_80385D84(r0)
    li r3, 0x0
    cmpwi r23, 0x0
    stw r0, lbl_80385D88(r0)
    stw r0, lbl_80385D8C(r0)
    blt L_80060ED8
    cmpwi r23, 0x200
    bge L_80060ED8
    mulli r0, r23, 0x24
    addi r5, r26, 0xda0
    cmplwi r30, 0x0
    add r5, r5, r0
    beq L_80060E9C
    lwz r0, 0xc(r5)
    cmplw r0, r30
    beq L_80060ED8
    L_80060E9C:
    lha r0, 0x1a(r5)
    and r4, r0, r31
    rlwinm. r0, r4, 0, 18, 19
    bne L_80060ED8
    clrlwi. r0, r4, 20
    beq L_80060ED8
    fmr f1, f30
    lha r3, 0x18(r5)
    fmr f2, f31
    lwz r4, 0x4(r5)
    lwz r5, 0x8(r5)
    mr r6, r27
    mr r7, r28
    li r8, 0x0
    bl fn_80061478
    L_80060ED8:
    cmpwi r3, 0x0
    beq L_80060EE4
    stw r23, lbl_80385D84(r0)
    L_80060EE4:
    cmpwi r3, 0x0
    beq L_80060EF4
    li r24, 0x1
    b L_80060F08
    L_80060EF4:
    addi r22, r22, 0x2
    addi r25, r25, 0x1
    L_80060EFC:
    lha r0, lbl_80385D80(r0)
    cmpw r25, r0
    blt L_80060E54
    L_80060F08:
    cmplwi r29, 0x0
    beq L_80060F5C
    lwz r0, lbl_80385D84(r0)
    sth r0, 0x0(r29)
    lwz r0, lbl_80385D88(r0)
    sth r0, 0x4(r29)
    lwz r0, lbl_80385D84(r0)
    cmpwi r0, 0x0
    blt L_80060F48
    cmpwi r0, 0x200
    bge L_80060F48
    mulli r4, r0, 0x24
    addi r3, r26, 0xda0
    lwzx r0, r3, r4
    cmplwi r0, 0x0
    bne L_80060F50
    L_80060F48:
    li r0, -0x1
    b L_80060F58
    L_80060F50:
    add r3, r3, r4
    lha r0, 0x20(r3)
    L_80060F58:
    sth r0, 0x2(r29)
    L_80060F5C:
    li r3, 0x3
    li r4, 0x1
    bl fn_80016388
    mr r3, r24
    b L_800610A8
    L_80060F70:
    li r3, 0x3
    li r4, 0x1
    li r5, -0xf78
    bl fn_80016560
    li r24, 0x0
    addi r22, r26, 0x55a0
    mr r25, r24
    b L_80061038
    L_80060F90:
    lha r23, 0x0(r22)
    li r0, -0x1
    stw r0, lbl_80385D84(r0)
    li r3, 0x0
    cmpwi r23, 0x0
    stw r0, lbl_80385D88(r0)
    stw r0, lbl_80385D8C(r0)
    blt L_80061014
    cmpwi r23, 0x200
    bge L_80061014
    mulli r0, r23, 0x24
    addi r5, r26, 0xda0
    cmplwi r30, 0x0
    add r5, r5, r0
    beq L_80060FD8
    lwz r0, 0xc(r5)
    cmplw r0, r30
    beq L_80061014
    L_80060FD8:
    lha r0, 0x1a(r5)
    and r4, r0, r31
    rlwinm. r0, r4, 0, 18, 19
    bne L_80061014
    clrlwi. r0, r4, 20
    beq L_80061014
    fmr f1, f30
    lha r3, 0x18(r5)
    fmr f2, f31
    lwz r4, 0x4(r5)
    lwz r5, 0x8(r5)
    mr r6, r27
    mr r7, r28
    li r8, 0x0
    bl fn_80061478
    L_80061014:
    cmpwi r3, 0x0
    beq L_80061020
    stw r23, lbl_80385D84(r0)
    L_80061020:
    cmpwi r3, 0x0
    beq L_80061030
    li r24, 0x1
    b L_80061044
    L_80061030:
    addi r22, r22, 0x2
    addi r25, r25, 0x1
    L_80061038:
    lha r0, lbl_80385D80(r0)
    cmpw r25, r0
    blt L_80060F90
    L_80061044:
    cmplwi r29, 0x0
    beq L_80061098
    lwz r0, lbl_80385D84(r0)
    sth r0, 0x0(r29)
    lwz r0, lbl_80385D88(r0)
    sth r0, 0x4(r29)
    lwz r0, lbl_80385D84(r0)
    cmpwi r0, 0x0
    blt L_80061084
    cmpwi r0, 0x200
    bge L_80061084
    mulli r4, r0, 0x24
    addi r3, r26, 0xda0
    lwzx r0, r3, r4
    cmplwi r0, 0x0
    bne L_8006108C
    L_80061084:
    li r0, -0x1
    b L_80061094
    L_8006108C:
    add r3, r3, r4
    lha r0, 0x20(r3)
    L_80061094:
    sth r0, 0x2(r29)
    L_80061098:
    li r3, 0x3
    li r4, 0x1
    bl fn_80016388
    mr r3, r24
    L_800610A8:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lmw r22, 0x28(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
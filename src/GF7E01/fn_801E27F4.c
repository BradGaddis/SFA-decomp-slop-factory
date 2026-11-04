#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_801E3C5C[];
extern u8 lbl_8021B150[];
extern u8 lbl_802981A8[];
extern u8 lbl_8037F040[];
extern void fn_801CBF9C(void);
extern void fn_801CEA70(void);
extern void fn_801D5DC8(void);
extern void fn_801D76D0(void);
extern void fn_801E0538(void);
extern void fn_801E3664(void);
extern void fn_801E3E14(void);
extern void fn_801E420C(void);

asm void fn_801E27F4(void) {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    lis r7, lbl_802981A8@ha
    lis r6, lbl_8037F040@ha
    stw r0, 0xe4(r1)
    lis r5, lbl_8021B150@ha
    stmw r14, 0x98(r1)
    mr r16, r4
    mr r15, r3
    addi r29, r7, lbl_802981A8@l
    addi r30, r6, lbl_8037F040@l
    addi r31, r5, lbl_8021B150@l
    lwz r0, 0x14(r4)
    lwz r21, 0x0(r4)
    lwz r18, 0x10(r4)
    cmpwi r0, 0x0
    lwz r4, 0x8(r4)
    lwz r17, 0xc(r16)
    stw r4, 0x94(r1)
    lwz r3, 0x4(r16)
    bgt L_801E284C
    li r0, 0x1
    L_801E284C:
    cmpwi r21, 0x2
    bne L_801E288C
    srawi r4, r3, 3
    li r3, 0x0
    addze r4, r4
    stw r3, 0x60(r30)
    srawi r4, r4, 11
    addze r4, r4
    stw r3, 0x5c(r30)
    slwi r4, r4, 11
    mullw r0, r0, r4
    stw r3, 0x58(r30)
    stw r3, 0x48(r30)
    stw r3, 0x4c(r30)
    stw r0, 0x64(r30)
    b L_801E2930
    L_801E288C:
    cmpwi r21, 0x3
    bne L_801E28DC
    srawi r4, r3, 3
    li r3, 0x0
    addze r4, r4
    stw r3, 0x60(r30)
    srawi r4, r4, 11
    addze r5, r4
    stw r3, 0x58(r30)
    slwi r6, r5, 11
    mullw r4, r0, r6
    extrwi r0, r5, 1, 11
    stw r3, 0x48(r30)
    add r0, r0, r6
    stw r3, 0x4c(r30)
    srawi r3, r0, 1
    addi r0, r3, 0x800
    stw r4, 0x64(r30)
    stw r0, 0x5c(r30)
    b L_801E2930
    L_801E28DC:
    srawi r4, r3, 3
    lis r3, 0x1
    addze r4, r4
    li r6, 0x0
    srawi r4, r4, 11
    subi r3, r3, 0x3e40
    addze r8, r4
    li r5, 0x5dcc
    slwi r9, r8, 11
    li r4, 0x5f0c
    mullw r7, r0, r9
    extrwi r0, r8, 1, 11
    stw r6, 0x60(r30)
    add r0, r0, r9
    stw r5, 0x58(r30)
    srawi r5, r0, 1
    addi r0, r5, 0x800
    stw r7, 0x64(r30)
    stw r0, 0x5c(r30)
    stw r4, 0x48(r30)
    stw r3, 0x4c(r30)
    L_801E2930:
    lwz r0, 0x0(r30)
    cmpwi r0, 0x0
    beq L_801E294C
    li r0, 0x0
    stw r0, 0x54(r30)
    stw r0, 0x50(r30)
    b L_801E29F4
    L_801E294C:
    lwz r0, 0x24(r16)
    lwz r14, 0x10(r16)
    cmpwi r0, 0x4
    lwz r20, 0x8(r16)
    lwz r19, 0xc(r16)
    bge L_801E296C
    cmpwi r0, 0x0
    bge L_801E2978
    L_801E296C:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
    L_801E2978:
    addi r3, r20, 0xf
    addi r0, r19, 0xf
    srawi r3, r3, 4
    addze r3, r3
    slwi r6, r3, 4
    srawi r0, r0, 4
    addze r5, r0
    extrwi r0, r3, 1, 4
    addi r3, r6, 0x1f
    srawi r4, r3, 5
    slwi r7, r5, 4
    extrwi r3, r5, 1, 4
    add r0, r0, r6
    addze r5, r4
    add r3, r3, r7
    srawi r4, r3, 1
    slwi r5, r5, 5
    srawi r3, r0, 1
    addi r0, r3, 0x1f
    srawi r0, r0, 5
    addze r0, r0
    slwi r0, r0, 5
    mullw r0, r4, r0
    slwi r3, r0, 1
    mullw r0, r7, r5
    addi r3, r3, 0x20
    add r3, r0, r3
    mullw r0, r14, r3
    slwi r3, r3, 1
    stw r3, 0x54(r30)
    stw r0, 0x50(r30)
    L_801E29F4:
    lwz r0, 0x210(r15)
    lwz r4, 0x58(r30)
    lwz r3, 0x5c(r30)
    cmpwi r0, 0x20
    lwz r0, 0x60(r30)
    add r3, r3, r4
    addi r14, r3, 0x20
    add r14, r0, r14
    blt L_801E2A2C
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r28, 0x0
    b L_801E2AC0
    L_801E2A2C:
    cmpwi r14, 0x0
    bge L_801E2A3C
    li r28, 0x0
    b L_801E2AC0
    L_801E2A3C:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2A80
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r14
    cmplw r3, r0
    ble L_801E2A64
    li r3, 0x0
    b L_801E2A98
    L_801E2A64:
    lwz r3, 0x208(r15)
    add r0, r3, r14
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r14
    stw r0, 0x20c(r15)
    b L_801E2A98
    L_801E2A80:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r14
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2A98:
    cmplwi r3, 0x0
    beq L_801E2ABC
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2ABC:
    mr r28, r3
    L_801E2AC0:
    lwz r0, 0x210(r15)
    lwz r3, 0x64(r30)
    cmpwi r0, 0x20
    addi r14, r3, 0x40
    blt L_801E2AE8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r27, 0x0
    b L_801E2B7C
    L_801E2AE8:
    cmpwi r14, 0x0
    bge L_801E2AF8
    li r27, 0x0
    b L_801E2B7C
    L_801E2AF8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2B3C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r14
    cmplw r3, r0
    ble L_801E2B20
    li r3, 0x0
    b L_801E2B54
    L_801E2B20:
    lwz r3, 0x208(r15)
    add r0, r3, r14
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r14
    stw r0, 0x20c(r15)
    b L_801E2B54
    L_801E2B3C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r14
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2B54:
    cmplwi r3, 0x0
    beq L_801E2B78
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2B78:
    mr r27, r3
    L_801E2B7C:
    mr r3, r15
    mr r4, r16
    addi r5, r1, 0x8
    bl fn_801E3664
    lwz r0, 0x24(r16)
    mr r14, r3
    lwz r19, 0x10(r16)
    li r26, 0x0
    cmpwi r0, 0x4
    lwz r22, 0x8(r16)
    lwz r20, 0xc(r16)
    bge L_801E2BB4
    cmpwi r0, 0x0
    bge L_801E2BC0
    L_801E2BB4:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
    L_801E2BC0:
    addi r0, r22, 0xf
    lwz r3, 0x0(r30)
    srawi r4, r0, 4
    addi r0, r20, 0xf
    addze r4, r4
    cmpwi r3, 0x0
    slwi r7, r4, 4
    srawi r0, r0, 4
    addze r5, r0
    extrwi r4, r4, 1, 4
    addi r0, r7, 0x1f
    srawi r6, r0, 5
    slwi r0, r5, 4
    extrwi r5, r5, 1, 4
    add r4, r4, r7
    addze r6, r6
    add r5, r5, r0
    srawi r5, r5, 1
    slwi r6, r6, 5
    srawi r4, r4, 1
    addi r4, r4, 0x1f
    srawi r4, r4, 5
    addze r4, r4
    slwi r4, r4, 5
    mullw r4, r5, r4
    slwi r4, r4, 1
    mullw r0, r0, r6
    addi r22, r4, 0x20
    add r22, r0, r22
    beq L_801E2C94
    addi r0, r19, 0x2
    cmpw r3, r0
    blt L_801E2C50
    lwz r0, 0x4(r30)
    cmpw r0, r22
    bge L_801E2C58
    L_801E2C50:
    li r26, -0x1
    b L_801E2D74
    L_801E2C58:
    addi r3, r30, 0x8
    addi r4, r1, 0x10
    mtctr r19
    cmpwi r19, 0x0
    ble L_801E2D74
    L_801E2C6C:
    lwz r0, 0x8(r3)
    stw r0, 0x0(r4)
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne L_801E2C84
    li r26, -0x1
    L_801E2C84:
    addi r3, r3, 0x4
    addi r4, r4, 0x4
    bdnz L_801E2C6C
    b L_801E2D74
    L_801E2C94:
    addi r20, r1, 0x10
    li r23, 0x0
    b L_801E2D6C
    L_801E2CA0:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E2CC0
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2D50
    L_801E2CC0:
    cmpwi r22, 0x0
    bge L_801E2CD0
    li r3, 0x0
    b L_801E2D50
    L_801E2CD0:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2D14
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r22
    cmplw r3, r0
    ble L_801E2CF8
    li r3, 0x0
    b L_801E2D2C
    L_801E2CF8:
    lwz r3, 0x208(r15)
    add r0, r3, r22
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r22
    stw r0, 0x20c(r15)
    b L_801E2D2C
    L_801E2D14:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r22
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2D2C:
    cmplwi r3, 0x0
    beq L_801E2D50
    lwz r0, 0x210(r15)
    slwi r4, r0, 2
    addi r0, r4, 0x214
    stwx r3, r15, r0
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2D50:
    stw r3, 0x0(r20)
    lwz r0, 0x0(r20)
    cmplwi r0, 0x0
    bne L_801E2D64
    li r26, -0x1
    L_801E2D64:
    addi r20, r20, 0x4
    addi r23, r23, 0x1
    L_801E2D6C:
    cmpw r23, r19
    blt L_801E2CA0
    L_801E2D74:
    cmpwi r21, 0x4
    beq L_801E2D98
    bge L_801E2D98
    cmpwi r21, 0x2
    bge L_801E2D90
    b L_801E2D98
    b L_801E2D98
    L_801E2D90:
    li r0, 0x0
    b L_801E2D9C
    L_801E2D98:
    li r0, 0x1
    L_801E2D9C:
    cmpwi r0, 0x1
    bne L_801E2F18
    lwz r0, 0x210(r15)
    lwz r19, 0x48(r30)
    cmpwi r0, 0x20
    blt L_801E2DC8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2E58
    L_801E2DC8:
    cmpwi r19, 0x0
    bge L_801E2DD8
    li r3, 0x0
    b L_801E2E58
    L_801E2DD8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2E1C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r19
    cmplw r3, r0
    ble L_801E2E00
    li r3, 0x0
    b L_801E2E34
    L_801E2E00:
    lwz r3, 0x208(r15)
    add r0, r3, r19
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r19
    stw r0, 0x20c(r15)
    b L_801E2E34
    L_801E2E1C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r19
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2E34:
    cmplwi r3, 0x0
    beq L_801E2E58
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2E58:
    lwz r0, 0x210(r15)
    mr r20, r3
    lwz r19, 0x4c(r30)
    cmpwi r0, 0x20
    blt L_801E2E80
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2F10
    L_801E2E80:
    cmpwi r19, 0x0
    bge L_801E2E90
    li r3, 0x0
    b L_801E2F10
    L_801E2E90:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2ED4
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r19
    cmplw r3, r0
    ble L_801E2EB8
    li r3, 0x0
    b L_801E2EEC
    L_801E2EB8:
    lwz r3, 0x208(r15)
    add r0, r3, r19
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r19
    stw r0, 0x20c(r15)
    b L_801E2EEC
    L_801E2ED4:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r19
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2EEC:
    cmplwi r3, 0x0
    beq L_801E2F10
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2F10:
    mr r19, r3
    b L_801E2F20
    L_801E2F18:
    li r20, 0x0
    li r19, 0x0
    L_801E2F20:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E2F40
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r25, 0x0
    b L_801E2FC4
    L_801E2F40:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2F84
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x800
    cmplw r3, r0
    ble L_801E2F68
    li r3, 0x0
    b L_801E2F9C
    L_801E2F68:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x800
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x800
    stw r0, 0x20c(r15)
    b L_801E2F9C
    L_801E2F84:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x800
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E2F9C:
    cmplwi r3, 0x0
    beq L_801E2FC0
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E2FC0:
    mr r25, r3
    L_801E2FC4:
    lwz r0, 0x210(r15)
    li r3, 0x4000
    cmpwi r0, 0x20
    blt L_801E2FE8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r24, 0x0
    b L_801E307C
    L_801E2FE8:
    cmpwi r3, 0x0
    bge L_801E2FF8
    li r24, 0x0
    b L_801E307C
    L_801E2FF8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E303C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x4000
    cmplw r3, r0
    ble L_801E3020
    li r3, 0x0
    b L_801E3054
    L_801E3020:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x4000
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x4000
    stw r0, 0x20c(r15)
    b L_801E3054
    L_801E303C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x4000
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E3054:
    cmplwi r3, 0x0
    beq L_801E3078
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E3078:
    mr r24, r3
    L_801E307C:
    lwz r0, 0x210(r15)
    li r3, 0x700
    cmpwi r0, 0x20
    blt L_801E30A0
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r23, 0x0
    b L_801E3134
    L_801E30A0:
    cmpwi r3, 0x0
    bge L_801E30B0
    li r23, 0x0
    b L_801E3134
    L_801E30B0:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E30F4
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x700
    cmplw r3, r0
    ble L_801E30D8
    li r3, 0x0
    b L_801E310C
    L_801E30D8:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x700
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x700
    stw r0, 0x20c(r15)
    b L_801E310C
    L_801E30F4:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x700
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E310C:
    cmplwi r3, 0x0
    beq L_801E3130
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E3130:
    mr r23, r3
    L_801E3134:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E3154
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r22, 0x0
    b L_801E31D8
    L_801E3154:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E3198
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x100
    cmplw r3, r0
    ble L_801E317C
    li r3, 0x0
    b L_801E31B0
    L_801E317C:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x100
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x100
    stw r0, 0x20c(r15)
    b L_801E31B0
    L_801E3198:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x100
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E31B0:
    cmplwi r3, 0x0
    beq L_801E31D4
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
    L_801E31D4:
    mr r22, r3
    L_801E31D8:
    cmplwi r28, 0x0
    beq L_801E3218
    cmplwi r27, 0x0
    beq L_801E3218
    cmpwi r14, 0x0
    bne L_801E3218
    cmpwi r26, 0x0
    bne L_801E3218
    cmplwi r25, 0x0
    beq L_801E3218
    cmplwi r24, 0x0
    beq L_801E3218
    cmplwi r22, 0x0
    beq L_801E3218
    cmplwi r23, 0x0
    bne L_801E328C
    L_801E3218:
    addi r3, r31, 0x444
    crxor 6, 6, 6
    bl fn_801E0538
    li r17, 0x0
    mr r14, r17
    L_801E322C:
    subfic r0, r17, 0x1f
    slwi r3, r0, 2
    addi r18, r3, 0x214
    lwzx r16, r15, r18
    cmplwi r16, 0x0
    beq L_801E3278
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    bne L_801E3268
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r16
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E3268:
    lwz r3, 0x210(r15)
    subi r0, r3, 0x1
    stw r0, 0x210(r15)
    stwx r14, r15, r18
    L_801E3278:
    addi r17, r17, 0x1
    cmpwi r17, 0x20
    blt L_801E322C
    li r3, 0x0
    b L_801E3650
    L_801E328C:
    cmpwi r21, 0x4
    beq L_801E32B0
    bge L_801E32B0
    cmpwi r21, 0x2
    bge L_801E32A8
    b L_801E32B0
    b L_801E32B0
    L_801E32A8:
    li r0, 0x0
    b L_801E32B4
    L_801E32B0:
    li r0, 0x1
    L_801E32B4:
    cmpwi r0, 0x1
    bne L_801E3340
    cmplwi r20, 0x0
    beq L_801E32CC
    cmplwi r19, 0x0
    bne L_801E3340
    L_801E32CC:
    addi r3, r31, 0x460
    crxor 6, 6, 6
    bl fn_801E0538
    li r17, 0x0
    mr r14, r17
    L_801E32E0:
    subfic r0, r17, 0x1f
    slwi r3, r0, 2
    addi r18, r3, 0x214
    lwzx r16, r15, r18
    cmplwi r16, 0x0
    beq L_801E332C
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    bne L_801E331C
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r16
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
    L_801E331C:
    lwz r3, 0x210(r15)
    subi r0, r3, 0x1
    stw r0, 0x210(r15)
    stwx r14, r15, r18
    L_801E332C:
    addi r17, r17, 0x1
    cmpwi r17, 0x20
    blt L_801E32E0
    li r3, 0x0
    b L_801E3650
    L_801E3340:
    addi r0, r27, 0x3f
    cmpwi r21, 0x2
    clrrwi r0, r0, 6
    addi r6, r29, 0x110
    stw r0, 0x68(r30)
    addi r4, r29, 0x134
    li r5, 0x0
    lwz r3, 0x8(r16)
    lwz r0, 0xc(r16)
    srwi r7, r3, 31
    add r8, r7, r3
    srwi r7, r0, 31
    srawi r8, r8, 1
    stw r3, 0x8(r6)
    addi r8, r8, 0x1f
    add r7, r7, r0
    srawi r8, r8, 5
    stw r0, 0xc(r6)
    addze r8, r8
    slwi r8, r8, 5
    srawi r7, r7, 1
    stw r8, 0x110(r29)
    stw r7, 0x4(r6)
    stw r5, 0x10(r6)
    stw r3, 0x14(r6)
    stw r0, 0x18(r6)
    stw r18, 0x1c(r6)
    stw r5, 0x20(r6)
    stw r20, 0x8(r4)
    stw r19, 0x18(r4)
    beq L_801E3428
    bge L_801E33CC
    cmpwi r21, 0x1
    bge L_801E33D8
    b L_801E34C0
    L_801E33CC:
    cmpwi r21, 0x4
    bge L_801E34C0
    b L_801E3474
    L_801E33D8:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0x40
    mtctr r0
    L_801E33E8:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E33E8
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x68(r30)
    stw r0, 0x1d8(r15)
    lwz r3, 0x150(r29)
    lwz r0, 0x64(r30)
    subf r0, r3, r0
    stw r0, 0x1dc(r15)
    lwz r0, 0x150(r29)
    stw r0, 0x1e0(r15)
    b L_801E34C0
    L_801E3428:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0x84
    mtctr r0
    L_801E3438:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E3438
    lwz r3, 0x4(r4)
    li r0, 0x800
    stw r3, 0x4(r5)
    lwz r3, 0x68(r30)
    stw r3, 0x1d8(r15)
    lwz r3, 0x64(r30)
    subi r3, r3, 0x800
    stw r3, 0x1dc(r15)
    stw r0, 0x1e0(r15)
    b L_801E34C0
    L_801E3474:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0xc8
    mtctr r0
    L_801E3484:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E3484
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x68(r30)
    stw r0, 0x1d8(r15)
    lwz r3, 0x150(r29)
    lwz r0, 0x64(r30)
    subf r0, r3, r0
    stw r0, 0x1dc(r15)
    lwz r0, 0x150(r29)
    stw r0, 0x1e0(r15)
    L_801E34C0:
    lwz r3, 0x60(r30)
    lwz r4, 0x150(r29)
    cmpwi r3, 0x0
    stw r4, 0x78(r1)
    beq L_801E34E8
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r0, r3
    stw r0, 0x60(r30)
    L_801E34E8:
    lwz r0, 0x24(r16)
    cmpwi r0, 0x2
    beq L_801E3524
    bge L_801E3508
    cmpwi r0, 0x0
    beq L_801E3514
    bge L_801E351C
    b L_801E3534
    L_801E3508:
    cmpwi r0, 0x4
    bge L_801E3534
    b L_801E352C
    L_801E3514:
    li r9, 0x3
    b L_801E3544
    L_801E351C:
    li r9, 0x1
    b L_801E3544
    L_801E3524:
    li r9, 0x2
    b L_801E3544
    L_801E352C:
    li r9, 0x3
    b L_801E3544
    L_801E3534:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
    li r9, 0x3
    L_801E3544:
    lwz r0, 0x58(r30)
    li r6, 0x4000
    lwz r8, 0x60(r30)
    addi r3, r29, 0x110
    lwz r7, 0x5c(r30)
    addi r4, r1, 0x8
    stw r0, 0x60(r1)
    addi r5, r1, 0x10
    lwz r0, 0x94(r1)
    stw r28, 0x54(r1)
    stw r8, 0x58(r1)
    stw r7, 0x5c(r1)
    stw r18, 0x7c(r1)
    stw r0, 0x80(r1)
    stw r17, 0x84(r1)
    stw r9, 0x88(r1)
    stw r24, 0x8c(r1)
    stw r6, 0x90(r1)
    bl fn_801D5DC8
    cmpwi r21, 0x1
    beq L_801E35A0
    blt L_801E35A8
    b L_801E35A8
    L_801E35A0:
    addi r3, r29, 0x134
    bl fn_801CBF9C
    L_801E35A8:
    addi r3, r1, 0x50
    li r4, 0x0
    bl fn_801D76D0
    mr. r14, r3
    bne L_801E35D8
    li r3, -0x131
    bl fn_801E3E14
    addi r3, r31, 0x47c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E3650
    L_801E35D8:
    lis r4, fn_801E3C5C@ha
    mr r5, r15
    addi r4, r4, fn_801E3C5C@l
    bl fn_801CEA70
    cmpwi r3, 0x0
    beq L_801E360C
    li r3, -0x12f
    bl fn_801E3E14
    addi r3, r31, 0x4a8
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E3650
    L_801E360C:
    stw r22, 0x1b8(r15)
    li r0, 0x100
    li r6, 0x40
    li r5, 0x0
    stw r0, 0x1bc(r15)
    addi r7, r15, 0x164
    addi r4, r25, 0x40
    li r0, 0x7c0
    stw r25, 0x180(r15)
    mr r3, r14
    stw r6, 0x184(r15)
    stw r5, 0x188(r15)
    stw r5, 0x18c(r15)
    stw r4, 0x164(r15)
    stw r0, 0x168(r15)
    stw r6, 0x16c(r15)
    stw r7, 0x17c(r15)
    L_801E3650:
    lmw r14, 0x98(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

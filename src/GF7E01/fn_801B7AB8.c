#include "types.h"

extern void fn_801B4FC4(void);
extern void fn_801BBB6C(void);
extern void fn_801B4644(void);
extern void fn_801DF584(void);
extern void fn_801DF4C0(void);
extern void fn_801B50F4(void);
extern void fn_801B72E4(void);
extern void fn_801B532C(void);
extern void fn_801BB940(void);
extern void fn_801B2768(void);
extern void fn_801BD060(void);
extern void fn_801B305C(void);
extern void fn_801B0AEC(void);
extern void fn_801B09E8(void);
extern void fn_801BE2F8(void);
extern M2C_UNK lbl_8021A188;
extern M2C_UNK lbl_8036A698;

asm void fn_801B7AB8(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_8021A188@ha
    li r7, 0x380
    stw r0, 0x34(r1)
    lis r6, lbl_8036A698@ha
    stmw r26, 0x18(r1)
    addi r31, r5, lbl_8021A188@l
    mr r28, r3
    clrlwi. r5, r7, 27
    addi r30, r6, lbl_8036A698@l
    addi r3, r31, 0x0
    mr r29, r4
    li r27, 0x1380
    stw r3, 0x470(r30)
    beq L_801B7B0C
    lis r4, 0xff04
    li r3, 0x0
    subi r4, r4, 0xfa
    bl fn_801B4FC4
    b L_801B7BBC
L_801B7B0C:
    bl fn_801BBB6C
    cmpwi r3, 0x0
    beq L_801B7B2C
    lis r4, 0xff04
    li r3, 0x0
    subi r4, r4, 0xfd
    bl fn_801B4FC4
    b L_801B7BBC
L_801B7B2C:
    cmplwi r27, 0x2000
    ble L_801B7B48
    lis r4, 0xff04
    li r3, 0x0
    subi r4, r4, 0xff
    bl fn_801B4FC4
    b L_801B7BBC
L_801B7B48:
    addi r3, r31, 0x54
    lwz r3, 0x40(r3)
    subis r3, r3, 0x5a5a
    cmplwi r3, 0x5a5a
    beq L_801B7B70
    lis r4, 0xff04
    li r3, 0x0
    subi r4, r4, 0xfe
    bl fn_801B4FC4
    b L_801B7BBC
L_801B7B70:
    addi r3, r31, 0xa8
    li r4, 0x1378
    li r5, 0x80
    bl fn_801B4644
    cmpwi r3, 0x0
    beq L_801B7B9C
    lis r4, 0xff04
    li r3, 0x0
    subi r4, r4, 0xf9
    bl fn_801B4FC4
    b L_801B7BBC
L_801B7B9C:
    lbz r3, 0xa4(r31)
    cmplwi r3, 0x1
    beq L_801B7BB8
L_801B7BA8:
    li r12, -0x1
    mtctr r12
    bctrl
    b L_801B7BA8
L_801B7BB8:
    li r3, 0x0
L_801B7BBC:
    cmpwi r3, 0x0
    beq L_801B7BD8
    addis r4, r3, 0xfd
    cmplwi r4, 0xff05
    bne L_801B7BD4
    b L_801B7E1C
L_801B7BD4:
    b L_801B7BD4
L_801B7BD8:
    mfspr r0, 920
    lwz r3, 0x0(r30)
    stw r0, 0x8(r1)
    cmpwi r3, 0x0
    bne L_801B7BF4
    rlwinm r3, r0, 0, 4, 2
    stw r3, 0x8(r1)
L_801B7BF4:
    addi r4, r30, 0x414
    lwz r5, 0x8(r1)
    lwz r3, 0x44(r4)
    mr r6, r29
    stw r5, 0x48(r4)
    cmpwi r3, 0x0
    beq L_801B7C14
    oris r6, r29, 0x200
L_801B7C14:
    addi r4, r6, 0x1f
    slwi r3, r28, 13
    clrrwi r26, r4, 5
    li r4, 0x0
    addi r5, r3, 0x2000
    mr r3, r26
    srwi r5, r5, 2
    bl fn_801DF584
    addi r3, r30, 0x414
    lwz r3, 0x48(r3)
    mulli r4, r28, 0x1380
    rlwinm. r3, r3, 0, 3, 3
    add r27, r26, r4
    addi r29, r27, 0x3a0
    beq L_801B7C6C
    li r3, 0xe3
    li r4, 0x0
    mtctr r3
L_801B7C5C:
    dcbi r29, r4
    dcbz_l r29, r4
    addi r4, r4, 0x20
    bdnz L_801B7C5C
L_801B7C6C:
    addi r3, r30, 0x414
    addi r4, r31, 0x54
    li r5, 0x10
    bl fn_801DF4C0
    addi r3, r30, 0x414
    stw r27, 0x4c(r3)
    stw r29, 0x50(r3)
    stw r28, 0x54(r3)
    stw r26, 0x58(r3)
    bl fn_801B50F4
    bl fn_801B72E4
    bl fn_801B532C
    mr r4, r29
    addi r3, r29, 0x12b0
    bl fn_801BB940
    mr r3, r29
    bl fn_801B2768
    bl fn_801BD060
    bl fn_801B305C
    li r3, 0x30
    addi r5, r30, 0x4
    li r4, 0x0
    mtctr r3
L_801B7CC8:
    stb r4, 0x0(r5)
    stb r4, 0x1(r5)
    stb r4, 0x2(r5)
    stb r4, 0x3(r5)
    stb r4, 0x4(r5)
    stb r4, 0x5(r5)
    stb r4, 0x6(r5)
    stb r4, 0x7(r5)
    addi r5, r5, 0x8
    bdnz L_801B7CC8
    li r3, 0x20
    li r4, 0x0
    mtctr r3
L_801B7CFC:
    stb r4, 0x0(r5)
    addi r4, r4, 0x1
    stb r4, 0x1(r5)
    addi r4, r4, 0x1
    stb r4, 0x2(r5)
    addi r4, r4, 0x1
    stb r4, 0x3(r5)
    addi r4, r4, 0x1
    stb r4, 0x4(r5)
    addi r4, r4, 0x1
    stb r4, 0x5(r5)
    addi r4, r4, 0x1
    stb r4, 0x6(r5)
    addi r4, r4, 0x1
    stb r4, 0x7(r5)
    addi r5, r5, 0x8
    addi r4, r4, 0x1
    bdnz L_801B7CFC
    li r3, 0x30
    li r4, 0xff
    mtctr r3
L_801B7D50:
    stb r4, 0x0(r5)
    stb r4, 0x1(r5)
    stb r4, 0x2(r5)
    stb r4, 0x3(r5)
    stb r4, 0x4(r5)
    stb r4, 0x5(r5)
    stb r4, 0x6(r5)
    stb r4, 0x7(r5)
    addi r5, r5, 0x8
    bdnz L_801B7D50
    addi r4, r30, 0x4
    addic. r3, r29, 0x1860
    addi r3, r4, 0x180
    stw r3, 0x404(r30)
    beq L_801B7DA0
    addi r3, r29, 0x1860
    li r5, 0x100
    bl fn_801DF4C0
    addi r3, r29, 0x19e0
    stw r3, 0x404(r30)
L_801B7DA0:
    addi r3, r30, 0x414
    li r5, 0x1
    lwz r4, 0x54(r3)
    lwz r6, 0x58(r3)
    cmpwi r4, 0x0
    ble L_801B7E08
    srwi. r3, r4, 3
    mtctr r3
    beq L_801B7DF8
L_801B7DC4:
    stw r5, 0x188(r6)
    stw r5, 0x1508(r6)
    stw r5, 0x2888(r6)
    stw r5, 0x3c08(r6)
    stw r5, 0x4f88(r6)
    stw r5, 0x6308(r6)
    stw r5, 0x7688(r6)
    addi r6, r6, 0x7500
    stw r5, 0x1508(r6)
    addi r6, r6, 0x2700
    bdnz L_801B7DC4
    andi. r4, r4, 0x7
    beq L_801B7E08
L_801B7DF8:
    mtctr r4
L_801B7DFC:
    stw r5, 0x188(r6)
    addi r6, r6, 0x1380
    bdnz L_801B7DFC
L_801B7E08:
    bl fn_801B0AEC
    addi r3, r29, 0x1160
    bl fn_801B09E8
    bl fn_801BE2F8
    li r3, 0x0
L_801B7E1C:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

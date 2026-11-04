#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_11_data_12D0[];
extern u8 lbl_11_rodata_1480[];
extern u8 lbl_11_rodata_1484[];
extern u8 lbl_11_rodata_1488[];
extern u8 lbl_802A2B60[];
extern u8 lbl_80386450[];
extern void fn_11_31560(void);
extern void fn_11_31B1C(void);
extern void fn_11_32010(void);
extern void fn_11_34784(void);
extern void fn_11_3499C(void);
extern void fn_11_3569C(void);
extern void fn_8001DBB8(void);
extern void fn_80036DC8(void);
extern void fn_800C2A5C(void);
extern void fn_801048D4(void);
extern void fn_8010C3C4(void);
extern void fn_8010C6BC(void);

asm void fn_11_30704(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r4, 0x34(r3)
    cmplwi r4, 0xa
    bgt L_00031130
    lis r3, jumptable_11_data_12D0@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_11_data_12D0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_80386450@ha
    lwz r0, lbl_80386450@l(r3)
    cmplwi r0, 0x0
    bne L_00030764
    li r0, 0xa
    stw r0, 0x34(r31)
    b L_00031130
    L_00030764:
    li r0, 0x1
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_802A2B60@ha
    addi r29, r3, lbl_802A2B60@l
    lbz r0, 0x142(r29)
    cmplwi r0, 0x3
    blt L_00031130
    lbz r0, 0x13c(r29)
    cmplwi r0, 0x1e
    bne L_000307DC
    lis r3, lbl_80386450@ha
    addi r30, r3, lbl_80386450@l
    L_00030798:
    lwz r0, 0x0(r30)
    li r28, 0x0
    cmplwi r0, 0x0
    beq L_000307D4
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    bl fn_11_32010
    lwz r4, 0x0(r30)
    mr r28, r3
    mr r3, r31
    li r5, 0x2
    lbz r4, 0xc4(r4)
    bl fn_11_32010
    add r28, r28, r3
    L_000307D4:
    cmpwi r28, 0x0
    bne L_00030798
    L_000307DC:
    li r3, 0x0
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_00031130
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    lbz r0, 0xc4(r3)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    bne L_0003080C
    bl fn_11_31B1C
    L_0003080C:
    lbz r3, 0x13c(r29)
    bl fn_8010C6BC
    bl fn_8010C3C4
    li r0, 0x2
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bgt L_00031130
    lis r3, lbl_80386450@ha
    addi r30, r3, lbl_80386450@l
    L_00030840:
    lwz r0, 0x0(r30)
    li r28, 0x0
    cmplwi r0, 0x0
    beq L_0003087C
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    bl fn_11_32010
    lwz r4, 0x0(r30)
    mr r28, r3
    mr r3, r31
    li r5, 0x2
    lbz r4, 0xc4(r4)
    bl fn_11_32010
    add r28, r28, r3
    L_0003087C:
    cmpwi r28, 0x0
    bne L_00030840
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00030938
    lwz r0, 0x11c(r3)
    cmpwi r0, 0x1
    bne L_000308B0
    li r3, 0x1
    bl fn_801048D4
    b L_00030938
    L_000308B0:
    lha r0, 0xd0(r3)
    cmpwi r0, 0x5
    beq L_00030910
    bge L_000308CC
    cmpwi r0, 0x3
    bge L_00030904
    b L_000308D8
    L_000308CC:
    cmpwi r0, 0x7
    bge L_000308D8
    b L_00030904
    L_000308D8:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x8
    bne L_000308F8
    li r3, 0x0
    bl fn_801048D4
    b L_00030938
    L_000308F8:
    li r3, 0x1
    bl fn_801048D4
    b L_00030938
    L_00030904:
    li r3, 0x0
    bl fn_801048D4
    b L_00030938
    L_00030910:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x140(r3)
    cmplwi r0, 0x3
    bne L_00030930
    li r3, 0x1
    bl fn_801048D4
    b L_00030938
    L_00030930:
    li r3, 0x0
    bl fn_801048D4
    L_00030938:
    lis r3, lbl_80386450@ha
    li r5, 0x0
    addi r4, r3, lbl_80386450@l
    li r0, 0x3
    lwz r3, 0x0(r4)
    sth r5, 0xe4(r3)
    lwz r3, 0x0(r4)
    sth r5, 0xe6(r3)
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_000309D4
    lis r3, lbl_80386450@ha
    lwz r0, lbl_80386450@l(r3)
    cmplwi r0, 0x0
    beq L_000309D4
    li r3, 0x0
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_000309D4
    lha r0, 0xde(r3)
    cmpwi r0, 0x0
    ble L_000309D4
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    bl fn_11_32010
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    lbz r4, 0xc4(r3)
    cmplwi r4, 0x0
    beq L_000309D4
    mr r3, r31
    li r5, 0x2
    bl fn_11_32010
    L_000309D4:
    lis r3, lbl_80386450@ha
    lwz r4, lbl_80386450@l(r3)
    lbz r3, 0xc4(r4)
    lbz r0, 0xc6(r4)
    cmplw r3, r0
    beq L_00031130
    li r0, 0x4
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_80386450@ha
    lwz r5, lbl_80386450@l(r3)
    lbz r6, 0xc4(r5)
    lbz r3, 0xc6(r5)
    subf r0, r6, r3
    cmpwi r0, 0x20
    bge L_00030A94
    lis r4, lbl_802A2B60@ha
    addi r4, r4, lbl_802A2B60@l
    lbz r0, 0x13c(r4)
    cmplwi r0, 0x7
    bne L_00030A68
    lbz r0, 0xdc(r5)
    extsb. r0, r0
    beq L_00030A44
    rlwinm r4, r6, 0, 24, 27
    rlwinm r0, r3, 0, 24, 27
    cmpw r4, r0
    beq L_00030A5C
    L_00030A44:
    bl fn_11_3569C
    lis r3, lbl_80386450@ha
    li r0, 0x1
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stb r0, 0xdd(r3)
    L_00030A5C:
    li r0, 0x7
    stw r0, 0x34(r31)
    b L_00031130
    L_00030A68:
    cmplwi r0, 0xb
    bne L_00030A88
    lhz r3, 0x14a(r4)
    li r0, 0x5
    ori r3, r3, 0x20
    sth r3, 0x14a(r4)
    stw r0, 0x34(r31)
    b L_00031130
    L_00030A88:
    li r0, 0x5
    stw r0, 0x34(r31)
    b L_00031130
    L_00030A94:
    li r0, 0xa
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_80386450@ha
    lwz r5, lbl_80386450@l(r3)
    lbz r3, 0xc4(r5)
    lbz r0, 0xc6(r5)
    rlwinm r3, r3, 0, 24, 27
    rlwinm r0, r0, 0, 24, 27
    cmpw r3, r0
    beq L_00030AE0
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x7
    blt L_00031130
    li r0, 0x6
    stw r0, 0x34(r31)
    b L_00031130
    L_00030AE0:
    addi r0, r4, 0x1
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_80386450@ha
    lwz r5, lbl_80386450@l(r3)
    lbz r0, 0xc4(r5)
    lbz r3, 0xc6(r5)
    rlwinm r7, r0, 0, 24, 27
    rlwinm r6, r3, 0, 24, 27
    cmpw r7, r6
    beq L_00030BEC
    lis r4, lbl_802A2B60@ha
    addi r4, r4, lbl_802A2B60@l
    lbz r0, 0x140(r4)
    cmplwi r0, 0x8
    beq L_00030BB0
    lbz r0, 0x142(r4)
    cmplwi r0, 0x7
    ble L_00030B64
    lbz r0, 0xdc(r5)
    extsb. r0, r0
    beq L_00030B40
    cmpw r7, r6
    beq L_00030B58
    L_00030B40:
    bl fn_11_3569C
    lis r3, lbl_80386450@ha
    li r0, 0x1
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stb r0, 0xdd(r3)
    L_00030B58:
    li r0, 0xa
    stw r0, 0x34(r31)
    b L_00031130
    L_00030B64:
    cmplwi r0, 0x5
    bgt L_00031130
    cmplwi r0, 0x2
    blt L_00031130
    lbz r0, 0xdc(r5)
    extsb. r0, r0
    beq L_00030B88
    cmpw r7, r6
    beq L_00030BA0
    L_00030B88:
    bl fn_11_3569C
    lis r3, lbl_80386450@ha
    li r0, 0x1
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stb r0, 0xdd(r3)
    L_00030BA0:
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_00031130
    L_00030BB0:
    lbz r0, 0xdc(r5)
    extsb. r0, r0
    beq L_00030BC4
    cmpw r7, r6
    beq L_00030BDC
    L_00030BC4:
    bl fn_11_3569C
    lis r3, lbl_80386450@ha
    li r0, 0x1
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stb r0, 0xdd(r3)
    L_00030BDC:
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_00031130
    L_00030BEC:
    addi r0, r4, 0x1
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_80386450@ha
    lwz r8, lbl_80386450@l(r3)
    lbz r0, 0xc4(r8)
    lbz r9, 0xc6(r8)
    rlwinm r3, r0, 0, 24, 27
    rlwinm r0, r9, 0, 24, 27
    cmpw r3, r0
    beq L_00030D28
    lbz r0, 0xdd(r8)
    li r6, 0x0
    cmpwi r0, 0x1
    bne L_00030CF4
    mr r5, r8
    mr r7, r6
    b L_00030CEC
    L_00030C34:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x10
    blt L_00030CE4
    cmplw r0, r9
    beq L_00030CF4
    li r0, 0x40
    lwz r4, 0x8(r5)
    li r7, 0x0
    mtctr r0
    L_00030C58:
    lbz r0, 0x4(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne L_00030C78
    lbz r0, 0xa(r4)
    lha r3, 0x0(r4)
    extsb r0, r0
    add r6, r0, r6
    add r6, r3, r6
    L_00030C78:
    lbz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne L_00030C98
    lbz r0, 0x16(r4)
    lha r3, 0xc(r4)
    extsb r0, r0
    add r6, r0, r6
    add r6, r3, r6
    L_00030C98:
    lbz r0, 0x1c(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne L_00030CB8
    lbz r0, 0x22(r4)
    lha r3, 0x18(r4)
    extsb r0, r0
    add r6, r0, r6
    add r6, r3, r6
    L_00030CB8:
    lbz r0, 0x28(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne L_00030CD8
    lbz r0, 0x2e(r4)
    lha r3, 0x24(r4)
    extsb r0, r0
    add r6, r0, r6
    add r6, r3, r6
    L_00030CD8:
    addi r7, r7, 0x4
    addi r4, r4, 0x30
    bdnz L_00030C58
    L_00030CE4:
    addi r7, r7, 0x1
    addi r5, r5, 0x18
    L_00030CEC:
    cmpwi r7, 0x8
    blt L_00030C34
    L_00030CF4:
    cntlzw r0, r6
    li r3, 0x1
    rlwnm. r0, r3, r0, 31, 31
    bgt L_00030D18
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_00031130
    L_00030D18:
    stb r9, 0xc5(r8)
    li r0, 0x8
    stw r0, 0x34(r31)
    b L_00031130
    L_00030D28:
    stb r9, 0xc5(r8)
    li r0, 0x8
    stw r0, 0x34(r31)
    b L_00031130
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bgt L_00031130
    cmplwi r0, 0x3
    blt L_00031130
    lis r3, lbl_80386450@ha
    lwz r4, lbl_80386450@l(r3)
    lbz r3, 0xc4(r4)
    lbz r0, 0xc5(r4)
    rlwinm r3, r3, 0, 24, 27
    rlwinm r0, r0, 0, 24, 27
    cmpw r3, r0
    beq L_00030D7C
    li r3, 0xb
    bl fn_8010C3C4
    L_00030D7C:
    lis r3, lbl_80386450@ha
    li r6, 0x0
    addi r4, r3, lbl_80386450@l
    lwz r3, 0x0(r4)
    lbz r0, 0xc5(r3)
    stb r0, 0xc4(r3)
    lwz r3, 0x0(r4)
    stb r6, 0xdd(r3)
    lwz r5, 0x0(r4)
    cmplwi r5, 0x0
    lbz r3, 0xc4(r5)
    beq L_00030F20
    lwz r0, 0x0(r5)
    cmplw r0, r3
    bne L_00030DC0
    lwz r6, 0x4(r5)
    b L_00030E48
    L_00030DC0:
    lwz r0, 0x18(r5)
    cmplw r0, r3
    bne L_00030DD4
    lwz r6, 0x1c(r5)
    b L_00030E48
    L_00030DD4:
    lwz r0, 0x30(r5)
    cmplw r0, r3
    bne L_00030DE8
    lwz r6, 0x34(r5)
    b L_00030E48
    L_00030DE8:
    lwz r0, 0x48(r5)
    cmplw r0, r3
    bne L_00030DFC
    lwz r6, 0x4c(r5)
    b L_00030E48
    L_00030DFC:
    lwz r0, 0x60(r5)
    cmplw r0, r3
    bne L_00030E10
    lwz r6, 0x64(r5)
    b L_00030E48
    L_00030E10:
    lwz r0, 0x78(r5)
    cmplw r0, r3
    bne L_00030E24
    lwz r6, 0x7c(r5)
    b L_00030E48
    L_00030E24:
    lwz r0, 0x90(r5)
    cmplw r0, r3
    bne L_00030E38
    lwz r6, 0x94(r5)
    b L_00030E48
    L_00030E38:
    lwz r0, 0xa8(r5)
    cmplw r0, r3
    bne L_00030E48
    lwz r6, 0xac(r5)
    L_00030E48:
    cmplwi r6, 0x0
    beq L_00030F20
    lwz r0, 0x4(r6)
    cmpwi r0, 0x0
    beq L_00030F20
    lis r3, lbl_11_rodata_1480@ha
    lwz r0, 0x8(r6)
    lfs f0, lbl_11_rodata_1480@l(r3)
    lis r3, lbl_80386450@ha
    lis r4, lbl_11_rodata_1484@ha
    add r7, r6, r0
    stfs f0, 0x1e0(r5)
    addi r3, r3, lbl_80386450@l
    lfs f0, lbl_11_rodata_1484@l(r4)
    li r5, 0x0
    lwz r3, 0x0(r3)
    stfs f0, 0x1e4(r3)
    lwz r8, 0x4(r6)
    b L_00030F18
    L_00030E94:
    lwz r0, 0x0(r7)
    add r3, r6, r0
    lha r0, 0x2(r3)
    addi r4, r3, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_00030F10
    L_00030EB0:
    lha r0, 0x0(r4)
    cmpwi r0, 0xc
    bne L_00030F08
    lis r3, lbl_11_rodata_1488@ha
    lfs f1, 0xc(r4)
    lfs f0, lbl_11_rodata_1488@l(r3)
    fcmpu cr0, f0, f1
    beq L_00030EE0
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stfs f1, 0x1e0(r3)
    L_00030EE0:
    lis r3, lbl_11_rodata_1488@ha
    lfs f1, 0x10(r4)
    lfs f0, lbl_11_rodata_1488@l(r3)
    fcmpu cr0, f0, f1
    beq L_00030F20
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stfs f1, 0x1e4(r3)
    b L_00030F20
    L_00030F08:
    addi r4, r4, 0x20
    bdnz L_00030EB0
    L_00030F10:
    addi r7, r7, 0x4
    addi r5, r5, 0x1
    L_00030F18:
    cmpw r5, r8
    blt L_00030E94
    L_00030F20:
    lis r3, lbl_80386450@ha
    lwz r5, lbl_80386450@l(r3)
    lbz r3, 0xc4(r5)
    addi r4, r5, 0xf0
    addi r5, r5, 0x100
    bl fn_11_3499C
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    lbz r3, 0xc4(r3)
    bl fn_11_34784
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    lbz r0, 0xc4(r3)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    bne L_00030F6C
    bl fn_11_31B1C
    L_00030F6C:
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00031020
    lwz r0, 0x11c(r3)
    cmpwi r0, 0x1
    bne L_00030F98
    li r3, 0x1
    bl fn_801048D4
    b L_00031020
    L_00030F98:
    lha r0, 0xd0(r3)
    cmpwi r0, 0x5
    beq L_00030FF8
    bge L_00030FB4
    cmpwi r0, 0x3
    bge L_00030FEC
    b L_00030FC0
    L_00030FB4:
    cmpwi r0, 0x7
    bge L_00030FC0
    b L_00030FEC
    L_00030FC0:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x8
    bne L_00030FE0
    li r3, 0x0
    bl fn_801048D4
    b L_00031020
    L_00030FE0:
    li r3, 0x1
    bl fn_801048D4
    b L_00031020
    L_00030FEC:
    li r3, 0x0
    bl fn_801048D4
    b L_00031020
    L_00030FF8:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x140(r3)
    cmplwi r0, 0x3
    bne L_00031018
    li r3, 0x1
    bl fn_801048D4
    b L_00031020
    L_00031018:
    li r3, 0x0
    bl fn_801048D4
    L_00031020:
    lis r3, lbl_80386450@ha
    li r5, 0x0
    addi r4, r3, lbl_80386450@l
    li r0, 0x3
    lwz r3, 0x0(r4)
    sth r5, 0xe4(r3)
    lwz r3, 0x0(r4)
    sth r5, 0xe6(r3)
    stw r0, 0x34(r31)
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq L_00031130
    li r3, 0x0
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_00031130
    lha r0, 0xde(r3)
    cmpwi r0, 0x0
    ble L_00031130
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    bl fn_11_32010
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    lbz r4, 0xc4(r3)
    cmplwi r4, 0x0
    beq L_00031130
    mr r3, r31
    li r5, 0x2
    bl fn_11_32010
    b L_00031130
    li r3, 0x0
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_00031130
    lha r0, 0xde(r3)
    cmpwi r0, 0x0
    ble L_00031130
    bl fn_11_31560
    lis r3, lbl_80386450@ha
    addi r30, r3, lbl_80386450@l
    L_000310CC:
    lwz r0, 0x0(r30)
    li r28, 0x0
    cmplwi r0, 0x0
    beq L_00031108
    mr r3, r31
    li r4, 0x0
    li r5, 0x2
    bl fn_11_32010
    lwz r4, 0x0(r30)
    mr r28, r3
    mr r3, r31
    li r5, 0x2
    lbz r4, 0xc4(r4)
    bl fn_11_32010
    add r28, r28, r3
    L_00031108:
    cmpwi r28, 0x0
    bne L_000310CC
    bl fn_800C2A5C
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r3, 0x13c(r3)
    bl fn_8010C6BC
    bl fn_8010C3C4
    li r0, 0x2
    stw r0, 0x34(r31)
    L_00031130:
    lis r3, lbl_80386450@ha
    li r5, -0x1
    addi r4, r3, lbl_80386450@l
    li r0, 0x0
    lwz r3, 0x0(r4)
    stw r5, 0x494(r3)
    lwz r3, 0x0(r4)
    stb r0, 0x710(r3)
    lwz r3, 0x0(r4)
    lbz r0, 0x711(r3)
    extsb. r0, r0
    beq L_00031164
    bl fn_80036DC8
    L_00031164:
    lis r3, lbl_80386450@ha
    li r0, 0x0
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stb r0, 0x711(r3)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_8_bss_10[];
extern u8 lbl_8_bss_14[];
extern u8 lbl_8_bss_18[];
extern u8 lbl_8_bss_1C[];
extern u8 lbl_8_bss_20[];
extern u8 lbl_8_bss_24[];
extern u8 lbl_8_bss_28[];
extern u8 lbl_8_bss_2C[];
extern u8 lbl_8_bss_30[];
extern u8 lbl_8_bss_34[];
extern u8 lbl_8_data_AFC[];
extern u8 lbl_8_data_B30[];
extern u8 lbl_8_data_B5C[];
extern u8 lbl_8_data_B88[];
extern u8 lbl_8_data_BA0[];
extern u8 lbl_8_data_BB8[];
extern u8 lbl_8_data_BDC[];
extern u8 lbl_8_data_FA8[];
extern u8 lbl_8_rodata_2A0[];
extern u8 lbl_8_rodata_2D0[];
extern void fn_801F75F0(void);
extern void fn_8_2F98(void);
extern void fn_8_3178(void);
extern void fn_8_74D8(void);
extern void fn_8_7900(void);
extern void fn_8_8C0C(void);

asm void fn_8_68C8(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_8_bss_30@ha
    stw r0, 0x34(r1)
    li r0, 0x4b
    stmw r26, 0x18(r1)
    mr r28, r3
    lwz r8, lbl_8_bss_30@l(r4)
    srw. r0, r0, r8
    bne L_000068F8
    li r3, 0x0
    b L_00006914
    L_000068F8:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_00006914
    li r3, -0x1
    L_00006914:
    cmpwi r3, -0x1
    beq L_0000697C
    lis r4, lbl_8_bss_24@ha
    slwi r6, r3, 2
    lwz r7, lbl_8_bss_24@l(r4)
    lwzx r4, r7, r6
    cmplwi r4, 0x0
    beq L_0000697C
    lis r5, lbl_8_bss_10@ha
    lwz r8, lbl_8_bss_10@l(r5)
    cmplw r4, r8
    blt L_00006958
    lis r5, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r5)
    add r0, r8, r0
    cmplw r4, r0
    blt L_00006970
    L_00006958:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r26, 0x0
    b L_00006AF8
    L_00006970:
    lwz r0, 0x0(r4)
    stwx r0, r7, r6
    b L_00006AA0
    L_0000697C:
    lis r4, lbl_8_bss_18@ha
    cmpwi r3, -0x1
    addi r4, r4, lbl_8_bss_18@l
    li r6, 0x50
    lwz r4, 0x0(r4)
    beq L_000069A4
    addi r0, r3, 0x1
    li r5, 0x1
    add r0, r8, r0
    slw r6, r5, r0
    L_000069A4:
    lis r5, lbl_8_bss_1C@ha
    addi r10, r6, 0x10
    addi r9, r5, lbl_8_bss_1C@l
    lwz r0, 0x0(r9)
    cmplw r10, r0
    ble L_00006A70
    lis r5, lbl_8_bss_28@ha
    lwz r7, lbl_8_bss_28@l(r5)
    b L_00006A44
    L_000069C8:
    lwz r6, 0x8(r7)
    addi r0, r6, 0xf
    clrrwi r5, r0, 4
    addi r0, r5, 0x10
    subf. r5, r10, r0
    bne L_00006A28
    lwz r4, 0x4(r7)
    cmplwi r4, 0x0
    beq L_000069F4
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_000069F4:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x0
    beq L_00006A08
    lwz r0, 0x4(r7)
    stw r0, 0x4(r4)
    L_00006A08:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r7
    bne L_00006A20
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00006A20:
    mr r4, r7
    b L_00006A4C
    L_00006A28:
    cmplwi r5, 0x10
    ble L_00006A40
    subf r0, r10, r6
    add r4, r7, r5
    stw r0, 0x8(r7)
    b L_00006A4C
    L_00006A40:
    lwz r7, 0x0(r7)
    L_00006A44:
    cmplwi r7, 0x0
    bne L_000069C8
    L_00006A4C:
    cmplwi r7, 0x0
    bne L_00006AA0
    lis r3, lbl_8_rodata_2D0@ha
    li r4, 0x4c
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r26, 0x0
    b L_00006AF8
    L_00006A70:
    lis r6, lbl_8_bss_18@ha
    lis r5, lbl_8_bss_20@ha
    addi r8, r6, lbl_8_bss_18@l
    subf r6, r10, r0
    lwz r7, 0x0(r8)
    lwzu r0, lbl_8_bss_20@l(r5)
    add r7, r7, r10
    stw r6, 0x0(r9)
    cmplw r6, r0
    stw r7, 0x0(r8)
    bge L_00006AA0
    stw r6, 0x0(r5)
    L_00006AA0:
    cmpwi r3, -0x1
    bne L_00006AB4
    li r0, 0x4c
    stw r0, 0x8(r4)
    b L_00006AB8
    L_00006AB4:
    stw r3, 0x8(r4)
    L_00006AB8:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00006AD8
    stw r4, 0x4(r3)
    L_00006AD8:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r26, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_00006AF8:
    cmplwi r26, 0x0
    beq L_00006B3C
    lis r4, lbl_8_data_FA8@ha
    lis r3, lbl_8_data_AFC@ha
    addi r4, r4, lbl_8_data_FA8@l
    li r0, 0x0
    stw r4, 0x0(r26)
    addi r4, r3, lbl_8_data_AFC@l
    addi r3, r26, 0x24
    stw r4, 0x0(r26)
    stw r0, 0xc(r26)
    stw r0, 0x10(r26)
    stw r0, 0x14(r26)
    stw r0, 0x18(r26)
    stw r0, 0x1c(r26)
    stw r0, 0x20(r26)
    bl fn_8_8C0C
    L_00006B3C:
    lis r3, lbl_8_bss_30@ha
    li r0, 0x17
    lwz r8, lbl_8_bss_30@l(r3)
    mr r29, r26
    srw. r0, r0, r8
    bne L_00006B5C
    li r3, 0x0
    b L_00006B78
    L_00006B5C:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_00006B78
    li r3, -0x1
    L_00006B78:
    cmpwi r3, -0x1
    beq L_00006BE0
    lis r4, lbl_8_bss_24@ha
    slwi r6, r3, 2
    lwz r7, lbl_8_bss_24@l(r4)
    lwzx r4, r7, r6
    cmplwi r4, 0x0
    beq L_00006BE0
    lis r5, lbl_8_bss_10@ha
    lwz r8, lbl_8_bss_10@l(r5)
    cmplw r4, r8
    blt L_00006BBC
    lis r5, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r5)
    add r0, r8, r0
    cmplw r4, r0
    blt L_00006BD4
    L_00006BBC:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r31, 0x0
    b L_00006D5C
    L_00006BD4:
    lwz r0, 0x0(r4)
    stwx r0, r7, r6
    b L_00006D04
    L_00006BE0:
    lis r4, lbl_8_bss_18@ha
    cmpwi r3, -0x1
    addi r4, r4, lbl_8_bss_18@l
    li r6, 0x20
    lwz r4, 0x0(r4)
    beq L_00006C08
    addi r0, r3, 0x1
    li r5, 0x1
    add r0, r8, r0
    slw r6, r5, r0
    L_00006C08:
    lis r5, lbl_8_bss_1C@ha
    addi r10, r6, 0x10
    addi r9, r5, lbl_8_bss_1C@l
    lwz r0, 0x0(r9)
    cmplw r10, r0
    ble L_00006CD4
    lis r5, lbl_8_bss_28@ha
    lwz r7, lbl_8_bss_28@l(r5)
    b L_00006CA8
    L_00006C2C:
    lwz r6, 0x8(r7)
    addi r0, r6, 0xf
    clrrwi r5, r0, 4
    addi r0, r5, 0x10
    subf. r5, r10, r0
    bne L_00006C8C
    lwz r4, 0x4(r7)
    cmplwi r4, 0x0
    beq L_00006C58
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00006C58:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x0
    beq L_00006C6C
    lwz r0, 0x4(r7)
    stw r0, 0x4(r4)
    L_00006C6C:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r7
    bne L_00006C84
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00006C84:
    mr r4, r7
    b L_00006CB0
    L_00006C8C:
    cmplwi r5, 0x10
    ble L_00006CA4
    subf r0, r10, r6
    add r4, r7, r5
    stw r0, 0x8(r7)
    b L_00006CB0
    L_00006CA4:
    lwz r7, 0x0(r7)
    L_00006CA8:
    cmplwi r7, 0x0
    bne L_00006C2C
    L_00006CB0:
    cmplwi r7, 0x0
    bne L_00006D04
    lis r3, lbl_8_rodata_2D0@ha
    li r4, 0x18
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r31, 0x0
    b L_00006D5C
    L_00006CD4:
    lis r6, lbl_8_bss_18@ha
    lis r5, lbl_8_bss_20@ha
    addi r8, r6, lbl_8_bss_18@l
    subf r6, r10, r0
    lwz r7, 0x0(r8)
    lwzu r0, lbl_8_bss_20@l(r5)
    add r7, r7, r10
    stw r6, 0x0(r9)
    cmplw r6, r0
    stw r7, 0x0(r8)
    bge L_00006D04
    stw r6, 0x0(r5)
    L_00006D04:
    cmpwi r3, -0x1
    bne L_00006D18
    li r0, 0x18
    stw r0, 0x8(r4)
    b L_00006D1C
    L_00006D18:
    stw r3, 0x8(r4)
    L_00006D1C:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00006D3C
    stw r4, 0x4(r3)
    L_00006D3C:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r31, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_00006D5C:
    cmplwi r31, 0x0
    beq L_00006D90
    lis r4, lbl_8_data_BB8@ha
    lis r3, lbl_8_data_BDC@ha
    addi r4, r4, lbl_8_data_BB8@l
    li r0, 0x0
    stw r4, 0x4(r31)
    addi r3, r3, lbl_8_data_BDC@l
    stw r3, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    L_00006D90:
    lis r3, lbl_8_bss_30@ha
    li r0, 0xf
    lwz r8, lbl_8_bss_30@l(r3)
    srw. r0, r0, r8
    bne L_00006DAC
    li r3, 0x0
    b L_00006DC8
    L_00006DAC:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_00006DC8
    li r3, -0x1
    L_00006DC8:
    cmpwi r3, -0x1
    beq L_00006E30
    lis r4, lbl_8_bss_24@ha
    slwi r6, r3, 2
    lwz r7, lbl_8_bss_24@l(r4)
    lwzx r4, r7, r6
    cmplwi r4, 0x0
    beq L_00006E30
    lis r5, lbl_8_bss_10@ha
    lwz r8, lbl_8_bss_10@l(r5)
    cmplw r4, r8
    blt L_00006E0C
    lis r5, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r5)
    add r0, r8, r0
    cmplw r4, r0
    blt L_00006E24
    L_00006E0C:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r30, 0x0
    b L_00006FAC
    L_00006E24:
    lwz r0, 0x0(r4)
    stwx r0, r7, r6
    b L_00006F54
    L_00006E30:
    lis r4, lbl_8_bss_18@ha
    cmpwi r3, -0x1
    addi r4, r4, lbl_8_bss_18@l
    li r6, 0x10
    lwz r4, 0x0(r4)
    beq L_00006E58
    addi r0, r3, 0x1
    li r5, 0x1
    add r0, r8, r0
    slw r6, r5, r0
    L_00006E58:
    lis r5, lbl_8_bss_1C@ha
    addi r10, r6, 0x10
    addi r9, r5, lbl_8_bss_1C@l
    lwz r0, 0x0(r9)
    cmplw r10, r0
    ble L_00006F24
    lis r5, lbl_8_bss_28@ha
    lwz r7, lbl_8_bss_28@l(r5)
    b L_00006EF8
    L_00006E7C:
    lwz r6, 0x8(r7)
    addi r0, r6, 0xf
    clrrwi r5, r0, 4
    addi r0, r5, 0x10
    subf. r5, r10, r0
    bne L_00006EDC
    lwz r4, 0x4(r7)
    cmplwi r4, 0x0
    beq L_00006EA8
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00006EA8:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x0
    beq L_00006EBC
    lwz r0, 0x4(r7)
    stw r0, 0x4(r4)
    L_00006EBC:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r7
    bne L_00006ED4
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00006ED4:
    mr r4, r7
    b L_00006F00
    L_00006EDC:
    cmplwi r5, 0x10
    ble L_00006EF4
    subf r0, r10, r6
    add r4, r7, r5
    stw r0, 0x8(r7)
    b L_00006F00
    L_00006EF4:
    lwz r7, 0x0(r7)
    L_00006EF8:
    cmplwi r7, 0x0
    bne L_00006E7C
    L_00006F00:
    cmplwi r7, 0x0
    bne L_00006F54
    lis r3, lbl_8_rodata_2D0@ha
    li r4, 0x10
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r30, 0x0
    b L_00006FAC
    L_00006F24:
    lis r6, lbl_8_bss_18@ha
    lis r5, lbl_8_bss_20@ha
    addi r8, r6, lbl_8_bss_18@l
    subf r6, r10, r0
    lwz r7, 0x0(r8)
    lwzu r0, lbl_8_bss_20@l(r5)
    add r7, r7, r10
    stw r6, 0x0(r9)
    cmplw r6, r0
    stw r7, 0x0(r8)
    bge L_00006F54
    stw r6, 0x0(r5)
    L_00006F54:
    cmpwi r3, -0x1
    bne L_00006F68
    li r0, 0x10
    stw r0, 0x8(r4)
    b L_00006F6C
    L_00006F68:
    stw r3, 0x8(r4)
    L_00006F6C:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00006F8C
    stw r4, 0x4(r3)
    L_00006F8C:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r30, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_00006FAC:
    cmplwi r30, 0x0
    beq L_00006FD8
    lis r4, lbl_8_data_B88@ha
    lis r3, lbl_8_data_BA0@ha
    addi r4, r4, lbl_8_data_B88@l
    li r0, 0x0
    stw r4, 0x4(r30)
    addi r3, r3, lbl_8_data_BA0@l
    stw r3, 0x4(r30)
    stw r0, 0x8(r30)
    stw r0, 0xc(r30)
    L_00006FD8:
    lis r3, lbl_8_bss_30@ha
    li r0, 0x23
    lwz r8, lbl_8_bss_30@l(r3)
    srw. r0, r0, r8
    bne L_00006FF4
    li r3, 0x0
    b L_00007010
    L_00006FF4:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_00007010
    li r3, -0x1
    L_00007010:
    cmpwi r3, -0x1
    beq L_00007078
    lis r4, lbl_8_bss_24@ha
    slwi r6, r3, 2
    lwz r7, lbl_8_bss_24@l(r4)
    lwzx r4, r7, r6
    cmplwi r4, 0x0
    beq L_00007078
    lis r5, lbl_8_bss_10@ha
    lwz r8, lbl_8_bss_10@l(r5)
    cmplw r4, r8
    blt L_00007054
    lis r5, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r5)
    add r0, r8, r0
    cmplw r4, r0
    blt L_0000706C
    L_00007054:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r27, 0x0
    b L_000071F8
    L_0000706C:
    lwz r0, 0x0(r4)
    stwx r0, r7, r6
    b L_000071A0
    L_00007078:
    lis r4, lbl_8_bss_18@ha
    cmpwi r3, -0x1
    addi r4, r4, lbl_8_bss_18@l
    li r6, 0x30
    lwz r4, 0x0(r4)
    beq L_000070A0
    addi r0, r3, 0x1
    li r5, 0x1
    add r0, r8, r0
    slw r6, r5, r0
    L_000070A0:
    lis r5, lbl_8_bss_1C@ha
    addi r0, r6, 0x10
    addi r10, r5, lbl_8_bss_1C@l
    lwz r7, 0x0(r10)
    cmplw r0, r7
    ble L_0000716C
    lis r5, lbl_8_bss_28@ha
    lwz r7, lbl_8_bss_28@l(r5)
    b L_00007140
    L_000070C4:
    lwz r6, 0x8(r7)
    addi r5, r6, 0xf
    clrrwi r5, r5, 4
    addi r5, r5, 0x10
    subf. r5, r0, r5
    bne L_00007124
    lwz r4, 0x4(r7)
    cmplwi r4, 0x0
    beq L_000070F0
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_000070F0:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x0
    beq L_00007104
    lwz r0, 0x4(r7)
    stw r0, 0x4(r4)
    L_00007104:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r7
    bne L_0000711C
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_0000711C:
    mr r4, r7
    b L_00007148
    L_00007124:
    cmplwi r5, 0x10
    ble L_0000713C
    subf r0, r0, r6
    add r4, r7, r5
    stw r0, 0x8(r7)
    b L_00007148
    L_0000713C:
    lwz r7, 0x0(r7)
    L_00007140:
    cmplwi r7, 0x0
    bne L_000070C4
    L_00007148:
    cmplwi r7, 0x0
    bne L_000071A0
    lis r3, lbl_8_rodata_2D0@ha
    li r4, 0x24
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r27, 0x0
    b L_000071F8
    L_0000716C:
    lis r6, lbl_8_bss_18@ha
    lis r5, lbl_8_bss_20@ha
    addi r9, r6, lbl_8_bss_18@l
    subf r7, r0, r7
    addi r6, r5, lbl_8_bss_20@l
    lwz r8, 0x0(r9)
    lwz r5, 0x0(r6)
    add r0, r8, r0
    stw r7, 0x0(r10)
    cmplw r7, r5
    stw r0, 0x0(r9)
    bge L_000071A0
    stw r7, 0x0(r6)
    L_000071A0:
    cmpwi r3, -0x1
    bne L_000071B4
    li r0, 0x24
    stw r0, 0x8(r4)
    b L_000071B8
    L_000071B4:
    stw r3, 0x8(r4)
    L_000071B8:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_000071D8
    stw r4, 0x4(r3)
    L_000071D8:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r27, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_000071F8:
    cmplwi r27, 0x0
    beq L_00007238
    lis r4, lbl_8_data_B30@ha
    lis r3, lbl_8_data_B5C@ha
    addi r4, r4, lbl_8_data_B30@l
    li r0, 0x0
    stw r4, 0x4(r27)
    addi r3, r3, lbl_8_data_B5C@l
    stw r3, 0x4(r27)
    stw r0, 0x8(r27)
    stw r0, 0xc(r27)
    stw r0, 0x10(r27)
    stw r0, 0x14(r27)
    stw r0, 0x18(r27)
    stw r0, 0x1c(r27)
    stw r0, 0x20(r27)
    L_00007238:
    lis r3, lbl_8_bss_30@ha
    li r0, 0x137
    lwz r8, lbl_8_bss_30@l(r3)
    srw. r0, r0, r8
    bne L_00007254
    li r3, 0x0
    b L_00007270
    L_00007254:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_00007270
    li r3, -0x1
    L_00007270:
    cmpwi r3, -0x1
    beq L_000072D8
    lis r4, lbl_8_bss_24@ha
    slwi r6, r3, 2
    lwz r7, lbl_8_bss_24@l(r4)
    lwzx r4, r7, r6
    cmplwi r4, 0x0
    beq L_000072D8
    lis r5, lbl_8_bss_10@ha
    lwz r8, lbl_8_bss_10@l(r5)
    cmplw r4, r8
    blt L_000072B4
    lis r5, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r5)
    add r0, r8, r0
    cmplw r4, r0
    blt L_000072CC
    L_000072B4:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r26, 0x0
    b L_00007458
    L_000072CC:
    lwz r0, 0x0(r4)
    stwx r0, r7, r6
    b L_00007400
    L_000072D8:
    lis r4, lbl_8_bss_18@ha
    cmpwi r3, -0x1
    addi r4, r4, lbl_8_bss_18@l
    li r6, 0x140
    lwz r4, 0x0(r4)
    beq L_00007300
    addi r0, r3, 0x1
    li r5, 0x1
    add r0, r8, r0
    slw r6, r5, r0
    L_00007300:
    lis r5, lbl_8_bss_1C@ha
    addi r0, r6, 0x10
    addi r10, r5, lbl_8_bss_1C@l
    lwz r7, 0x0(r10)
    cmplw r0, r7
    ble L_000073CC
    lis r5, lbl_8_bss_28@ha
    lwz r7, lbl_8_bss_28@l(r5)
    b L_000073A0
    L_00007324:
    lwz r6, 0x8(r7)
    addi r5, r6, 0xf
    clrrwi r5, r5, 4
    addi r5, r5, 0x10
    subf. r5, r0, r5
    bne L_00007384
    lwz r4, 0x4(r7)
    cmplwi r4, 0x0
    beq L_00007350
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_00007350:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x0
    beq L_00007364
    lwz r0, 0x4(r7)
    stw r0, 0x4(r4)
    L_00007364:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r7
    bne L_0000737C
    lwz r0, 0x0(r7)
    stw r0, 0x0(r4)
    L_0000737C:
    mr r4, r7
    b L_000073A8
    L_00007384:
    cmplwi r5, 0x10
    ble L_0000739C
    subf r0, r0, r6
    add r4, r7, r5
    stw r0, 0x8(r7)
    b L_000073A8
    L_0000739C:
    lwz r7, 0x0(r7)
    L_000073A0:
    cmplwi r7, 0x0
    bne L_00007324
    L_000073A8:
    cmplwi r7, 0x0
    bne L_00007400
    lis r3, lbl_8_rodata_2D0@ha
    li r4, 0x138
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r26, 0x0
    b L_00007458
    L_000073CC:
    lis r6, lbl_8_bss_18@ha
    lis r5, lbl_8_bss_20@ha
    addi r9, r6, lbl_8_bss_18@l
    subf r7, r0, r7
    addi r6, r5, lbl_8_bss_20@l
    lwz r8, 0x0(r9)
    lwz r5, 0x0(r6)
    add r0, r8, r0
    stw r7, 0x0(r10)
    cmplw r7, r5
    stw r0, 0x0(r9)
    bge L_00007400
    stw r7, 0x0(r6)
    L_00007400:
    cmpwi r3, -0x1
    bne L_00007414
    li r0, 0x138
    stw r0, 0x8(r4)
    b L_00007418
    L_00007414:
    stw r3, 0x8(r4)
    L_00007418:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00007438
    stw r4, 0x4(r3)
    L_00007438:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r26, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_00007458:
    cmplwi r26, 0x0
    beq L_00007490
    li r0, 0x0
    mr r3, r26
    stw r0, 0x8(r1)
    mr r4, r29
    mr r5, r28
    mr r6, r31
    mr r7, r30
    mr r9, r27
    li r8, 0x0
    li r10, 0x3c
    bl fn_8_3178
    mr r26, r3
    L_00007490:
    lwz r3, 0xc(r26)
    lwz r0, 0x28(r3)
    clrlwi. r0, r0, 31
    beq L_000074C0
    li r3, 0x178
    bl fn_8_7900
    mr. r4, r3
    beq L_000074B8
    bl fn_8_74D8
    mr r4, r3
    L_000074B8:
    mr r3, r26
    bl fn_8_2F98
    L_000074C0:
    mr r3, r26
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

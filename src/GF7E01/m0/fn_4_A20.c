#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_4_bss_0[];
extern u8 lbl_4_data_0[];
extern u8 lbl_4_rodata_74[];
extern u8 lbl_4_rodata_80[];
extern u8 lbl_4_rodata_88[];
extern u8 lbl_4_rodata_8C[];
extern u8 lbl_4_rodata_90[];
extern u8 lbl_4_rodata_94[];
extern u8 lbl_4_rodata_98[];
extern u8 lbl_4_rodata_9C[];
extern u8 lbl_4_rodata_A0[];
extern u8 lbl_4_rodata_A4[];
extern u8 lbl_4_rodata_A8[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_4_1354(void);
extern void fn_4_14C0(void);
extern void fn_4_16C(void);
extern void fn_4_18E4(void);
extern void fn_4_1C54(void);
extern void fn_8001AF34(void);
extern void fn_8001D1FC(void);
extern void fn_8001D398(void);
extern void fn_8003CFD0(void);
extern void fn_8003DBF4(void);
extern void fn_8003E484(void);
extern void fn_8003E504(void);
extern void fn_8003E828(void);
extern void fn_8003E878(void);
extern void fn_8003E944(void);
extern void fn_8003FC30(void);
extern void fn_80043BBC(void);
extern void fn_800446B0(void);
extern void fn_80059138(void);
extern void fn_80079580(void);
extern void fn_8008FD50(void);
extern void memset(void);

asm void fn_4_A20(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, lbl_802A2B60@ha
    lis r5, lbl_4_bss_0@ha
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    addi r31, r5, lbl_4_bss_0@l
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    addi r29, r4, lbl_802A2B60@l
    stw r28, 0x30(r1)
    mr r28, r3
    lbz r0, 0x14c(r29)
    cmplwi r0, 0x0
    beq L_00000A68
    li r3, 0x7
    bl fn_8001D398
    b L_00001334
    L_00000A68:
    lhz r0, 0x148(r29)
    cmplwi r0, 0x0
    bne L_00000A80
    lwz r3, 0x15c(r29)
    addi r0, r3, 0x1
    stw r0, 0x15c(r29)
    L_00000A80:
    lhz r0, 0x148(r29)
    clrlwi. r0, r0, 31
    bne L_00001334
    lwz r0, 0x268(r31)
    cmplwi r0, 0x0
    beq L_00000ABC
    bl fn_8001AF34
    cmpwi r3, 0x0
    bgt L_00000ABC
    li r3, 0x1000
    bl fn_80059138
    cmpwi r3, 0x0
    ble L_00000ABC
    subi r3, r3, 0x1
    bl fn_4_14C0
    L_00000ABC:
    lhz r0, 0x148(r29)
    clrlwi. r0, r0, 31
    bne L_00001334
    lwz r0, 0x34(r28)
    cmpwi r0, 0x2
    beq L_00000CA4
    bge L_00000AE8
    cmpwi r0, 0x0
    beq L_00000AF8
    bge L_00000BB0
    b L_00001334
    L_00000AE8:
    cmpwi r0, 0x4
    beq L_0000119C
    bge L_00001334
    b L_00000D80
    L_00000AF8:
    li r3, 0x4
    bl fn_8001D398
    mr r3, r28
    bl fn_4_1354
    li r3, 0xf
    bl fn_8003E878
    li r3, 0x0
    bl fn_8003E828
    lis r4, lbl_802A2E54@ha
    lis r3, lbl_4_rodata_88@ha
    addi r7, r4, lbl_802A2E54@l
    lis r4, lbl_802A2B60@ha
    addi r5, r3, lbl_4_rodata_88@l
    lbz r0, 0x5(r7)
    lbz r6, 0x8(r7)
    li r3, 0x0
    lfs f1, 0x0(r5)
    addi r5, r4, lbl_802A2B60@l
    lfs f0, 0xc(r7)
    cmplwi r0, 0x7
    stb r6, 0x264(r31)
    stfs f1, 0x160(r5)
    stfs f0, 0x164(r5)
    stb r3, 0x265(r31)
    bne L_00000B88
    lis r3, lbl_4_data_0@ha
    lis r0, 0x4330
    addi r4, r3, lbl_4_data_0@l
    stw r0, 0x28(r1)
    lbz r4, 0x0(r4)
    lis r3, lbl_4_rodata_80@ha
    lfd f1, lbl_4_rodata_80@l(r3)
    stw r4, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    stfs f0, 0x164(r5)
    L_00000B88:
    lis r3, lbl_802A2B60@ha
    li r0, 0x0
    addi r3, r3, lbl_802A2B60@l
    stb r0, 0x168(r3)
    bl fn_4_16C
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x34(r28)
    stw r0, 0x38(r28)
    b L_00001334
    L_00000BB0:
    lwz r0, 0x38(r28)
    cmpwi r0, 0x1
    beq L_00000C44
    bge L_00001334
    cmpwi r0, 0x0
    bge L_00000BCC
    b L_00001334
    L_00000BCC:
    mr r4, r28
    li r3, 0x4
    bl fn_80043BBC
    li r3, 0x4
    bl fn_8003E944
    cmplwi r3, 0x0
    beq L_00000C24
    lis r4, lbl_4_rodata_88@ha
    lis r5, lbl_4_rodata_8C@ha
    addi r6, r4, lbl_4_rodata_88@l
    lfs f0, 0x0(r6)
    addi r6, r5, lbl_4_rodata_8C@l
    lis r4, lbl_4_rodata_90@ha
    stfs f0, 0x6c(r3)
    addi r5, r4, lbl_4_rodata_90@l
    lfs f0, 0x0(r6)
    lis r4, lbl_4_rodata_94@ha
    lfs f1, 0x0(r5)
    stfs f0, 0x70(r3)
    lfs f0, lbl_4_rodata_94@l(r4)
    stfs f1, 0x74(r3)
    stfs f0, 0x78(r3)
    L_00000C24:
    li r3, 0x1f
    bl fn_8003E878
    li r3, 0x0
    bl fn_8003E828
    lwz r3, 0x38(r28)
    addi r0, r3, 0x1
    stw r0, 0x38(r28)
    b L_00001334
    L_00000C44:
    bl fn_800446B0
    cmplwi r3, 0x0
    beq L_00000C64
    li r3, 0x10
    bl fn_8003E878
    li r3, 0x10
    bl fn_8003E828
    b L_00001334
    L_00000C64:
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_4_rodata_98@ha
    addi r6, r4, lbl_802A2B60@l
    li r4, -0x1
    addi r5, r3, lbl_4_rodata_98@l
    lwz r3, 0x178(r6)
    lfs f1, 0x0(r5)
    li r5, 0x0
    li r6, 0x1
    bl fn_8003DBF4
    stw r3, 0x44(r28)
    li r3, 0x2
    li r0, 0x0
    stw r3, 0x34(r28)
    stw r0, 0x38(r28)
    b L_00001334
    L_00000CA4:
    lwz r0, 0x38(r28)
    cmpwi r0, 0x1
    beq L_00000D00
    bge L_00001334
    cmpwi r0, 0x0
    bge L_00000CC0
    b L_00001334
    L_00000CC0:
    li r3, 0xf
    bl fn_8003E878
    li r3, 0xf
    bl fn_8003E828
    bl fn_4_1C54
    li r3, 0x2
    li r4, 0x0
    bl fn_8008FD50
    bl fn_80079580
    lis r3, lbl_4_rodata_98@ha
    lfs f0, lbl_4_rodata_98@l(r3)
    stfs f0, 0x3c(r28)
    lwz r3, 0x38(r28)
    addi r0, r3, 0x1
    stw r0, 0x38(r28)
    b L_00001334
    L_00000D00:
    lis r3, lbl_4_rodata_88@ha
    lfs f2, 0x3c(r28)
    lfs f1, lbl_4_rodata_88@l(r3)
    fcmpo cr0, f2, f1
    ble L_00000D3C
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x3c(r28)
    lfs f0, 0x3c(r28)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne L_00000D3C
    li r0, 0x1
    stw r0, 0x268(r31)
    L_00000D3C:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    blt L_00001334
    li r3, 0x4
    bl fn_8003E504
    lis r3, lbl_802B2900@ha
    lwz r4, 0x44(r28)
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    li r3, 0x0
    li r0, 0x3
    stw r3, 0x44(r28)
    stw r0, 0x34(r28)
    stw r3, 0x38(r28)
    b L_00001334
    L_00000D80:
    lwz r3, 0x38(r28)
    cmpwi r3, 0x0
    bne L_00000D94
    addi r0, r3, 0x1
    stw r0, 0x38(r28)
    L_00000D94:
    lis r3, lbl_802A2B60@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_802A2B60@l
    lfs f1, lbl_80385B08@l(r4)
    lfs f2, 0x160(r5)
    lis r3, lbl_4_rodata_9C@ha
    lfs f0, lbl_4_rodata_9C@l(r3)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x160(r5)
    ble L_00000DC4
    stfs f0, 0x160(r5)
    L_00000DC4:
    li r30, 0x0
    bl fn_4_16C
    cmpwi r3, 0x1
    bgt L_00000DD8
    li r30, 0x1
    L_00000DD8:
    lis r3, lbl_802A2E54@ha
    addi r5, r3, lbl_802A2E54@l
    lbz r7, 0x1(r5)
    clrlwi. r0, r7, 31
    beq L_00000E98
    lis r3, lbl_802A2B60@ha
    li r0, 0x0
    addi r4, r3, lbl_802A2B60@l
    li r3, 0x1
    lbz r6, 0x152(r4)
    slw r0, r3, r0
    lbz r5, 0x3(r5)
    and. r0, r6, r0
    beq L_00000E24
    lha r0, 0x24(r4)
    cmpw r5, r0
    bgt L_00000E24
    li r30, 0x1
    b L_00000E98
    L_00000E24:
    li r0, 0x1
    addi r4, r4, 0x48
    slw r0, r3, r0
    and. r0, r6, r0
    beq L_00000E4C
    lha r0, 0x24(r4)
    cmpw r5, r0
    bgt L_00000E4C
    li r30, 0x1
    b L_00000E98
    L_00000E4C:
    li r0, 0x2
    addi r4, r4, 0x48
    slw r0, r3, r0
    and. r0, r6, r0
    beq L_00000E74
    lha r0, 0x24(r4)
    cmpw r5, r0
    bgt L_00000E74
    li r30, 0x1
    b L_00000E98
    L_00000E74:
    li r0, 0x3
    addi r4, r4, 0x48
    slw r0, r3, r0
    and. r0, r6, r0
    beq L_00000E98
    lha r0, 0x24(r4)
    cmpw r5, r0
    bgt L_00000E98
    li r30, 0x1
    L_00000E98:
    rlwinm. r0, r7, 0, 30, 30
    beq L_00000F4C
    lis r3, lbl_802A2E54@ha
    addi r3, r3, lbl_802A2E54@l
    lbz r0, 0x5(r3)
    cmplwi r0, 0x7
    bne L_00000F08
    lbz r0, 0x8(r3)
    cmplwi r0, 0x4
    bge L_00000F24
    lis r3, lbl_4_rodata_88@ha
    lfs f1, 0x260(r31)
    lfs f0, lbl_4_rodata_88@l(r3)
    fcmpo cr0, f1, f0
    ble L_00000EE8
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x260(r31)
    b L_00000F24
    L_00000EE8:
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_80385B08@ha
    addi r4, r4, lbl_802A2B60@l
    lfs f0, lbl_80385B08@l(r3)
    lfs f1, 0x164(r4)
    fsubs f0, f1, f0
    stfs f0, 0x164(r4)
    b L_00000F24
    L_00000F08:
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_80385B08@ha
    addi r4, r4, lbl_802A2B60@l
    lfs f0, lbl_80385B08@l(r3)
    lfs f1, 0x164(r4)
    fsubs f0, f1, f0
    stfs f0, 0x164(r4)
    L_00000F24:
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_4_rodata_88@ha
    addi r4, r4, lbl_802A2B60@l
    lfs f0, lbl_4_rodata_88@l(r3)
    lfs f1, 0x164(r4)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00000F4C
    stfs f0, 0x164(r4)
    li r30, 0x1
    L_00000F4C:
    cmplwi r30, 0x0
    beq L_00001334
    lis r3, lbl_802A2E54@ha
    li r0, 0x6
    addi r31, r3, lbl_802A2E54@l
    addi r3, r1, 0x18
    stb r0, 0xa(r31)
    li r29, 0x0
    li r4, 0x0
    li r5, 0x10
    bl memset
    lis r3, lbl_802A2E54@ha
    lis r4, lbl_802A2B60@ha
    addi r30, r3, lbl_802A2E54@l
    li r0, 0x2
    addi r3, r1, 0x8
    addi r6, r4, lbl_802A2B60@l
    mr r7, r3
    mr r8, r30
    lbz r9, 0x152(r6)
    li r12, 0x0
    lbz r10, 0x9(r30)
    mtctr r0
    L_00000FA8:
    li r5, 0x1
    li r4, 0x0
    slw r0, r5, r12
    stw r4, 0x0(r7)
    and. r0, r9, r0
    beq L_00001008
    lbz r0, 0x10(r8)
    cmplwi r0, 0x0
    bne L_00000FF4
    lbz r0, 0x14(r8)
    li r4, 0xa
    addi r11, r1, 0x18
    stw r4, 0x0(r7)
    slwi r4, r0, 2
    lwzx r0, r11, r4
    cmpwi r0, 0x0
    bne L_00000FF4
    stwx r5, r11, r4
    addi r29, r29, 0x1
    L_00000FF4:
    cmpw r12, r10
    bne L_00001008
    lwz r4, 0x0(r7)
    addi r0, r4, 0x1
    stw r0, 0x0(r7)
    L_00001008:
    li r5, 0x1
    addi r12, r12, 0x1
    slw r0, r5, r12
    li r4, 0x0
    and. r0, r9, r0
    stw r4, 0x4(r7)
    addi r8, r8, 0x1
    beq L_00001070
    lbz r0, 0x10(r8)
    cmplwi r0, 0x0
    bne L_0000105C
    lbz r0, 0x14(r8)
    li r4, 0xa
    addi r11, r1, 0x18
    stw r4, 0x4(r7)
    slwi r4, r0, 2
    lwzx r0, r11, r4
    cmpwi r0, 0x0
    bne L_0000105C
    stwx r5, r11, r4
    addi r29, r29, 0x1
    L_0000105C:
    cmpw r12, r10
    bne L_00001070
    lwz r4, 0x4(r7)
    addi r0, r4, 0x1
    stw r0, 0x4(r7)
    L_00001070:
    addi r7, r7, 0x8
    addi r8, r8, 0x1
    addi r12, r12, 0x1
    bdnz L_00000FA8
    li r5, 0x0
    li r4, 0x1
    lbz r6, 0x152(r6)
    slw r0, r4, r5
    stb r5, 0xa(r31)
    li r7, -0x1
    and. r0, r6, r0
    beq L_000010B4
    lwz r0, 0x8(r1)
    cmpw r7, r0
    bge L_000010B4
    mr r7, r0
    stb r5, 0xa(r31)
    L_000010B4:
    li r5, 0x1
    slw r0, r4, r5
    and. r0, r6, r0
    beq L_000010D8
    lwz r0, 0xc(r1)
    cmpw r7, r0
    bge L_000010D8
    mr r7, r0
    stb r5, 0xa(r31)
    L_000010D8:
    li r5, 0x2
    slw r0, r4, r5
    and. r0, r6, r0
    beq L_000010FC
    lwz r0, 0x8(r3)
    cmpw r7, r0
    bge L_000010FC
    mr r7, r0
    stb r5, 0xa(r31)
    L_000010FC:
    li r5, 0x3
    slw r0, r4, r5
    and. r0, r6, r0
    beq L_0000111C
    lwz r0, 0xc(r3)
    cmpw r7, r0
    bge L_0000111C
    stb r5, 0xa(r31)
    L_0000111C:
    cmpwi r29, 0x1
    bne L_00001134
    li r0, 0x1
    li r31, 0x0
    sth r0, 0x4c(r28)
    b L_00001140
    L_00001134:
    li r0, 0x0
    li r31, 0x2
    sth r0, 0x4c(r28)
    L_00001140:
    li r29, 0x0
    L_00001144:
    lbz r0, 0x10(r30)
    cmplwi r0, 0x0
    bne L_00001164
    lwz r3, 0x40(r28)
    mr r4, r29
    mr r5, r31
    bl fn_4_18E4
    b L_00001174
    L_00001164:
    lwz r3, 0x40(r28)
    mr r4, r29
    li r5, 0x1
    bl fn_4_18E4
    L_00001174:
    addi r29, r29, 0x1
    addi r30, r30, 0x1
    cmpwi r29, 0x4
    blt L_00001144
    bl fn_8001D1FC
    li r3, 0x4
    li r0, 0x0
    stw r3, 0x34(r28)
    stw r0, 0x38(r28)
    b L_00001334
    L_0000119C:
    lwz r0, 0x38(r28)
    cmpwi r0, 0x1
    beq L_000011E4
    bge L_000011B8
    cmpwi r0, 0x0
    bge L_000011C4
    b L_00001334
    L_000011B8:
    cmpwi r0, 0x3
    bge L_00001334
    b L_00001260
    L_000011C4:
    lis r3, lbl_4_rodata_A0@ha
    li r0, 0x0
    lfs f0, lbl_4_rodata_A0@l(r3)
    stfs f0, 0x3c(r28)
    stw r0, 0x268(r31)
    lwz r3, 0x38(r28)
    addi r0, r3, 0x1
    stw r0, 0x38(r28)
    L_000011E4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_4_rodata_88@ha
    lfs f2, 0x3c(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_4_rodata_88@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x3c(r28)
    lfs f1, 0x3c(r28)
    fcmpo cr0, f1, f0
    bge L_00001334
    lis r3, lbl_802A2B60@ha
    li r0, 0x1
    addi r3, r3, lbl_802A2B60@l
    stb r0, 0x168(r3)
    lha r0, 0x4c(r28)
    cmpwi r0, 0x0
    beq L_00001238
    lis r3, lbl_802A2E54@ha
    addi r3, r3, lbl_802A2E54@l
    lbz r3, 0xa(r3)
    bl fn_8003E484
    L_00001238:
    lis r4, lbl_4_rodata_88@ha
    lis r3, lbl_4_rodata_A4@ha
    lfs f1, lbl_4_rodata_88@l(r4)
    lfs f0, lbl_4_rodata_A4@l(r3)
    stfs f1, 0x48(r28)
    stfs f0, 0x3c(r28)
    lwz r3, 0x38(r28)
    addi r0, r3, 0x1
    stw r0, 0x38(r28)
    b L_00001334
    L_00001260:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x3c(r28)
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x3c(r28)
    lha r0, 0x4c(r28)
    cmpwi r0, 0x0
    beq L_000012C8
    lis r3, lbl_4_rodata_A8@ha
    lis r4, lbl_80385B00@ha
    addi r5, r3, lbl_4_rodata_A8@l
    lfs f1, lbl_80385B00@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_4_rodata_98@ha
    lfs f0, 0x48(r28)
    lfs f3, lbl_4_rodata_98@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x48(r28)
    lfs f0, 0x48(r28)
    fcmpo cr0, f0, f3
    ble L_000012B8
    b L_000012BC
    L_000012B8:
    fmr f3, f0
    L_000012BC:
    stfs f3, 0x48(r28)
    lfs f1, 0x48(r28)
    bl fn_8003FC30
    L_000012C8:
    lwz r0, 0x44(r28)
    cmplwi r0, 0x0
    bne L_0000130C
    lis r3, lbl_4_rodata_74@ha
    lfs f0, 0x3c(r28)
    lfs f1, lbl_4_rodata_74@l(r3)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne L_0000130C
    lis r3, lbl_802A2B60@ha
    li r4, 0x0
    addi r3, r3, lbl_802A2B60@l
    li r5, 0xff
    lwz r3, 0x178(r3)
    li r6, 0x1
    bl fn_8003DBF4
    stw r3, 0x44(r28)
    L_0000130C:
    lis r3, lbl_4_rodata_88@ha
    lfs f1, 0x3c(r28)
    lfs f0, lbl_4_rodata_88@l(r3)
    fcmpo cr0, f1, f0
    bge L_00001334
    lwz r4, 0x38(r28)
    li r3, 0x7
    addi r0, r4, 0x1
    stw r0, 0x38(r28)
    bl fn_8001D398
    L_00001334:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

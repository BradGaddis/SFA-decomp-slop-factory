#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern "C" u8 s10y_d_lbl_12_bss_0[];
extern "C" u8 s10y_d_lbl_12_bss_4[];
extern "C" u8 s10y_d_lbl_12_data_0[];
extern "C" u8 s10y_d_lbl_12_rodata_70[];
extern "C" u8 s10y_d_lbl_12_rodata_74[];
extern "C" u8 s10y_d_lbl_12_rodata_78[];
extern "C" u8 s10y_d_lbl_12_rodata_7C[];
extern "C" u8 s10y_d_lbl_12_rodata_80[];
extern "C" u8 s10y_d_lbl_80223560[];
extern "C" u8 s10y_d_lbl_802A2B50[];
extern "C" u8 s10y_d_lbl_802A2B60[];
extern "C" u8 s10y_d_lbl_802A2D20[];
extern "C" u8 s10y_d_lbl_802B2900[];
extern "C" u8 s10y_d_lbl_80385AF4[];
extern "C" u8 s10y_d_lbl_80385B08[];
extern "C" void fn_12_B7C(void);
extern "C" void fn_8001AF34(void);
extern "C" void fn_8001D398(void);
extern "C" void fn_8001D458(void);
extern "C" void fn_8001D4F8(void);
extern "C" void fn_8001DC3C(void);
extern "C" void fn_8001DCD4(void);
extern "C" void fn_8001E04C(void);
extern "C" void fn_8003CE84(void);
extern "C" void fn_8003CFD0(void);
extern "C" void fn_8003DBDC(void);
extern "C" void fn_8003DBF4(void);
extern "C" void fn_8003E828(void);
extern "C" void fn_8003E878(void);
extern "C" void fn_800433EC(void);
extern "C" void fn_80050F24(void);
extern "C" void fn_80057E9C(void);
extern "C" void fn_80059138(void);
extern "C" void fn_8007323C(void);
extern "C" void fn_80073C40(void);
extern "C" void fn_800796A4(void);
extern "C" void fn_8008A00C(void);
extern "C" void fn_8008FD50(void);
extern "C" void fn_800B4028(void);
extern "C" void fn_800C29C4(void);
extern "C" void fn_800D12E8(void);
extern "C" void fn_800D309C(void);
extern "C" void fn_800FCC74(void);
extern "C" void fn_80107118(void);
extern "C" void fn_8010712C(void);
extern "C" void fn_8010C3C4(void);
extern "C" void fn_8010C6BC(void);
extern "C" void fn_8010C758(void);
extern "C" void fn_801143CC(void);
extern "C" void fn_8011442C(void);
extern "C" void fn_80114454(void);
extern "C" void fn_80114A18(void);
extern "C" void fn_80123EA4(void);

extern "C" asm void fn_12_330(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bl fn_8001DCD4
    lis r3, s10y_d_lbl_802A2B60@ha
    addi r30, r3, s10y_d_lbl_802A2B60@l
    lbz r0, 0x14c(r30)
    cmplwi r0, 0x0
    beq L_00000374
    li r3, 0x7
    bl fn_8001D398
    b L_00000B5C
    L_00000374:
    lhz r0, 0x148(r30)
    cmplwi r0, 0x0
    bne L_0000038C
    lwz r3, 0x15c(r30)
    addi r0, r3, 0x1
    stw r0, 0x15c(r30)
    L_0000038C:
    lhz r0, 0x148(r30)
    clrlwi. r0, r0, 31
    bne L_00000B5C
    lis r3, s10y_d_lbl_12_bss_0@ha
    lwz r0, s10y_d_lbl_12_bss_0@l(r3)
    cmplwi r0, 0x0
    beq L_000003C8
    bl fn_8001AF34
    cmpwi r3, 0x0
    bgt L_000003C8
    li r3, 0x1000
    bl fn_80059138
    cmpwi r3, 0x0
    beq L_000003C8
    bl fn_80057E9C
    L_000003C8:
    lhz r0, 0x148(r30)
    clrlwi. r0, r0, 31
    bne L_00000B5C
    lwz r0, 0x34(r31)
    cmpwi r0, 0x3
    beq L_0000085C
    bge L_000003FC
    cmpwi r0, 0x1
    beq L_000004F4
    bge L_000006E8
    cmpwi r0, 0x0
    bge L_0000040C
    b L_00000B5C
    L_000003FC:
    cmpwi r0, 0x5
    beq L_00000680
    bge L_00000B5C
    b L_00000A48
    L_0000040C:
    lwz r0, 0x38(r31)
    cmpwi r0, 0x1
    beq L_00000474
    bge L_00000B5C
    cmpwi r0, 0x0
    bge L_00000428
    b L_00000B5C
    L_00000428:
    lis r3, s10y_d_lbl_802A2B60@ha
    li r0, 0x0
    addi r4, r3, s10y_d_lbl_802A2B60@l
    mr r3, r31
    stw r0, 0x15c(r4)
    bl fn_12_B7C
    li r3, 0x0
    bl fn_8003E878
    li r3, 0x0
    bl fn_8003E828
    bl fn_8010C758
    bl fn_80114454
    bl fn_8001DC3C
    li r3, 0x1
    bl fn_8001D398
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    b L_00000B5C
    L_00000474:
    lis r3, s10y_d_lbl_802A2B60@ha
    addi r3, r3, s10y_d_lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x3
    blt L_00000B5C
    lha r3, 0x150(r3)
    bl fn_8010712C
    lis r3, s10y_d_lbl_12_rodata_70@ha
    lfs f1, s10y_d_lbl_12_rodata_70@l(r3)
    fmr f2, f1
    fmr f3, f1
    bl fn_80107118
    lis r3, s10y_d_lbl_80385AF4@ha
    li r0, 0x3c
    addi r4, r3, s10y_d_lbl_80385AF4@l
    li r3, 0x1
    stw r0, 0x0(r4)
    bl fn_8003E878
    lis r3, s10y_d_lbl_802A2B60@ha
    addi r3, r3, s10y_d_lbl_802A2B60@l
    lbz r3, 0x13c(r3)
    bl fn_8010C6BC
    bl fn_8010C3C4
    li r3, 0x4
    bl fn_8001D398
    li r3, 0x5
    bl fn_8001D398
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x34(r31)
    stw r0, 0x38(r31)
    b L_00000B5C
    L_000004F4:
    lwz r0, 0x38(r31)
    cmpwi r0, 0x1
    beq L_00000594
    bge L_00000B5C
    cmpwi r0, 0x0
    bge L_00000510
    b L_00000B5C
    L_00000510:
    li r3, 0x1
    bl fn_8008A00C
    li r3, 0x1
    bl fn_8003E828
    lis r3, s10y_d_lbl_12_bss_0@ha
    li r0, 0x1
    stw r0, s10y_d_lbl_12_bss_0@l(r3)
    lwz r4, 0x48(r31)
    cmplwi r4, 0x0
    beq L_0000054C
    lis r3, s10y_d_lbl_802B2900@ha
    addi r3, r3, s10y_d_lbl_802B2900@l
    bl fn_8003CFD0
    li r0, 0x0
    stw r0, 0x48(r31)
    L_0000054C:
    lis r4, s10y_d_lbl_802A2B60@ha
    lis r3, s10y_d_lbl_12_rodata_74@ha
    addi r6, r4, s10y_d_lbl_802A2B60@l
    li r4, 0xff
    addi r5, r3, s10y_d_lbl_12_rodata_74@l
    lwz r3, 0x178(r6)
    lfs f1, 0x0(r5)
    li r5, 0x0
    li r6, 0x1
    bl fn_8003DBF4
    stw r3, 0x48(r31)
    bl fn_8001D4F8
    bl fn_80123EA4
    li r0, 0x0
    sth r0, 0x148(r30)
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    L_00000594:
    lwz r3, 0x48(r31)
    cmplwi r3, 0x0
    beq L_000005C4
    bl fn_8003DBDC
    cmplwi r3, 0x0
    beq L_000005C4
    lis r3, s10y_d_lbl_802B2900@ha
    lwz r4, 0x48(r31)
    addi r3, r3, s10y_d_lbl_802B2900@l
    bl fn_8003CFD0
    li r0, 0x0
    stw r0, 0x48(r31)
    L_000005C4:
    lis r3, s10y_d_lbl_802A2B60@ha
    addi r5, r3, s10y_d_lbl_802A2B60@l
    lbz r0, 0x142(r5)
    cmplwi r0, 0x5
    bne L_00000638
    lis r4, s10y_d_lbl_80385B08@ha
    lis r3, s10y_d_lbl_12_rodata_78@ha
    lfs f1, 0x160(r5)
    lfs f2, s10y_d_lbl_80385B08@l(r4)
    lfs f0, s10y_d_lbl_12_rodata_78@l(r3)
    fadds f1, f1, f2
    fcmpo cr0, f1, f0
    stfs f1, 0x160(r5)
    ble L_00000600
    stfs f0, 0x160(r5)
    L_00000600:
    lis r4, s10y_d_lbl_802A2B60@ha
    lis r3, s10y_d_lbl_12_rodata_70@ha
    addi r4, r4, s10y_d_lbl_802A2B60@l
    lfs f0, s10y_d_lbl_12_rodata_70@l(r3)
    lfs f1, 0x164(r4)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    stfs f1, 0x164(r4)
    bge L_00000628
    stfs f0, 0x164(r4)
    L_00000628:
    lis r3, s10y_d_lbl_12_bss_0@ha
    li r0, 0x1
    stw r0, s10y_d_lbl_12_bss_0@l(r3)
    b L_00000B5C
    L_00000638:
    lis r3, s10y_d_lbl_12_bss_0@ha
    li r4, 0x0
    cmplwi r0, 0x6
    stw r4, s10y_d_lbl_12_bss_0@l(r3)
    blt L_00000B5C
    lis r3, s10y_d_lbl_802A2D20@ha
    addi r3, r3, s10y_d_lbl_802A2D20@l
    lbz r0, 0xa8(r3)
    cmplwi r0, 0x0
    beq L_00000670
    li r0, 0x2
    stw r0, 0x34(r31)
    stw r4, 0x38(r31)
    b L_00000B5C
    L_00000670:
    li r0, 0x5
    stw r0, 0x34(r31)
    stw r4, 0x38(r31)
    b L_00000B5C
    L_00000680:
    lwz r0, 0x38(r31)
    cmpwi r0, 0x1
    beq L_00000B5C
    bge L_00000B5C
    cmpwi r0, 0x0
    bge L_0000069C
    b L_00000B5C
    L_0000069C:
    lis r3, s10y_d_lbl_802A2D20@ha
    lis r4, s10y_d_lbl_80385B08@ha
    addi r5, r3, s10y_d_lbl_802A2D20@l
    lfs f1, s10y_d_lbl_80385B08@l(r4)
    lfs f2, 0xb4(r5)
    lis r3, s10y_d_lbl_12_rodata_70@ha
    lfs f0, s10y_d_lbl_12_rodata_70@l(r3)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0xb4(r5)
    cror eq, lt, eq
    bne L_00000B5C
    stfs f0, 0xb4(r5)
    li r3, 0x7
    bl fn_8001D398
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    b L_00000B5C
    L_000006E8:
    lwz r0, 0x38(r31)
    cmpwi r0, 0x1
    beq L_00000748
    bge L_00000704
    cmpwi r0, 0x0
    bge L_00000710
    b L_00000B5C
    L_00000704:
    cmpwi r0, 0x3
    bge L_00000B5C
    b L_000007E0
    L_00000710:
    lis r3, s10y_d_lbl_802A2D20@ha
    lbz r0, s10y_d_lbl_802A2D20@l(r3)
    extsb. r0, r0
    bgt L_0000072C
    li r3, 0x6
    li r4, 0x2
    bl fn_8008FD50
    L_0000072C:
    bl fn_800C29C4
    lis r3, s10y_d_lbl_12_rodata_70@ha
    lfs f0, s10y_d_lbl_12_rodata_70@l(r3)
    stfs f0, 0x3c(r31)
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    L_00000748:
    lis r4, s10y_d_lbl_80385B08@ha
    lis r3, s10y_d_lbl_12_rodata_7C@ha
    lfs f2, 0x3c(r31)
    lfs f1, s10y_d_lbl_80385B08@l(r4)
    lfs f0, s10y_d_lbl_12_rodata_7C@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x3c(r31)
    lfs f1, 0x3c(r31)
    fcmpo cr0, f1, f0
    ble L_00000B5C
    lwz r4, 0x48(r31)
    cmplwi r4, 0x0
    beq L_00000790
    lis r3, s10y_d_lbl_802B2900@ha
    addi r3, r3, s10y_d_lbl_802B2900@l
    bl fn_8003CFD0
    li r0, 0x0
    stw r0, 0x48(r31)
    L_00000790:
    lis r4, s10y_d_lbl_802A2B60@ha
    lis r3, s10y_d_lbl_12_rodata_80@ha
    addi r6, r4, s10y_d_lbl_802A2B60@l
    li r4, 0x0
    addi r5, r3, s10y_d_lbl_12_rodata_80@l
    lwz r3, 0x178(r6)
    lfs f1, 0x0(r5)
    li r5, 0xff
    li r6, 0x1
    bl fn_8003DBF4
    lis r4, s10y_d_lbl_802A2B60@ha
    stw r3, 0x48(r31)
    addi r3, r4, s10y_d_lbl_802A2B60@l
    lhz r0, 0x14a(r3)
    ori r0, r0, 0x400
    sth r0, 0x14a(r3)
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    b L_00000B5C
    L_000007E0:
    lwz r3, 0x48(r31)
    bl fn_8003DBDC
    cmplwi r3, 0x0
    beq L_00000B5C
    bl fn_8001E04C
    li r3, 0x0
    bl fn_8003E828
    lis r3, s10y_d_lbl_802A2D20@ha
    lis r5, s10y_d_lbl_802A2B60@ha
    addi r4, r3, s10y_d_lbl_802A2D20@l
    li r7, 0x1
    addi r6, r5, s10y_d_lbl_802A2B60@l
    lbz r3, 0x0(r4)
    lbz r5, 0x177(r6)
    rlwimi r5, r7, 1, 30, 30
    extsb. r0, r3
    stb r5, 0x177(r6)
    ble L_00000844
    subi r0, r3, 0x1
    li r3, 0x3
    stb r0, 0x0(r4)
    li r0, 0x0
    stw r3, 0x34(r31)
    stw r0, 0x38(r31)
    b L_00000B5C
    L_00000844:
    stb r7, 0x1(r4)
    li r3, 0x4
    li r0, 0x0
    stw r3, 0x34(r31)
    stw r0, 0x38(r31)
    b L_00000B5C
    L_0000085C:
    lwz r0, 0x38(r31)
    cmpwi r0, 0x5
    beq L_00000A1C
    bge L_00000A0C
    cmpwi r0, 0x0
    beq L_00000878
    b L_00000A0C
    L_00000878:
    lis r3, s10y_d_lbl_802A2B60@ha
    lis r4, s10y_d_lbl_802B2900@ha
    addi r30, r3, s10y_d_lbl_802A2B60@l
    addi r3, r4, s10y_d_lbl_802B2900@l
    lwz r4, 0x188(r30)
    bl fn_8003CE84
    lis r3, s10y_d_lbl_802A2B60@ha
    lis r5, s10y_d_lbl_802B2900@ha
    addi r4, r3, s10y_d_lbl_802A2B60@l
    lwz r4, 0x18c(r4)
    addi r3, r5, s10y_d_lbl_802B2900@l
    bl fn_8003CE84
    lis r3, s10y_d_lbl_802A2B60@ha
    lis r5, s10y_d_lbl_802B2900@ha
    addi r4, r3, s10y_d_lbl_802A2B60@l
    lwz r4, 0x190(r4)
    addi r3, r5, s10y_d_lbl_802B2900@l
    bl fn_8003CE84
    lis r3, s10y_d_lbl_802A2B60@ha
    lis r5, s10y_d_lbl_802B2900@ha
    addi r4, r3, s10y_d_lbl_802A2B60@l
    lwz r4, 0x184(r4)
    addi r3, r5, s10y_d_lbl_802B2900@l
    bl fn_8003CE84
    lis r4, s10y_d_lbl_802A2B60@ha
    lis r3, s10y_d_lbl_802A2D20@ha
    addi r5, r4, s10y_d_lbl_802A2B60@l
    li r6, 0x0
    addi r3, r3, s10y_d_lbl_802A2D20@l
    lbz r4, 0x177(r5)
    rlwimi r4, r6, 0, 31, 31
    lbz r0, 0xae(r3)
    stb r4, 0x177(r5)
    clrlwi r4, r4, 24
    rlwimi r4, r6, 1, 30, 30
    cmplwi r0, 0x0
    stb r4, 0x177(r5)
    beq L_00000918
    lbz r0, 0xaf(r3)
    b L_00000930
    L_00000918:
    lbz r0, 0x13c(r5)
    lis r3, s10y_d_lbl_80223560@ha
    addi r3, r3, s10y_d_lbl_80223560@l
    mulli r0, r0, 0x14
    add r3, r3, r0
    lha r0, 0x8(r3)
    L_00000930:
    lis r4, s10y_d_lbl_802A2B60@ha
    extsh r3, r0
    addi r29, r4, s10y_d_lbl_802A2B60@l
    sth r0, 0x150(r29)
    bl fn_8010712C
    lis r3, s10y_d_lbl_12_rodata_70@ha
    lfs f1, s10y_d_lbl_12_rodata_70@l(r3)
    fmr f2, f1
    fmr f3, f1
    bl fn_80107118
    lis r4, s10y_d_lbl_12_rodata_70@ha
    lha r3, 0x150(r29)
    lfs f1, s10y_d_lbl_12_rodata_70@l(r4)
    bl fn_80114A18
    bl fn_80073C40
    li r3, 0x0
    bl fn_8007323C
    li r3, 0x1
    bl fn_8007323C
    bl fn_800B4028
    bl fn_800FCC74
    bl fn_800D309C
    bl fn_800D12E8
    lis r3, s10y_d_lbl_802A2D20@ha
    lbz r0, s10y_d_lbl_802A2D20@l(r3)
    extsb. r0, r0
    blt L_000009FC
    li r3, 0x0
    bl fn_8001D458
    lis r3, s10y_d_lbl_802A2D20@ha
    lis r4, s10y_d_lbl_802A2B60@ha
    addi r5, r3, s10y_d_lbl_802A2D20@l
    lwz r3, 0x188(r30)
    lbz r0, 0x0(r5)
    addi r4, r4, s10y_d_lbl_802A2B60@l
    stb r0, 0x15(r4)
    bl fn_80050F24
    lis r4, s10y_d_lbl_802A2B60@ha
    mr r29, r3
    addi r5, r4, s10y_d_lbl_802A2B60@l
    lis r4, s10y_d_lbl_802A2B50@ha
    lwz r3, 0x17c(r5)
    addi r6, r4, s10y_d_lbl_802A2B50@l
    lbz r5, 0x143(r5)
    mr r7, r6
    mr r8, r29
    li r4, 0x0
    bl fn_800796A4
    mr r4, r29
    li r3, 0x0
    bl fn_800433EC
    L_000009FC:
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    b L_00000B5C
    L_00000A0C:
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    b L_00000B5C
    L_00000A1C:
    bl fn_8010C758
    bl fn_80114454
    li r3, 0x4
    bl fn_8001D398
    li r3, 0x5
    bl fn_8001D398
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x34(r31)
    stw r0, 0x38(r31)
    b L_00000B5C
    L_00000A48:
    lis r3, s10y_d_lbl_12_bss_0@ha
    li r12, 0x1
    stw r12, s10y_d_lbl_12_bss_0@l(r3)
    lwz r0, 0x38(r31)
    cmpwi r0, 0x1
    beq L_00000B48
    bge L_00000B5C
    cmpwi r0, 0x0
    bge L_00000A70
    b L_00000B5C
    L_00000A70:
    lis r4, s10y_d_lbl_802A2B60@ha
    lis r3, s10y_d_lbl_12_bss_4@ha
    addi r10, r3, s10y_d_lbl_12_bss_4@l
    addi r11, r4, s10y_d_lbl_802A2B60@l
    lbz r0, 0x0(r10)
    lhz r3, 0x14a(r11)
    extsb. r0, r0
    ori r3, r3, 0x400
    sth r3, 0x14a(r11)
    bne L_00000ADC
    lis r3, s10y_d_lbl_12_data_0@ha
    lwz r9, 0x17c(r11)
    addi r8, r3, s10y_d_lbl_12_data_0@l
    lwz r7, 0x180(r11)
    lwz r6, 0x184(r11)
    lwz r5, 0x188(r11)
    lwz r4, 0x18c(r11)
    lwz r3, 0x190(r11)
    lwz r0, 0x194(r11)
    stw r9, 0x0(r8)
    stw r7, 0x4(r8)
    stw r6, 0x8(r8)
    stw r5, 0xc(r8)
    stw r4, 0x10(r8)
    stw r3, 0x14(r8)
    stw r0, 0x18(r8)
    stb r12, 0x0(r10)
    L_00000ADC:
    lis r4, s10y_d_lbl_12_data_0@ha
    lis r3, s10y_d_lbl_802B2900@ha
    addi r28, r4, s10y_d_lbl_12_data_0@l
    li r29, 0x0
    addi r30, r3, s10y_d_lbl_802B2900@l
    L_00000AF0:
    lwz r4, 0x0(r28)
    mr r3, r30
    bl fn_8003CE84
    lwz r4, 0x0(r28)
    mr r3, r30
    bl fn_8003CFD0
    addi r29, r29, 0x1
    addi r28, r28, 0x4
    cmplwi r29, 0x7
    blt L_00000AF0
    lis r3, s10y_d_lbl_802B2900@ha
    lwz r4, 0x48(r31)
    addi r3, r3, s10y_d_lbl_802B2900@l
    bl fn_8003CFD0
    lis r3, s10y_d_lbl_802A2D20@ha
    li r0, 0x0
    addi r3, r3, s10y_d_lbl_802A2D20@l
    stb r0, 0xae(r3)
    bl fn_801143CC
    lwz r3, 0x38(r31)
    addi r0, r3, 0x1
    stw r0, 0x38(r31)
    L_00000B48:
    bl fn_8011442C
    cmpwi r3, 0x0
    bne L_00000B5C
    li r3, 0x7
    bl fn_8001D398
    L_00000B5C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

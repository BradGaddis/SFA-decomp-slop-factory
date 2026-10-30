#include "types.h"

extern void fn_8002045C();
extern void fn_8015D1C4();
extern void fn_8015E874();
extern u8 lbl_16_data_360[];
extern u8 lbl_16_data_370[];
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_2C0[];
extern u8 lbl_16_rodata_2C4[];

asm void fn_16_24C8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x30
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    mr r31, r3
    bl fn_8015D1C4
    lis r4, lbl_16_data_360@ha
    addi r3, r1, 0x10
    addi r4, r4, lbl_16_data_360@l
    addi r5, r31, 0x80
    bl fn_8015E874
    addi r3, r1, 0x10
    mr r4, r3
    bl fn_8002045C
    lis r3, lbl_16_rodata_23C@ha
    lfs f1, 0x10(r1)
    lfs f2, lbl_16_rodata_23C@l(r3)
    li r0, 0x0
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_0000256C
    lis r3, lbl_16_rodata_2C0@ha
    lfs f0, lbl_16_rodata_2C0@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000256C
    lfs f1, 0x14(r1)
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_0000256C
    lis r3, lbl_16_rodata_2C4@ha
    lfs f0, lbl_16_rodata_2C4@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000256C
    lfs f0, 0x18(r1)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne L_0000256C
    li r0, 0x1
    L_0000256C:
    lis r3, lbl_16_data_370@ha
    stb r0, 0x33d(r31)
    addi r4, r3, lbl_16_data_370@l
    addi r5, r31, 0x80
    addi r3, r1, 0x10
    bl fn_8015E874
    addi r3, r1, 0x10
    mr r4, r3
    bl fn_8002045C
    lis r3, lbl_16_rodata_23C@ha
    lfs f1, 0x10(r1)
    lfs f2, lbl_16_rodata_23C@l(r3)
    li r0, 0x0
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_000025F0
    lis r3, lbl_16_rodata_2C0@ha
    lfs f0, lbl_16_rodata_2C0@l(r3)
    fcmpo cr0, f1, f0
    bge L_000025F0
    lfs f1, 0x14(r1)
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_000025F0
    lis r3, lbl_16_rodata_2C4@ha
    lfs f0, lbl_16_rodata_2C4@l(r3)
    fcmpo cr0, f1, f0
    bge L_000025F0
    lfs f0, 0x18(r1)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne L_000025F0
    li r0, 0x1
    L_000025F0:
    stb r0, 0x33e(r31)
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}

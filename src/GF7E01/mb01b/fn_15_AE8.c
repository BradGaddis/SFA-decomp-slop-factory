#include "types.h"

extern M2C_UNK jumptable_15_data_124;
extern M2C_UNK jumptable_15_data_140;
extern M2C_UNK lbl_15_data_20;
extern M2C_UNK lbl_15_rodata_100;
extern M2C_UNK lbl_15_rodata_104;
extern M2C_UNK lbl_15_rodata_108;
extern M2C_UNK lbl_15_rodata_10C;
extern M2C_UNK lbl_15_rodata_110;
extern M2C_UNK lbl_15_rodata_114;
extern M2C_UNK lbl_15_rodata_118;
extern M2C_UNK lbl_15_rodata_11C;
extern M2C_UNK lbl_15_rodata_120;
extern M2C_UNK lbl_15_rodata_124;
extern M2C_UNK lbl_15_rodata_128;
extern M2C_UNK lbl_15_rodata_12C;
extern M2C_UNK lbl_15_rodata_130;
extern M2C_UNK lbl_15_rodata_134;
extern M2C_UNK lbl_15_rodata_138;
extern M2C_UNK lbl_15_rodata_13C;
extern M2C_UNK lbl_15_rodata_140;
extern M2C_UNK lbl_15_rodata_144;
extern M2C_UNK lbl_15_rodata_B4;
extern M2C_UNK lbl_15_rodata_C0;
extern M2C_UNK lbl_15_rodata_E8;
extern M2C_UNK lbl_15_rodata_EC;
extern M2C_UNK lbl_15_rodata_F0;
extern M2C_UNK lbl_15_rodata_F4;
extern M2C_UNK lbl_15_rodata_F8;
extern M2C_UNK lbl_15_rodata_FC;
extern M2C_UNK lbl_80385B00;
extern M2C_UNK lbl_80385B08;
extern M2C_UNK lbl_80386170;
extern void fn_15_1ECC(void);
extern void fn_8003C180(void);
extern void fn_8003C370(void);
extern void fn_800547D4(void);
extern void fn_800547E8(void);
extern void fn_80091E9C(void);
extern void fn_800B4B2C(void);
extern void fn_800D22B4(void);
extern void fn_800D235C(void);
extern void fn_800D2718(void);
extern void fn_800D335C(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015ECE4(void);

asm void fn_15_AE8(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stfd f28, 0xc0(r1)
    psq_st f28, 0xc8(r1), 0, 0
    stfd f27, 0xb0(r1)
    psq_st f27, 0xb8(r1), 0, 0
    stfd f26, 0xa0(r1)
    psq_st f26, 0xa8(r1), 0, 0
    stfd f25, 0x90(r1)
    psq_st f25, 0x98(r1), 0, 0
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    mr r31, r3
    lbz r3, 0x130(r3)
    lbz r0, 0x12f(r31)
    cmplw r3, r0
    beq L_00000BC0
    lis r4, lbl_15_rodata_E8@ha
    lis r3, 0x1
    lfs f1, 0x104(r31)
    subi r0, r3, 0x7ffe
    lfs f0, lbl_15_rodata_E8@l(r4)
    fadds f0, f1, f0
    stfs f0, 0x104(r31)
    lbz r3, 0x12f(r31)
    stb r3, 0x130(r31)
    stw r0, 0xc4(r31)
    lbz r0, 0x130(r31)
    cmplwi r0, 0xff
    bne L_00000BC0
    li r0, 0x2
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    li r5, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    li r3, 0x1
    sth r5, 0xf8(r31)
    li r0, 0xa
    stfs f0, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r4, 0x124(r31)
    addi r4, r4, 0x1
    stb r4, 0x124(r31)
    stb r3, 0x125(r31)
    stb r5, 0x12d(r31)
    stb r3, 0x138(r31)
    stb r0, 0x124(r31)
    L_00000BC0:
    lbz r0, 0x125(r31)
    cmplwi r0, 0x0
    bne L_00000EBC
    lbz r0, 0x124(r31)
    cmplwi r0, 0x11
    bgt L_00000EBC
    lis r3, jumptable_15_data_140@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_15_data_140@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r5, 0x1
    lis r3, lbl_15_rodata_C0@ha
    stb r5, 0x144(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    li r0, 0x0
    lis r3, lbl_15_rodata_EC@ha
    sth r0, 0xf6(r31)
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r0, r3, 0x1
    stb r0, 0x124(r31)
    stb r5, 0x125(r31)
    b L_00000EBC
    bl fn_800B4B2C
    cmpwi r3, 0x0
    bne L_00000EBC
    li r5, 0x1
    lis r3, lbl_15_rodata_C0@ha
    stb r5, 0x145(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    li r0, 0x0
    lis r3, lbl_15_rodata_F0@ha
    sth r0, 0xf6(r31)
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    lfs f0, lbl_15_rodata_F0@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r0, r3, 0x1
    stb r0, 0x124(r31)
    stb r5, 0x125(r31)
    b L_00000EBC
    li r5, 0x1
    lis r3, lbl_15_rodata_C0@ha
    stb r5, 0x138(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    li r0, 0x0
    lis r3, lbl_15_rodata_EC@ha
    sth r0, 0xf6(r31)
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r0, r3, 0x1
    stb r0, 0x124(r31)
    stb r5, 0x125(r31)
    b L_00000EBC
    li r5, 0x1
    lis r3, lbl_15_rodata_C0@ha
    stb r5, 0x146(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    li r0, 0x3
    lis r3, lbl_15_rodata_F4@ha
    sth r0, 0xf6(r31)
    li r0, 0x0
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    lfs f0, lbl_15_rodata_F4@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r0, r3, 0x1
    stb r0, 0x124(r31)
    stb r5, 0x125(r31)
    b L_00000EBC
    li r0, 0x0
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    lis r3, lbl_15_rodata_F8@ha
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    li r0, 0x1
    lfs f0, lbl_15_rodata_F8@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r3, r3, 0x1
    stb r3, 0x124(r31)
    stb r0, 0x125(r31)
    b L_00000EBC
    li r0, 0x4
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    li r0, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    sth r0, 0xf8(r31)
    li r0, 0x1
    stfs f0, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r3, r3, 0x1
    stb r3, 0x124(r31)
    stb r0, 0x125(r31)
    b L_00000EBC
    li r0, 0x0
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    lis r3, lbl_15_rodata_F8@ha
    lfs f1, 0x0(r4)
    sth r0, 0xf8(r31)
    li r0, 0x3
    lfs f0, lbl_15_rodata_F8@l(r3)
    li r3, 0x1
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r4, 0x124(r31)
    addi r4, r4, 0x1
    stb r4, 0x124(r31)
    stb r3, 0x125(r31)
    stb r0, 0x124(r31)
    b L_00000EBC
    li r5, 0x1
    lis r3, lbl_15_rodata_C0@ha
    sth r5, 0xf6(r31)
    addi r4, r3, lbl_15_rodata_C0@l
    li r0, 0x0
    lis r3, lbl_15_rodata_EC@ha
    sth r0, 0xf8(r31)
    lfs f1, 0x0(r4)
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f1, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r0, r3, 0x1
    stb r0, 0x124(r31)
    stb r5, 0x125(r31)
    b L_00000EBC
    li r0, 0x5
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    li r0, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    sth r0, 0xf8(r31)
    li r0, 0x1
    stfs f0, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r3, r3, 0x1
    stb r3, 0x124(r31)
    stb r0, 0x125(r31)
    b L_00000EBC
    li r0, 0x6
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    li r0, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    sth r0, 0xf8(r31)
    li r0, 0x1
    stfs f0, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r3, 0x124(r31)
    addi r3, r3, 0x1
    stb r3, 0x124(r31)
    stb r0, 0x125(r31)
    b L_00000EBC
    li r0, 0x4
    lis r3, lbl_15_rodata_C0@ha
    sth r0, 0xf6(r31)
    li r0, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    li r3, 0x1
    sth r0, 0xf8(r31)
    li r0, 0xa
    stfs f0, 0xfc(r31)
    stfs f0, 0x104(r31)
    lbz r4, 0x124(r31)
    addi r4, r4, 0x1
    stb r4, 0x124(r31)
    stb r3, 0x125(r31)
    stb r0, 0x124(r31)
    L_00000EBC:
    lha r0, 0xf6(r31)
    cmplwi r0, 0x6
    bgt L_00001E7C
    lis r3, jumptable_15_data_124@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_15_data_124@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x1
    stb r0, 0x12a(r31)
    lwz r0, 0xc4(r31)
    cntlzw r0, r0
    extrwi r0, r0, 8, 19
    stb r0, 0x12d(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x0
    bne L_00000F28
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x0
    beq L_00000F1C
    lis r3, 0x1
    addi r0, r3, -0x8000
    stw r0, 0xc4(r31)
    L_00000F1C:
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    L_00000F28:
    lfs f1, 0xfc(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00000F44
    li r0, 0x0
    stb r0, 0x125(r31)
    L_00000F44:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x70
    fadds f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xd0(r31)
    lfs f4, 0xd4(r31)
    fneg f3, f1
    lfs f1, 0x11c(r31)
    lfs f2, 0x118(r31)
    fsubs f1, f4, f1
    fsubs f2, f3, f2
    stfs f0, 0x78(r1)
    stfs f1, 0x74(r1)
    stfs f2, 0x70(r1)
    bl fn_8015ECE4
    lis r5, lbl_15_rodata_100@ha
    lis r4, lbl_15_rodata_104@ha
    lis r3, lbl_15_rodata_108@ha
    lis r6, lbl_15_rodata_FC@ha
    fmr f5, f1
    lfs f1, lbl_15_rodata_FC@l(r6)
    lfs f2, lbl_15_rodata_100@l(r5)
    lfs f3, lbl_15_rodata_104@l(r4)
    lfs f4, lbl_15_rodata_108@l(r3)
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001E7C
    lis r4, lbl_15_rodata_10C@ha
    lis r3, lbl_80385B00@ha
    lfs f2, lbl_15_rodata_10C@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f25, f2, f0
    fcmpo cr0, f1, f25
    ble L_00000FE8
    b L_00000FEC
    L_00000FE8:
    fmr f25, f1
    L_00000FEC:
    addi r3, r1, 0x70
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x70
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x70(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x74(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r0, 0x1
    stb r0, 0x12a(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x0
    bne L_00001064
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x1
    beq L_00001058
    lis r3, 0x1
    subi r0, r3, 0x7fff
    stw r0, 0xc4(r31)
    L_00001058:
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    L_00001064:
    lfs f1, 0xfc(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001080
    li r0, 0x0
    stb r0, 0x125(r31)
    L_00001080:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x64
    fadds f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xd0(r31)
    lfs f4, 0xd4(r31)
    fneg f3, f1
    lfs f1, 0x11c(r31)
    lfs f2, 0x118(r31)
    fsubs f1, f4, f1
    fsubs f2, f3, f2
    stfs f0, 0x6c(r1)
    stfs f1, 0x68(r1)
    stfs f2, 0x64(r1)
    bl fn_8015ECE4
    lis r5, lbl_15_rodata_100@ha
    lis r4, lbl_15_rodata_104@ha
    lis r3, lbl_15_rodata_108@ha
    lis r6, lbl_15_rodata_FC@ha
    fmr f5, f1
    lfs f1, lbl_15_rodata_FC@l(r6)
    lfs f2, lbl_15_rodata_100@l(r5)
    lfs f3, lbl_15_rodata_104@l(r4)
    lfs f4, lbl_15_rodata_108@l(r3)
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001E7C
    lis r4, lbl_15_rodata_10C@ha
    lis r3, lbl_80385B00@ha
    lfs f2, lbl_15_rodata_10C@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f25, f2, f0
    fcmpo cr0, f1, f25
    ble L_00001124
    b L_00001128
    L_00001124:
    fmr f25, f1
    L_00001128:
    addi r3, r1, 0x64
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x64
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x64(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x68(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r3, 0x0
    stb r3, 0x12a(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x0
    bne L_000011A4
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x0
    bne L_000011B4
    lis r3, 0x1
    subi r0, r3, 0x7ff7
    stw r0, 0xc4(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_000011B4
    L_000011A4:
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x1
    bne L_000011B4
    stb r3, 0x125(r31)
    L_000011B4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_80385B08@l(r4)
    lfs f2, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x58
    fadds f0, f1, f0
    stfs f0, 0xfc(r31)
    lfs f0, 0x11c(r31)
    lfs f1, 0x118(r31)
    fsubs f0, f2, f0
    fsubs f1, f2, f1
    stfs f2, 0x60(r1)
    stfs f0, 0x5c(r1)
    stfs f1, 0x58(r1)
    bl fn_8015ECE4
    lis r3, lbl_15_rodata_108@ha
    lis r4, lbl_15_rodata_C0@ha
    lfs f3, lbl_15_rodata_108@l(r3)
    lis r3, lbl_15_rodata_100@ha
    fmr f5, f1
    lfs f1, lbl_15_rodata_C0@l(r4)
    fmr f4, f3
    lfs f2, lbl_15_rodata_100@l(r3)
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001E7C
    lis r4, lbl_15_rodata_110@ha
    lis r3, lbl_80385B00@ha
    lfs f2, lbl_15_rodata_110@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f25, f2, f0
    fcmpo cr0, f1, f25
    ble L_00001248
    b L_0000124C
    L_00001248:
    fmr f25, f1
    L_0000124C:
    addi r3, r1, 0x58
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x58
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x58(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x5c(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r0, 0x1
    stb r0, 0x12a(r31)
    lwz r0, 0xc4(r31)
    cntlzw r0, r0
    extrwi r0, r0, 8, 19
    stb r0, 0x12d(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x1
    beq L_000012EC
    bge L_000012C0
    cmpwi r0, 0x0
    bge L_000012CC
    b L_00001390
    L_000012C0:
    cmpwi r0, 0x3
    bge L_00001390
    b L_00001374
    L_000012CC:
    lis r3, lbl_15_rodata_C0@ha
    li r0, 0x0
    lfs f0, lbl_15_rodata_C0@l(r3)
    stfs f0, 0x100(r31)
    stw r0, 0x108(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    L_000012EC:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x100(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x100(r31)
    lfs f1, 0x100(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001390
    lwz r0, 0x108(r31)
    li r3, 0x11
    lbz r4, 0x126(r31)
    slw r0, r3, r0
    or r0, r4, r0
    stb r0, 0x126(r31)
    lwz r3, 0x108(r31)
    addi r0, r3, 0x1
    stw r0, 0x108(r31)
    lwz r0, 0x108(r31)
    cmpwi r0, 0x4
    bge L_00001358
    lis r3, lbl_15_rodata_114@ha
    lfs f0, lbl_15_rodata_114@l(r3)
    stfs f0, 0x100(r31)
    b L_00001390
    L_00001358:
    lis r3, lbl_15_rodata_EC@ha
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f0, 0x100(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001390
    L_00001374:
    lfs f1, 0xfc(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001390
    li r0, 0x0
    stb r0, 0x125(r31)
    L_00001390:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x4c
    fadds f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xd0(r31)
    lfs f4, 0xd4(r31)
    fneg f3, f1
    lfs f1, 0x11c(r31)
    lfs f2, 0x118(r31)
    fsubs f1, f4, f1
    fsubs f2, f3, f2
    stfs f0, 0x54(r1)
    stfs f1, 0x50(r1)
    stfs f2, 0x4c(r1)
    bl fn_8015ECE4
    lis r5, lbl_15_rodata_100@ha
    lis r4, lbl_15_rodata_104@ha
    lis r3, lbl_15_rodata_108@ha
    lis r6, lbl_15_rodata_FC@ha
    fmr f5, f1
    lfs f1, lbl_15_rodata_FC@l(r6)
    lfs f2, lbl_15_rodata_100@l(r5)
    lfs f3, lbl_15_rodata_104@l(r4)
    lfs f4, lbl_15_rodata_108@l(r3)
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001E7C
    lis r4, lbl_15_rodata_10C@ha
    lis r3, lbl_80385B00@ha
    lfs f2, lbl_15_rodata_10C@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f25, f2, f0
    fcmpo cr0, f1, f25
    ble L_00001434
    b L_00001438
    L_00001434:
    fmr f25, f1
    L_00001438:
    addi r3, r1, 0x4c
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x4c
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x4c(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x50(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r4, 0x0
    stb r4, 0x12a(r31)
    stb r4, 0x12d(r31)
    lha r3, 0xf8(r31)
    cmpwi r3, 0x4
    beq L_000014FC
    bge L_000014A8
    cmpwi r3, 0x3
    bge L_000014C4
    cmpwi r3, 0x0
    bge L_000014B8
    b L_00001568
    L_000014A8:
    cmpwi r3, 0x6
    beq L_00001558
    bge L_00001568
    b L_0000152C
    L_000014B8:
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001568
    L_000014C4:
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x0
    beq L_000014D8
    cmpwi r0, 0x1
    bne L_00001568
    L_000014D8:
    li r0, 0x1
    lis r3, 0x1
    stb r0, 0x127(r31)
    subi r0, r3, 0x7ffd
    stw r0, 0xc4(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001568
    L_000014FC:
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x4
    bne L_00001568
    lbz r0, 0x131(r31)
    cmplwi r0, 0x8
    blt L_0000151C
    li r0, 0x1
    stb r0, 0x12c(r31)
    L_0000151C:
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001568
    L_0000152C:
    lbz r0, 0x127(r31)
    cmplwi r0, 0x0
    bne L_00001568
    lis r3, 0x1
    subi r0, r3, 0x7ffb
    stw r0, 0xc4(r31)
    stb r4, 0x12c(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001568
    L_00001558:
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x0
    bne L_00001568
    stb r4, 0x125(r31)
    L_00001568:
    lis r3, lbl_80385B08@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_80385B08@l(r3)
    li r0, 0x2
    fadds f0, f1, f0
    stfs f0, 0xfc(r31)
    lha r3, 0xf8(r31)
    subi r4, r3, 0x2
    subfic r3, r3, 0x2
    nor r3, r4, r3
    srawi r3, r3, 31
    and r0, r0, r3
    cmpwi r0, 0x2
    beq L_00001628
    bge L_000015B4
    cmpwi r0, 0x0
    beq L_000015C0
    bge L_000015F0
    b L_00001688
    L_000015B4:
    cmpwi r0, 0x4
    bge L_00001688
    b L_0000165C
    L_000015C0:
    lis r3, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_108@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lfs f29, lbl_15_rodata_108@l(r4)
    lfs f27, 0x0(r5)
    lis r3, lbl_15_rodata_118@ha
    fmr f30, f29
    lfs f31, lbl_15_rodata_118@l(r3)
    fmr f26, f27
    fmr f25, f27
    fmr f28, f27
    b L_00001688
    L_000015F0:
    lfs f0, 0xd0(r31)
    lis r7, lbl_15_rodata_C0@ha
    lis r6, lbl_15_rodata_FC@ha
    lis r5, lbl_15_rodata_104@ha
    lis r4, lbl_15_rodata_108@ha
    lis r3, lbl_15_rodata_100@ha
    fneg f25, f0
    lfs f26, 0xd4(r31)
    lfs f27, lbl_15_rodata_C0@l(r7)
    lfs f28, lbl_15_rodata_FC@l(r6)
    lfs f29, lbl_15_rodata_104@l(r5)
    lfs f30, lbl_15_rodata_108@l(r4)
    lfs f31, lbl_15_rodata_100@l(r3)
    b L_00001688
    L_00001628:
    lis r3, lbl_15_rodata_11C@ha
    lfs f0, 0xd0(r31)
    lfs f29, lbl_15_rodata_11C@l(r3)
    lis r5, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_FC@ha
    lis r3, lbl_15_rodata_118@ha
    fmr f30, f29
    lfs f26, 0xd4(r31)
    fneg f25, f0
    lfs f27, lbl_15_rodata_C0@l(r5)
    lfs f28, lbl_15_rodata_FC@l(r4)
    lfs f31, lbl_15_rodata_118@l(r3)
    b L_00001688
    L_0000165C:
    lis r4, lbl_15_rodata_C0@ha
    lis r3, lbl_15_rodata_11C@ha
    lfs f29, lbl_15_rodata_11C@l(r3)
    lis r3, lbl_15_rodata_120@ha
    lfs f0, 0xd0(r31)
    lfs f27, lbl_15_rodata_C0@l(r4)
    fmr f30, f29
    fneg f25, f0
    lfs f26, 0xd4(r31)
    fmr f28, f27
    lfs f31, lbl_15_rodata_120@l(r3)
    L_00001688:
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x40
    lfs f2, 0x118(r31)
    fsubs f1, f26, f1
    fsubs f0, f27, f0
    fsubs f2, f25, f2
    stfs f1, 0x44(r1)
    stfs f2, 0x40(r1)
    stfs f0, 0x48(r1)
    bl fn_8015ECE4
    fmr f5, f1
    lis r3, lbl_15_rodata_100@ha
    fmr f1, f28
    lfs f2, lbl_15_rodata_100@l(r3)
    fmr f3, f29
    fmr f4, f30
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    fmr f25, f1
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f25, f0
    ble L_00001E7C
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne L_00001718
    lis r4, lbl_15_rodata_124@ha
    lis r3, lbl_80385B00@ha
    lfs f1, lbl_15_rodata_124@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f1, f1, f31
    fmuls f31, f1, f0
    fcmpo cr0, f25, f31
    ble L_00001718
    fmr f25, f31
    L_00001718:
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x40(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x44(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r0, 0x0
    stb r0, 0x12a(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x3
    beq L_00001970
    bge L_00001788
    cmpwi r0, 0x1
    beq L_000017B4
    bge L_000018C0
    cmpwi r0, 0x0
    bge L_00001798
    b L_00001AEC
    L_00001788:
    cmpwi r0, 0x5
    beq L_00001A84
    bge L_00001AEC
    b L_00001A0C
    L_00001798:
    lis r3, 0x1
    subi r0, r3, 0x7ffa
    stw r0, 0xc4(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001AEC
    L_000017B4:
    lis r3, lbl_15_rodata_F0@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_F0@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001AEC
    li r0, 0x1
    lis r5, lbl_15_rodata_B4@ha
    stb r0, 0x149(r31)
    lis r3, lbl_15_rodata_EC@ha
    lis r4, lbl_80386170@ha
    lfs f1, lbl_15_rodata_EC@l(r3)
    stb r0, 0x128(r31)
    addi r30, r5, lbl_15_rodata_B4@l
    addi r4, r4, lbl_80386170@l
    addi r3, r1, 0x20
    lha r5, 0xf8(r31)
    addi r7, r1, 0x7c
    li r6, 0xcc
    li r8, 0x0
    addi r0, r5, 0x1
    li r5, 0x0
    sth r0, 0xf8(r31)
    li r9, 0x0
    li r10, 0x1
    lwz r12, 0x0(r30)
    lwz r11, 0x4(r30)
    lwz r0, 0x8(r30)
    stw r12, 0x7c(r1)
    stw r11, 0x80(r1)
    stw r0, 0x84(r1)
    bl fn_800D335C
    lis r3, lbl_80386170@ha
    lis r4, lbl_15_rodata_128@ha
    addi r6, r3, lbl_80386170@l
    lfs f1, lbl_15_rodata_128@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x18
    lwz r0, 0x4(r6)
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D2718
    lis r3, lbl_80386170@ha
    lis r4, lbl_15_rodata_C0@ha
    addi r7, r3, lbl_80386170@l
    lis r3, lbl_15_rodata_12C@ha
    lwz r6, 0x0(r7)
    addi r5, r4, lbl_15_rodata_C0@l
    lwz r0, 0x4(r7)
    addi r4, r3, lbl_15_rodata_12C@l
    stw r6, 0x10(r1)
    addi r3, r1, 0x10
    lfs f1, 0x0(r5)
    stw r0, 0x14(r1)
    lfs f2, 0x0(r4)
    bl fn_800D22B4
    lis r3, lbl_80386170@ha
    lis r4, lbl_15_rodata_130@ha
    addi r6, r3, lbl_80386170@l
    lfs f1, lbl_15_rodata_130@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x8
    lwz r0, 0x4(r6)
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D235C
    b L_00001AEC
    L_000018C0:
    lis r3, lbl_15_rodata_134@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_134@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000018E0
    li r0, 0x2
    stb r0, 0x128(r31)
    L_000018E0:
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x7
    bne L_00001AEC
    li r30, 0x0
    L_000018F0:
    mr r3, r31
    mr r4, r30
    bl fn_15_1ECC
    addi r30, r30, 0x1
    cmpwi r30, 0x1e
    blt L_000018F0
    lbz r0, 0xf5(r31)
    cmplwi r0, 0x0
    beq L_00001934
    lis r3, lbl_15_rodata_F0@ha
    lis r4, lbl_15_data_20@ha
    addi r5, r3, lbl_15_rodata_F0@l
    lwz r3, 0xc8(r31)
    lfs f1, 0x0(r5)
    addi r4, r4, lbl_15_data_20@l
    li r5, 0x1
    bl fn_800547E8
    L_00001934:
    lis r3, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_EC@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lfs f1, lbl_15_rodata_EC@l(r4)
    lfs f2, 0x0(r5)
    li r3, 0x58
    li r4, 0x0
    li r5, 0x0
    stfs f2, 0x100(r31)
    li r6, 0x0
    lha r7, 0xf8(r31)
    addi r0, r7, 0x1
    sth r0, 0xf8(r31)
    bl fn_80091E9C
    b L_00001AEC
    L_00001970:
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f1, lbl_15_rodata_130@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f0, 0x100(r31)
    lfs f3, lbl_15_rodata_EC@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x100(r31)
    lfs f0, 0x100(r31)
    fcmpo cr0, f0, f3
    ble L_000019A8
    b L_000019AC
    L_000019A8:
    fmr f3, f0
    L_000019AC:
    stfs f3, 0x100(r31)
    lis r5, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_138@ha
    lfs f1, lbl_15_rodata_C0@l(r5)
    lfs f3, 0x100(r31)
    li r3, 0x1
    lfs f2, lbl_15_rodata_138@l(r4)
    bl fn_8003C180
    stfs f1, 0x110(r31)
    lis r3, lbl_15_rodata_EC@ha
    lfs f0, lbl_15_rodata_EC@l(r3)
    lfs f1, 0x100(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001AEC
    li r3, 0x1
    li r0, 0x0
    stb r3, 0x14a(r31)
    stb r3, 0x12c(r31)
    stb r0, 0x12e(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001AEC
    L_00001A0C:
    lis r3, lbl_15_rodata_13C@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_13C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001AEC
    lis r3, 0x1
    subi r0, r3, 0x7ff8
    stw r0, 0xc4(r31)
    lbz r0, 0xf5(r31)
    cmplwi r0, 0x0
    beq L_00001A54
    lis r4, lbl_15_rodata_F8@ha
    lwz r3, 0xc8(r31)
    addi r5, r4, lbl_15_rodata_F8@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_800547D4
    L_00001A54:
    li r4, 0x0
    lis r3, lbl_15_rodata_C0@ha
    stb r4, 0x12c(r31)
    li r0, 0x1
    lfs f0, lbl_15_rodata_C0@l(r3)
    stb r4, 0x12e(r31)
    stb r0, 0x14b(r31)
    stfs f0, 0x100(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001AEC
    L_00001A84:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_EC@ha
    lfs f1, 0x100(r31)
    lfs f0, lbl_80385B08@l(r4)
    lfs f2, lbl_15_rodata_EC@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x100(r31)
    lfs f0, 0x100(r31)
    fcmpo cr0, f0, f2
    ble L_00001AB0
    b L_00001AB4
    L_00001AB0:
    fmr f2, f0
    L_00001AB4:
    stfs f2, 0x100(r31)
    lis r5, lbl_15_rodata_138@ha
    lis r4, lbl_15_rodata_C0@ha
    lfs f1, lbl_15_rodata_138@l(r5)
    lfs f3, 0x100(r31)
    li r3, 0x1
    lfs f2, lbl_15_rodata_C0@l(r4)
    bl fn_8003C180
    stfs f1, 0x110(r31)
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x1
    bne L_00001AEC
    li r0, 0x0
    stb r0, 0x125(r31)
    L_00001AEC:
    lis r3, lbl_80385B08@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_80385B08@l(r3)
    li r0, 0x3
    fadds f0, f1, f0
    stfs f0, 0xfc(r31)
    lha r3, 0xf8(r31)
    subi r4, r3, 0x5
    subfic r3, r3, 0x5
    nor r3, r4, r3
    srawi r3, r3, 31
    and r0, r0, r3
    cmpwi r0, 0x2
    beq L_00001BAC
    bge L_00001B38
    cmpwi r0, 0x0
    beq L_00001B44
    bge L_00001B74
    b L_00001C0C
    L_00001B38:
    cmpwi r0, 0x4
    bge L_00001C0C
    b L_00001BE0
    L_00001B44:
    lis r3, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_108@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lfs f30, lbl_15_rodata_108@l(r4)
    lfs f25, 0x0(r5)
    lis r3, lbl_15_rodata_118@ha
    fmr f29, f30
    lfs f28, lbl_15_rodata_118@l(r3)
    fmr f26, f25
    fmr f27, f25
    fmr f31, f25
    b L_00001C0C
    L_00001B74:
    lfs f0, 0xd0(r31)
    lis r7, lbl_15_rodata_C0@ha
    lis r6, lbl_15_rodata_FC@ha
    lis r5, lbl_15_rodata_104@ha
    lis r4, lbl_15_rodata_108@ha
    lis r3, lbl_15_rodata_100@ha
    fneg f27, f0
    lfs f26, 0xd4(r31)
    lfs f25, lbl_15_rodata_C0@l(r7)
    lfs f31, lbl_15_rodata_FC@l(r6)
    lfs f30, lbl_15_rodata_104@l(r5)
    lfs f29, lbl_15_rodata_108@l(r4)
    lfs f28, lbl_15_rodata_100@l(r3)
    b L_00001C0C
    L_00001BAC:
    lis r3, lbl_15_rodata_11C@ha
    lfs f0, 0xd0(r31)
    lfs f30, lbl_15_rodata_11C@l(r3)
    lis r5, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_FC@ha
    lis r3, lbl_15_rodata_118@ha
    fmr f29, f30
    lfs f26, 0xd4(r31)
    fneg f27, f0
    lfs f25, lbl_15_rodata_C0@l(r5)
    lfs f31, lbl_15_rodata_FC@l(r4)
    lfs f28, lbl_15_rodata_118@l(r3)
    b L_00001C0C
    L_00001BE0:
    lis r4, lbl_15_rodata_C0@ha
    lis r3, lbl_15_rodata_11C@ha
    lfs f30, lbl_15_rodata_11C@l(r3)
    lis r3, lbl_15_rodata_120@ha
    lfs f0, 0xd0(r31)
    lfs f25, lbl_15_rodata_C0@l(r4)
    fmr f29, f30
    fneg f27, f0
    lfs f26, 0xd4(r31)
    fmr f31, f25
    lfs f28, lbl_15_rodata_120@l(r3)
    L_00001C0C:
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x34
    lfs f2, 0x118(r31)
    fsubs f1, f26, f1
    fsubs f0, f25, f0
    fsubs f2, f27, f2
    stfs f1, 0x38(r1)
    stfs f2, 0x34(r1)
    stfs f0, 0x3c(r1)
    bl fn_8015ECE4
    fmr f5, f1
    lis r3, lbl_15_rodata_100@ha
    fmr f1, f31
    lfs f2, lbl_15_rodata_100@l(r3)
    fmr f3, f30
    fmr f4, f29
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    fmr f25, f1
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f25, f0
    ble L_00001E7C
    fcmpo cr0, f28, f0
    cror eq, gt, eq
    bne L_00001C9C
    lis r4, lbl_15_rodata_124@ha
    lis r3, lbl_80385B00@ha
    lfs f1, lbl_15_rodata_124@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f1, f1, f28
    fmuls f28, f1, f0
    fcmpo cr0, f25, f28
    ble L_00001C9C
    fmr f25, f28
    L_00001C9C:
    addi r3, r1, 0x34
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x34
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x34(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x38(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00001E7C
    li r4, 0x1
    stb r4, 0x12a(r31)
    lha r0, 0xf8(r31)
    cmpwi r0, 0x2
    beq L_00001D50
    bge L_00001D04
    cmpwi r0, 0x0
    beq L_00001D10
    bge L_00001D28
    b L_00001D98
    L_00001D04:
    cmpwi r0, 0x4
    bge L_00001D98
    b L_00001D7C
    L_00001D10:
    stb r4, 0x14c(r31)
    stb r4, 0x12c(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001D98
    L_00001D28:
    lis r3, lbl_15_rodata_130@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_130@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001D98
    stb r4, 0x129(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001D98
    L_00001D50:
    lis r3, lbl_15_rodata_140@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_140@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001D98
    li r0, 0x0
    stb r0, 0x12c(r31)
    lha r3, 0xf8(r31)
    addi r0, r3, 0x1
    sth r0, 0xf8(r31)
    b L_00001D98
    L_00001D7C:
    lis r3, lbl_15_rodata_144@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_15_rodata_144@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001D98
    li r0, 0x0
    stb r0, 0x125(r31)
    L_00001D98:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    addi r3, r1, 0x28
    fadds f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xd0(r31)
    lfs f4, 0xd4(r31)
    fneg f3, f1
    lfs f1, 0x11c(r31)
    lfs f2, 0x118(r31)
    fsubs f1, f4, f1
    fsubs f2, f3, f2
    stfs f0, 0x30(r1)
    stfs f1, 0x2c(r1)
    stfs f2, 0x28(r1)
    bl fn_8015ECE4
    lis r5, lbl_15_rodata_100@ha
    lis r4, lbl_15_rodata_104@ha
    lis r3, lbl_15_rodata_108@ha
    lis r6, lbl_15_rodata_FC@ha
    fmr f5, f1
    lfs f1, lbl_15_rodata_FC@l(r6)
    lfs f2, lbl_15_rodata_100@l(r5)
    lfs f3, lbl_15_rodata_104@l(r4)
    lfs f4, lbl_15_rodata_108@l(r3)
    bl fn_8003C370
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001E7C
    lis r4, lbl_15_rodata_10C@ha
    lis r3, lbl_80385B00@ha
    lfs f2, lbl_15_rodata_10C@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fmuls f25, f2, f0
    fcmpo cr0, f1, f25
    ble L_00001E3C
    b L_00001E40
    L_00001E3C:
    fmr f25, f1
    L_00001E40:
    addi r3, r1, 0x28
    mr r4, r3
    bl fn_8015E904
    fmr f1, f25
    addi r3, r1, 0x28
    mr r4, r3
    bl fn_8015E8DC
    lfs f1, 0x118(r31)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    lfs f1, 0x11c(r31)
    lfs f0, 0x2c(r1)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    L_00001E7C:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    psq_l f28, 0xc8(r1), 0, 0
    lfd f28, 0xc0(r1)
    psq_l f27, 0xb8(r1), 0, 0
    lfd f27, 0xb0(r1)
    psq_l f26, 0xa8(r1), 0, 0
    lfd f26, 0xa0(r1)
    psq_l f25, 0x98(r1), 0, 0
    lfd f25, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r0, 0x104(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}
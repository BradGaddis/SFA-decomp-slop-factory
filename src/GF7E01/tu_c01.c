#include "types.h"

typedef struct {
    /*0x00*/ u32 unk00;
    /*0x04*/ f32 unk04;
    /*0x08*/ f32 unk08;
    /*0x0C*/ f32 unk0C;
    /*0x10*/ f32 unk10;
    /*0x14*/ u32 unk14;
} Rec;

extern void fn_8012F134();
extern void fn_8013AD04();
extern void fn_8013AE04();
extern void fn_8013AFB8();
extern void fn_8013B2C8();
extern void fn_8013B38C();
extern void fn_8015CDF8();
extern void fn_8015CE60();
extern void fn_8015D214();
extern void fn_8015D25C();
extern void fn_8015DCC8();
extern void fn_8015DD34();
extern void fn_8015DE64();
extern void fn_8015EA1C();
extern void fn_8015EAE8();
extern void fn_8015F068();
extern void fn_8016ADFC();
extern void fn_8016AE58();
extern void fn_8016BC80();
extern void fn_8016C918();
extern void fn_8016E80C();
extern void fn_801827C4();
extern void fn_801828EC();
extern void fn_8018964C();
extern void fn_80189934();
extern void fn_801FFCC0();
extern u8 lbl_802FA0B0;
extern u8 lbl_802FA2B0;
extern u8 lbl_802FA600;
extern u8 lbl_803868F8;
extern u8 lbl_803868FC;
extern u8 lbl_80386968;
extern u8 lbl_8038696C;
extern u8 lbl_8038ACDC;
extern u8 lbl_8038ACE0;
extern u8 lbl_8038ACE4;
extern u8 lbl_8038ACE8;
extern u8 lbl_8038ACEC;
extern u8 lbl_8038ACF0;
extern u8 lbl_8038ACF4;
extern u8 lbl_8038ACF8;
extern u8 lbl_8038ACFC;
extern u8 lbl_8038AD00;
extern u8 lbl_8038AD04;
extern u8 lbl_8038AD08;
extern u8 lbl_8038AD0C;
extern u8 lbl_8038AD10;
extern void DCFlushRange();

typedef struct Unk Unk;
typedef struct UnkSub88 UnkSub88;

typedef struct {
    /*0x00*/ u8 pad00[0x10];
    /*0x10*/ u32 unk10;
    /*0x14*/ u8 pad14[0x0C];
    /*0x20*/ u8* unk20;
} UnkSub8C;

struct Unk {
    /*0x000*/ s32 unk000;
    /*0x004*/ s32 unk004;
    /*0x008*/ s32 unk008;
    /*0x00C*/ u32 unk00C;
    /*0x010*/ u8 pad010[0x10];
    /*0x020*/ s32 unk020;
    /*0x024*/ s32 unk024;
    /*0x028*/ s32 unk028;
    /*0x02C*/ u8 unk02C[0x34];
    /*0x060*/ s32 unk060;
    /*0x064*/ u8 pad064[0x08];
    /*0x06C*/ s32 unk06C;
    /*0x070*/ u32 unk070;
    /*0x074*/ u8 pad074[0x08];
    /*0x07C*/ u32 unk07C;
    /*0x080*/ s32* unk080;
    /*0x084*/ void** unk084;
    /*0x088*/ UnkSub88* unk088;
    /*0x08C*/ UnkSub8C* unk08C;
    /*0x090*/ u8* unk090;
    /*0x094*/ s32 unk094[8];
    /*0x0B4*/ s32 unk0B4[20];
    /*0x104*/ s32 unk104[20];
    /*0x154*/ s32 unk154[16];
    /*0x194*/ s32 unk194[16];
};

struct UnkSub88 {
    /*0x00*/ u32 unk00;
    /*0x04*/ u8 pad04[0x0C];
    /*0x10*/ u32 unk10;
    /*0x14*/ Rec* unk14;
    /*0x18*/ u8 unk18;
    /*0x19*/ u8 unk19;
    /*0x1A*/ u8 unk1A;
    /*0x1B*/ u8 unk1B;
    /*0x1C*/ u8 unk1C;
    /*0x1D*/ u8 unk1D;
    /*0x1E*/ u8 unk1E;
};

extern u32 lbl_80386A7C;
extern const u32 lbl_8038ACC0;
extern const u32 lbl_8038ACC4;
extern u32 lbl_8038593C;
extern u32 lbl_80386974;
extern f32 lbl_802FA330[];
extern f32 lbl_802FA358[];
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;

extern void fn_80185370(s32, u32, u32, u32, u32, u32, u32, u32, u8, u32);
extern void fn_801855BC(s32, u32, u32, u32, u32, u32, u32, u32, u8, u32, u32, u32);
extern void fn_80182218(s32, s32, s32, s32, u32);
extern void fn_80187990(u8*, u32, u32);
extern void fn_8013ADD0(u8*, f32, f32, f32);
extern u32 fn_801EFB1C(f32);
extern void fn_801849A4(s32, u32, u32, u32, u32, u32, u32);
extern void fn_80184810(s32, u32*);
extern void fn_80182604(s32, s32, s32, s32, s32);
extern void fn_801862C0(s32, u32, u32, u32, u32, u32, u32);
extern void fn_80188110(s32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_8018916C(s32);
extern void fn_801861BC(s32, u32, u32, u32, u32);
extern void fn_8018507C(s32, u32, u32);
extern void fn_80184F1C(s32, u32, u32, u32);
extern const f32 lbl_8038ACD8;
extern void fn_80185830(s32, u32*);
extern void fn_80185EA8(s32, u32, u32, u32, u32);
extern void fn_80185B24(void*, u32*);
extern void fn_8016BC3C(Unk*, void (*)(Unk*));

void fn_8016A76C(Unk* p) {
    p->unk06C = 2;
    p->unk0B4[p->unk070] = 0xFF;
    p->unk104[p->unk070] = 0xFF;

    if (p->unk008 == 0) {
        p->unk154[p->unk070] = 4;
        fn_80185370(p->unk070, 0xF, 0, 0xA, 0xF, 0, 0, lbl_80386A7C, 1, 0);
        fn_801855BC(p->unk070, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }

    p->unk154[p->unk070] = 5;
    fn_80185370(p->unk070, 0xF, 0xA, 0xC, 0, 0, 0, 0, 1, 0);
    fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
    p->unk070 = p->unk070 + 1;

    if (p->unk08C->unk20[0x1E] == 1) {
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 0xFF;
        fn_80185370(p->unk070, 0xF, 0, 1, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }
}

void fn_8016A9B0(Unk* p) {
    p->unk06C = 1;

    if (p->unk008 == 0) {
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 4;
        fn_80185370(p->unk070, 0xF, 0, 0xA, 0xF, 0, 0, lbl_80386A7C, 1, 0);
        fn_801855BC(p->unk070, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;

        if (p->unk08C->unk20[0x1E] == 1) {
            p->unk0B4[p->unk070] = 0xFF;
            p->unk104[p->unk070] = 0xFF;
            p->unk154[p->unk070] = 0xFF;
            fn_80185370(p->unk070, 0xF, 0, 1, 0xF, 0, 0, 0, 1, 0);
            fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
            p->unk070 = p->unk070 + 1;
        }
    }
}

void fn_8016AB60(Unk* p) {
    if (p->unk008 == 0) {
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 4;
        fn_80185370(p->unk070, 0xF, 0, 0xA, 0xF, 0, 0, (p->unk08C->unk10 >> 0x1A) & 3, 1, 0);
        fn_801855BC(p->unk070, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }

    if (p->unk00C == 0) {
        p->unk06C = 1;
        p->unk060 = 3;
    } else {
        p->unk06C = 2;
        p->unk060 = 2;
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 5;
        fn_80185370(p->unk070, 0xF, 0xF, 0xF, 0, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }

    if (p->unk08C->unk20[0x1E] == 1) {
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 0xFF;
        fn_80185370(p->unk070, 0xF, 0, 1, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }
}

void fn_8016ADFC(Unk* p) {
    fn_80182218(p->unk000, 0, 1, 1, p->unk024 + 0x40);
    p->unk020 = p->unk020 + 3;
    p->unk024 = p->unk024 + 3;
}

asm void fn_8016AE58(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r31, r3
    li r4, 0x3c
    lwz r0, 0x0(r3)
    slwi r0, r0, 2
    add r3, r31, r0
    stw r4, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016AEA4
    li r0, 0x0
    b L_8016B0DC
L_8016AEA4:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016AF00
    li r5, 0x0
    b L_8016AF0C
    b L_8016AF00
L_8016AEBC:
    cmpwi r0, 0x2
    beq L_8016AEF4
    bge L_8016AED8
    cmpwi r0, 0x0
    beq L_8016AEE4
    bge L_8016AEEC
    b L_8016AF00
L_8016AED8:
    cmpwi r0, 0x4
    bge L_8016AF00
    b L_8016AEFC
L_8016AEE4:
    addi r5, r5, 0x18
    b L_8016AF00
L_8016AEEC:
    addi r5, r5, 0x18
    b L_8016AF00
L_8016AEF4:
    addi r5, r5, 0x8
    b L_8016AF00
L_8016AEFC:
    addi r5, r5, 0x8
L_8016AF00:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016AEBC
L_8016AF0C:
    cmplwi r5, 0x0
    beq L_8016AF6C
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016B0D8
L_8016AF6C:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016AF7C
    li r30, 0x0
    b L_8016AFD4
L_8016AF7C:
    lwz r30, 0x14(r3)
    b L_8016AFC8
L_8016AF84:
    cmpwi r0, 0x2
    beq L_8016AFBC
    bge L_8016AFA0
    cmpwi r0, 0x0
    beq L_8016AFAC
    bge L_8016AFB4
    b L_8016AFC8
L_8016AFA0:
    cmpwi r0, 0x4
    bge L_8016AFC8
    b L_8016AFC4
L_8016AFAC:
    addi r30, r30, 0x18
    b L_8016AFC8
L_8016AFB4:
    addi r30, r30, 0x18
    b L_8016AFC8
L_8016AFBC:
    addi r30, r30, 0x8
    b L_8016AFC8
L_8016AFC4:
    addi r30, r30, 0x8
L_8016AFC8:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016AF84
L_8016AFD4:
    cmplwi r30, 0x0
    beq L_8016B0D0
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016B0B8
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016B0B8
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016B058
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016B058:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0xc(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016B0B8
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016B0B8:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016B0D8
L_8016B0D0:
    li r0, 0x0
    b L_8016B0DC
L_8016B0D8:
    li r0, 0x1
L_8016B0DC:
    cmplwi r0, 0x0
    beq L_8016B12C
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r3, 0x88(r31)
    li r4, 0x1
    lwz r5, 0x24(r31)
    li r6, 0x0
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
    b L_8016B14C
L_8016B12C:
    lwz r5, 0x88(r31)
    li r4, 0x1
    lwz r3, 0x0(r31)
    li r6, 0x0
    lbz r5, 0x19(r5)
    li r7, 0x7d
    addi r5, r5, 0x4
    bl fn_80182218
L_8016B14C:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
void fn_8016B16C(Unk* p) {
    fn_80187990(p->unk090 + 0xD0, p->unk020 + 0x1E, 0);
    p->unk094[p->unk000] = p->unk020 + 0x1E;
    p->unk020 = p->unk020 + 3;
    fn_80182218(p->unk000, 0, 0, 0, 0x7D);
}

asm void fn_8016B1E8(Unk *p, void (*fn)(Unk *)) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r0, 0x70(r3)
    lwz r4, 0x0(r3)
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0xb4(r3)
    lwz r4, 0x4(r30)
    addi r0, r4, 0x1
    stw r0, 0x4(r30)
    lwz r0, 0x70(r30)
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0x104(r3)
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    beq L_8016B36C
    lwz r0, 0x70(r30)
    li r4, 0x4
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0x154(r3)
    lwz r3, 0x88(r30)
    lwz r0, 0x0(r3)
    rlwinm r3, r0, 0, 28, 0
    addis r0, r3, 0x8000
    cmplwi r0, 0x3
    bne L_8016B2AC
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    lwz r10, 0x8c(r30)
    lwz r3, 0x70(r30)
    lwz r0, 0x10(r10)
    extrwi r10, r0, 2, 4
    bl fn_80185370
    b L_8016B2E0
L_8016B2AC:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    lwz r3, 0x70(r30)
    lwz r10, lbl_80386A7C(r0)
    bl fn_80185370
L_8016B2E0:
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    beq L_8016B32C
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    stw r0, 0xc(r1)
    li r7, 0x7
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
    b L_8016B570
L_8016B32C:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x6
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
    b L_8016B570
L_8016B36C:
    lwz r0, 0x70(r30)
    li r4, 0xff
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0x154(r3)
    lwz r3, 0x70(r30)
    cmplwi r3, 0x0
    bne L_8016B3FC
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r4, 0xf
    li r5, 0xf
    li r6, 0xf
    stw r0, 0xc(r1)
    li r7, 0x8
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80185370
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
    b L_8016B570
L_8016B3FC:
    lwz r7, 0x88(r30)
    lbz r8, 0x1e(r7)
    cmplwi r8, 0xff
    bne L_8016B47C
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r4, 0x0
    li r5, 0x8
    li r6, 0x9
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80185370
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
    b L_8016B570
L_8016B47C:
    lbz r5, 0x1b(r7)
    lbz r4, 0x1a(r7)
    lbz r6, 0x1c(r7)
    clrlslwi r0, r5, 24, 16
    rlwimi r0, r4, 24, 0, 7
    lbz r7, 0x1d(r7)
    rlwimi r0, r6, 8, 16, 23
    or r9, r7, r0
    subis r0, r9, 0xf08
    cmplwi r0, 0x10f
    bne L_8016B518
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r4, 0xf
    li r5, 0x8
    li r6, 0x0
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80185370
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x6
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
    b L_8016B570
L_8016B518:
    li r9, 0x1
    li r0, 0x0
    stw r9, 0x8(r1)
    li r9, 0x0
    li r10, 0x0
    stw r0, 0xc(r1)
    bl fn_80185370
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r30)
    bl fn_801855BC
L_8016B570:
    mr r12, r31
    mr r3, r30
    mtctr r12
    bctrl
    lwz r3, 0x0(r30)
    addi r0, r3, 0x1
    stw r0, 0x0(r30)
    lwz r3, 0x70(r30)
    addi r0, r3, 0x1
    stw r0, 0x70(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
void fn_8016B5B0(Unk* p, void (*fn)(Unk*)) {
    u32 a;
    u32 b;

    p->unk008 = 0;
    a = lbl_8038ACC0;
    fn_80185830(1, &a);
    b = lbl_8038ACC4;
    fn_80185830(2, &b);
    p->unk028 = 2;
    fn_80185EA8(1, 0, 3, 2, 3);

    p->unk0B4[p->unk070] = p->unk000;
    p->unk104[p->unk070] = p->unk004++;
    p->unk154[p->unk070] = 0xFF;
    fn_80185370(p->unk070, 0xF, 8, 2, 0xF, 0, 0, 0, 1, 3);
    fn_801855BC(p->unk070, 7, 7, 7, 7, 0, 0, 0, 1, 3, 0, 1);

    fn(p);
    p->unk070 = p->unk070 + 1;

    p->unk0B4[p->unk070] = p->unk000;
    p->unk104[p->unk070] = p->unk004++;
    p->unk154[p->unk070] = 0xFF;
    p->unk000 = p->unk000 + 1;

    if (p->unk070 == 1) {
        fn_80185370(p->unk070, 0xF, 8, 4, 6, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    } else {
        fn_80185370(p->unk070, 0xF, 8, 4, 6, 0, 0, 0, 1, 3);
        fn_801855BC(p->unk070, 7, 7, 7, 4, 0, 0, 0, 1, 3, 0, 0);
        p->unk070 = p->unk070 + 1;
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 0xFF;
        fn_80185370(p->unk070, 0, 6, 7, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        p->unk070 = p->unk070 + 1;
    }
}

void fn_8016B914(Unk* p, void (*fn)(Unk*)) {
    u8* q;
    u8 buf[4];
    u32 out;

    q = p->unk090;
    p->unk088 = (UnkSub88*) (q + 0x100);
    if (q[0x13] >= 0xFF) {
        fn_8016BC3C(p, fn);
    } else {
        p->unk0B4[p->unk070] = p->unk000;
        p->unk104[p->unk070] = p->unk004++;
        p->unk154[p->unk070] = 0xFF;
        p->unk194[p->unk070] = (s32) (*(u8**) p->unk084 + 0x1C);
        buf[3] = q[0x13];
        out = *(u32*) buf;
        fn_80185B24(*(void**) p->unk084, &out);

        if (p->unk07C == 3) {
            fn_80185370(p->unk070, 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
            fn_801855BC(p->unk070, 7, 4, 6, 7, 0, 0, 0, 1, 0, 0, 0);
        } else if (p->unk070 == 0) {
            fn_80185370(p->unk070, 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
            fn_801855BC(p->unk070, 7, 4, 6, 7, 0, 0, 0, 1, 0, 0, 0);
        } else {
            fn_80185370(p->unk070, 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
            fn_801855BC(p->unk070, 7, 4, 6, 7, 0, 0, 0, 1, 3, 0, 0);
        }

        fn(p);
        p->unk000 = p->unk000 + 1;
        p->unk070 = p->unk070 + 1;
        p->unk0B4[p->unk070] = 0xFF;
        p->unk104[p->unk070] = 0xFF;
        p->unk154[p->unk070] = 0xFF;
        fn_80185370(p->unk070, 0, 6, 7, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(p->unk070, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        fn(p);
        p->unk070 = p->unk070 + 1;
    }
}

void fn_8016BC3C(Unk* p, void (*fn)(Unk*)) {
    extern void fn_8016B5B0(Unk*, void*);
    extern void fn_8016B1E8(Unk*, void*);

    switch (p->unk080[p->unk000]) {
    case 0xD:
        fn_8016B5B0(p, fn);
        break;
    default:
        fn_8016B1E8(p, fn);
        break;
    }
}
#pragma dont_inline off

void fn_8016BC80(Unk* p) {
    p->unk094[p->unk000] = 0x3C;
    fn_80182218(p->unk000, 1, p->unk088->unk19 + 4, 0, p->unk024 + 0x40);
    p->unk024 = p->unk024 + 3;
}

asm void fn_8016BCEC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x190
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA2B0@ha
    mr r31, r3
    addi r3, r5, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r1, 0xe0
    bl fn_8015CE60
    addi r3, r1, 0xa0
    bl fn_8015D25C
    addi r3, r1, 0xe0
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    addi r3, r1, 0x120
    bl fn_8015D25C
    addi r3, r1, 0xa0
    bl fn_8015D214
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0x40
    lfs f2, lbl_8038ACE0(r0)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013AE04
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0x70
    lfs f3, lbl_8038ACCC(r0)
    fmr f2, f1
    bl fn_8013ADD0
    addi r3, r1, 0x70
    addi r4, r1, 0x40
    addi r5, r1, 0x10
    bl fn_8013AD04
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016BDA8
    li r0, 0x0
    b L_8016BFE0
L_8016BDA8:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016BE04
    li r5, 0x0
    b L_8016BE10
    b L_8016BE04
L_8016BDC0:
    cmpwi r0, 0x2
    beq L_8016BDF8
    bge L_8016BDDC
    cmpwi r0, 0x0
    beq L_8016BDE8
    bge L_8016BDF0
    b L_8016BE04
L_8016BDDC:
    cmpwi r0, 0x4
    bge L_8016BE04
    b L_8016BE00
L_8016BDE8:
    addi r5, r5, 0x18
    b L_8016BE04
L_8016BDF0:
    addi r5, r5, 0x18
    b L_8016BE04
L_8016BDF8:
    addi r5, r5, 0x8
    b L_8016BE04
L_8016BE00:
    addi r5, r5, 0x8
L_8016BE04:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016BDC0
L_8016BE10:
    cmplwi r5, 0x0
    beq L_8016BE70
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016BFDC
L_8016BE70:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016BE80
    li r30, 0x0
    b L_8016BED8
L_8016BE80:
    lwz r30, 0x14(r3)
    b L_8016BECC
L_8016BE88:
    cmpwi r0, 0x2
    beq L_8016BEC0
    bge L_8016BEA4
    cmpwi r0, 0x0
    beq L_8016BEB0
    bge L_8016BEB8
    b L_8016BECC
L_8016BEA4:
    cmpwi r0, 0x4
    bge L_8016BECC
    b L_8016BEC8
L_8016BEB0:
    addi r30, r30, 0x18
    b L_8016BECC
L_8016BEB8:
    addi r30, r30, 0x18
    b L_8016BECC
L_8016BEC0:
    addi r30, r30, 0x8
    b L_8016BECC
L_8016BEC8:
    addi r30, r30, 0x8
L_8016BECC:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016BE88
L_8016BED8:
    cmplwi r30, 0x0
    beq L_8016BFD4
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016BFBC
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016BFBC
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x160(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x164(r1)
    lfd f1, 0x160(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016BF5C
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016BF5C:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x160(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x164(r1)
    lfd f2, 0x160(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016BFBC
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016BFBC:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016BFDC
L_8016BFD4:
    li r0, 0x0
    b L_8016BFE0
L_8016BFDC:
    li r0, 0x1
L_8016BFE0:
    cmplwi r0, 0x0
    beq L_8016BFF8
    addi r3, r1, 0x10
    addi r4, r31, 0x2c
    mr r5, r3
    bl fn_8013AD04
L_8016BFF8:
    lwz r4, 0x24(r31)
    addi r3, r1, 0x10
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    addi r3, r1, 0x120
    lwz r4, 0x20(r31)
    li r5, 0x0
    slwi r0, r0, 2
    addi r6, r4, 0x1e
    add r4, r31, r0
    stw r6, 0x94(r4)
    lwz r0, 0x0(r31)
    slwi r0, r0, 2
    add r4, r31, r0
    lwz r4, 0x94(r4)
    bl fn_8018964C
    lwz r0, 0x0(r31)
    lwz r3, 0x80(r31)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016C05C
    b L_8016C070
L_8016C05C:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B5B0
    b L_8016C080
L_8016C070:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B1E8
L_8016C080:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}
asm void fn_8016C0A4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x160
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stmw r25, -0x2c(r12)
    mr r29, r3
    addi r3, r1, 0xe0
    lwz r4, 0x88(r29)
    lwz r31, 0x8c(r29)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r31)
    slwi r0, r0, 3
    add r30, r4, r0
    lwz r27, 0x0(r30)
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8(r0)
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge L_8016C124
    lfs f0, lbl_8038ACE4(r0)
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
L_8016C124:
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq L_8016C1E8
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016C1E8
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r26, 0x60(r31)
    bl fn_8015CDF8
    li r28, 0x0
    b L_8016C1CC
L_8016C158:
    psq_l f0, 0x0(r26), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r26), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r26), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r26), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r26), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r26), 1, 5
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x34
    addi r4, r1, 0x10
    bl fn_8015EAE8
    addi r3, r1, 0x40
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    addi r28, r28, 0x1
    addi r26, r26, 0xc
    stfs f0, 0x4(r27)
    lfs f0, 0x28(r1)
    stfs f0, 0x0(r27)
    addi r27, r27, 0x8
L_8016C1CC:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt L_8016C158
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b L_8016C250
L_8016C1E8:
    lwz r26, 0x60(r31)
    lwz r25, 0x68(r31)
    bl fn_8015CDF8
    li r28, 0x0
    b L_8016C244
L_8016C1FC:
    mr r4, r26
    addi r3, r1, 0x40
    bl fn_8015EA1C
    mr r4, r25
    addi r3, r1, 0x34
    bl fn_8015EAE8
    addi r3, r1, 0x40
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    addi r28, r28, 0x1
    addi r26, r26, 0xc
    addi r25, r25, 0xc
    stfs f0, 0x4(r27)
    lfs f0, 0x28(r1)
    stfs f0, 0x0(r27)
    addi r27, r27, 0x8
L_8016C244:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt L_8016C1FC
L_8016C250:
    addi r3, r1, 0xe0
    bl fn_8015D214
    lhz r0, 0x4(r30)
    lwz r3, 0x0(r30)
    slwi r4, r0, 3
    bl fn_8012F134
    bl fn_80189934
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0x7c
    lfs f2, lbl_8038ACE0(r0)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013AE04
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0xac
    lfs f3, lbl_8038ACCC(r0)
    fmr f2, f1
    bl fn_8013ADD0
    addi r3, r1, 0xac
    addi r4, r1, 0x7c
    addi r5, r1, 0x4c
    bl fn_8013AD04
    lwz r3, 0x88(r29)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016C2BC
    li r0, 0x0
    b L_8016C4F4
L_8016C2BC:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016C318
    li r5, 0x0
    b L_8016C324
    b L_8016C318
L_8016C2D4:
    cmpwi r0, 0x2
    beq L_8016C30C
    bge L_8016C2F0
    cmpwi r0, 0x0
    beq L_8016C2FC
    bge L_8016C304
    b L_8016C318
L_8016C2F0:
    cmpwi r0, 0x4
    bge L_8016C318
    b L_8016C314
L_8016C2FC:
    addi r5, r5, 0x18
    b L_8016C318
L_8016C304:
    addi r5, r5, 0x18
    b L_8016C318
L_8016C30C:
    addi r5, r5, 0x8
    b L_8016C318
L_8016C314:
    addi r5, r5, 0x8
L_8016C318:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016C2D4
L_8016C324:
    cmplwi r5, 0x0
    beq L_8016C384
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r29, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016C4F0
L_8016C384:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016C394
    li r30, 0x0
    b L_8016C3EC
L_8016C394:
    lwz r30, 0x14(r3)
    b L_8016C3E0
L_8016C39C:
    cmpwi r0, 0x2
    beq L_8016C3D4
    bge L_8016C3B8
    cmpwi r0, 0x0
    beq L_8016C3C4
    bge L_8016C3CC
    b L_8016C3E0
L_8016C3B8:
    cmpwi r0, 0x4
    bge L_8016C3E0
    b L_8016C3DC
L_8016C3C4:
    addi r30, r30, 0x18
    b L_8016C3E0
L_8016C3CC:
    addi r30, r30, 0x18
    b L_8016C3E0
L_8016C3D4:
    addi r30, r30, 0x8
    b L_8016C3E0
L_8016C3DC:
    addi r30, r30, 0x8
L_8016C3E0:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016C39C
L_8016C3EC:
    cmplwi r30, 0x0
    beq L_8016C4E8
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016C4D0
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016C4D0
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x120(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x124(r1)
    lfd f1, 0x120(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016C470
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016C470:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x120(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x124(r1)
    lfd f2, 0x120(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016C4D0
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016C4D0:
    lfs f1, 0xc(r30)
    addi r3, r29, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016C4F0
L_8016C4E8:
    li r0, 0x0
    b L_8016C4F4
L_8016C4F0:
    li r0, 0x1
L_8016C4F4:
    cmplwi r0, 0x0
    beq L_8016C50C
    addi r3, r1, 0x4c
    addi r4, r29, 0x2c
    mr r5, r3
    bl fn_8013AD04
L_8016C50C:
    lwz r4, 0x24(r29)
    addi r3, r1, 0x4c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r29)
    lwz r3, 0x80(r29)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016C53C
    b L_8016C550
L_8016C53C:
    lis r4, fn_8016BC80@ha
    mr r3, r29
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B5B0
    b L_8016C560
L_8016C550:
    lis r4, fn_8016BC80@ha
    mr r3, r29
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B1E8
L_8016C560:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r25, -0x2c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
asm void fn_8016C580(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x120
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    mr r31, r3
    addi r3, r1, 0x70
    bl fn_8015D25C
    bl fn_8015DD34
    bl fn_8015DCC8
    addi r3, r1, 0xb0
    bl fn_8015D25C
    addi r3, r1, 0x70
    bl fn_8015D214
    lfs f1, lbl_8038ACDC(r0)
    lis r3, lbl_802FA600@ha
    addi r4, r3, lbl_802FA600@l
    lfs f3, lbl_8038ACCC(r0)
    fmr f2, f1
    stfs f1, 0x0(r4)
    addi r3, r1, 0x40
    stfs f1, 0x18(r4)
    bl fn_8013ADD0
    lis r4, lbl_802FA600@ha
    addi r3, r1, 0x40
    addi r4, r4, lbl_802FA600@l
    addi r5, r1, 0x10
    bl fn_8013AD04
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016C61C
    li r0, 0x0
    b L_8016C854
L_8016C61C:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016C678
    li r5, 0x0
    b L_8016C684
    b L_8016C678
L_8016C634:
    cmpwi r0, 0x2
    beq L_8016C66C
    bge L_8016C650
    cmpwi r0, 0x0
    beq L_8016C65C
    bge L_8016C664
    b L_8016C678
L_8016C650:
    cmpwi r0, 0x4
    bge L_8016C678
    b L_8016C674
L_8016C65C:
    addi r5, r5, 0x18
    b L_8016C678
L_8016C664:
    addi r5, r5, 0x18
    b L_8016C678
L_8016C66C:
    addi r5, r5, 0x8
    b L_8016C678
L_8016C674:
    addi r5, r5, 0x8
L_8016C678:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016C634
L_8016C684:
    cmplwi r5, 0x0
    beq L_8016C6E4
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016C850
L_8016C6E4:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016C6F4
    li r30, 0x0
    b L_8016C74C
L_8016C6F4:
    lwz r30, 0x14(r3)
    b L_8016C740
L_8016C6FC:
    cmpwi r0, 0x2
    beq L_8016C734
    bge L_8016C718
    cmpwi r0, 0x0
    beq L_8016C724
    bge L_8016C72C
    b L_8016C740
L_8016C718:
    cmpwi r0, 0x4
    bge L_8016C740
    b L_8016C73C
L_8016C724:
    addi r30, r30, 0x18
    b L_8016C740
L_8016C72C:
    addi r30, r30, 0x18
    b L_8016C740
L_8016C734:
    addi r30, r30, 0x8
    b L_8016C740
L_8016C73C:
    addi r30, r30, 0x8
L_8016C740:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016C6FC
L_8016C74C:
    cmplwi r30, 0x0
    beq L_8016C848
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016C830
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016C830
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0xf0(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0xf4(r1)
    lfd f1, 0xf0(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016C7D0
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016C7D0:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0xf0(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0xf4(r1)
    lfd f2, 0xf0(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016C830
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016C830:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016C850
L_8016C848:
    li r0, 0x0
    b L_8016C854
L_8016C850:
    li r0, 0x1
L_8016C854:
    cmplwi r0, 0x0
    beq L_8016C86C
    addi r3, r1, 0x10
    addi r4, r31, 0x2c
    mr r5, r3
    bl fn_8013AD04
L_8016C86C:
    lwz r4, 0x24(r31)
    addi r3, r1, 0x10
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    addi r3, r1, 0xb0
    lwz r4, 0x20(r31)
    li r5, 0x0
    slwi r0, r0, 2
    addi r6, r4, 0x1e
    add r4, r31, r0
    stw r6, 0x94(r4)
    lwz r0, 0x0(r31)
    slwi r0, r0, 2
    add r4, r31, r0
    lwz r4, 0x94(r4)
    bl fn_8018964C
    lwz r0, 0x0(r31)
    lwz r3, 0x80(r31)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016C8D0
    b L_8016C8E4
L_8016C8D0:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B5B0
    b L_8016C8F4
L_8016C8E4:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B1E8
L_8016C8F4:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}
asm void fn_8016C918(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x110
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stmw r25, -0x2c(r12)
    mr r29, r3
    addi r3, r1, 0xa0
    lwz r4, 0x88(r29)
    lwz r31, 0x8c(r29)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r31)
    slwi r0, r0, 3
    add r30, r4, r0
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8(r0)
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge L_8016C994
    lfs f0, lbl_8038ACE4(r0)
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
L_8016C994:
    lis r3, lbl_802FA2B0@ha
    addi r3, r3, lbl_802FA2B0@l
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0x60
    bl fn_8015D25C
    addi r3, r1, 0xa0
    bl fn_8015D214
    lwz r3, 0x24(r31)
    addi r27, r1, 0x90
    lwz r26, 0x0(r30)
    cmplwi r3, 0x0
    beq L_8016CA9C
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016CA9C
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r25, 0x60(r31)
    bl fn_8015CDF8
    lfs f31, lbl_8038ACDC(r0)
    li r28, 0x0
    b L_8016CA80
L_8016C9F4:
    psq_l f0, 0x0(r25), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r25), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r25), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r25), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r25), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r25), 1, 5
    addi r3, r1, 0x4c
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x40
    addi r4, r1, 0x10
    bl fn_8015EAE8
    mr r4, r27
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl fn_8013B2C8
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x30(r1)
    addi r28, r28, 0x1
    addi r25, r25, 0xc
    fmadds f0, f31, f0, f31
    stfs f0, 0x4(r26)
    lfs f0, 0x28(r1)
    fmadds f0, f31, f0, f31
    stfs f0, 0x0(r26)
    addi r26, r26, 0x8
L_8016CA80:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt L_8016C9F4
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b L_8016CB18
L_8016CA9C:
    lwz r25, 0x60(r31)
    lwz r28, 0x68(r31)
    lhz r31, 0x64(r31)
    lfs f31, lbl_8038ACDC(r0)
    b L_8016CB10
L_8016CAB0:
    mr r4, r25
    addi r3, r1, 0x4c
    bl fn_8015EA1C
    mr r4, r28
    addi r3, r1, 0x40
    bl fn_8015EAE8
    mr r4, r27
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl fn_8013B2C8
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x30(r1)
    subi r31, r31, 0x1
    addi r25, r25, 0xc
    addi r28, r28, 0xc
    fmadds f0, f31, f0, f31
    stfs f0, 0x4(r26)
    lfs f0, 0x28(r1)
    fmadds f0, f31, f0, f31
    stfs f0, 0x0(r26)
    addi r26, r26, 0x8
L_8016CB10:
    cmpwi r31, 0x0
    bne L_8016CAB0
L_8016CB18:
    lhz r0, 0x4(r30)
    lwz r3, 0x0(r30)
    slwi r4, r0, 3
    bl DCFlushRange
    bl fn_80189934
    lwz r0, 0x0(r29)
    lwz r3, 0x80(r29)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016CB48
    b L_8016CB5C
L_8016CB48:
    lis r4, fn_8016AE58@ha
    mr r3, r29
    addi r4, r4, fn_8016AE58@l
    bl fn_8016B5B0
    b L_8016CB6C
L_8016CB5C:
    lis r4, fn_8016AE58@ha
    mr r3, r29
    addi r4, r4, fn_8016AE58@l
    bl fn_8016B1E8
L_8016CB6C:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r25, -0x2c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
asm void fn_8016CB8C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x1d0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, 0xFE8(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, 0xFD8(r12), 0, 0
    stmw r24, -0x50(r12)
    mr r27, r3
    addi r3, r1, 0x130
    lwz r4, 0x88(r27)
    lwz r29, 0x8c(r27)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r29)
    slwi r0, r0, 3
    add r28, r4, r0
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8(r0)
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge L_8016CC18
    lfs f0, lbl_8038ACE4(r0)
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
L_8016CC18:
    lis r3, lbl_802FA2B0@ha
    addi r3, r3, lbl_802FA2B0@l
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0xf0
    bl fn_8015D25C
    addi r3, r1, 0x130
    bl fn_8015D214
    lwz r3, 0x88(r27)
    addi r31, r1, 0x120
    lwz r30, 0x0(r28)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne L_8016CC58
    li r3, 0x0
    b L_8016CCB0
L_8016CC58:
    lwz r3, 0x14(r3)
    b L_8016CCA4
L_8016CC60:
    cmpwi r0, 0x2
    beq L_8016CC98
    bge L_8016CC7C
    cmpwi r0, 0x0
    beq L_8016CC88
    bge L_8016CC90
    b L_8016CCA4
L_8016CC7C:
    cmpwi r0, 0x4
    bge L_8016CCA4
    b L_8016CCA0
L_8016CC88:
    addi r3, r3, 0x18
    b L_8016CCA4
L_8016CC90:
    addi r3, r3, 0x18
    b L_8016CCA4
L_8016CC98:
    addi r3, r3, 0x8
    b L_8016CCA4
L_8016CCA0:
    addi r3, r3, 0x8
L_8016CCA4:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x2
    bne L_8016CC60
L_8016CCB0:
    cmplwi r3, 0x0
    beq L_8016CCC0
    lfs f31, 0x4(r3)
    b L_8016CCC4
L_8016CCC0:
    lfs f31, lbl_8038ACC8(r0)
L_8016CCC4:
    lwz r3, 0x24(r29)
    cmplwi r3, 0x0
    beq L_8016CDEC
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016CDEC
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r25, 0x60(r29)
    bl fn_8015CDF8
    lfs f30, lbl_8038ACEC(r0)
    li r26, 0x0
    lfs f29, lbl_8038ACCC(r0)
    b L_8016CDD0
L_8016CD00:
    psq_l f0, 0x0(r25), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r25), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r25), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r25), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r25), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r25), 1, 5
    addi r3, r1, 0x4c
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x40
    addi r4, r1, 0x10
    bl fn_8015EAE8
    mr r4, r31
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl fn_8013B2C8
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    stfs f0, 0x4(r30)
    lfs f1, 0x28(r1)
    lfs f2, 0x30(r1)
    bl fn_801FFCC0
    frsp f0, f1
    fadds f0, f31, f0
    fmuls f0, f30, f0
    fcmpo cr0, f0, f29
    stfs f0, 0x0(r30)
    ble L_8016CDA8
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF0(r0)
    fsubs f0, f1, f0
    stfs f0, 0x0(r30)
    b L_8016CDC4
L_8016CDA8:
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF4(r0)
    fcmpo cr0, f1, f0
    bge L_8016CDC4
    lfs f0, lbl_8038ACF0(r0)
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
L_8016CDC4:
    addi r26, r26, 0x1
    addi r25, r25, 0xc
    addi r30, r30, 0x8
L_8016CDD0:
    lhz r0, 0x64(r29)
    cmpw r26, r0
    blt L_8016CD00
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b L_8016CEB4
L_8016CDEC:
    lwz r25, 0x60(r29)
    li r26, 0x0
    lwz r24, 0x68(r29)
    lfs f29, lbl_8038ACEC(r0)
    lfs f30, lbl_8038ACCC(r0)
    b L_8016CEA8
L_8016CE04:
    mr r4, r25
    addi r3, r1, 0x4c
    bl fn_8015EA1C
    mr r4, r24
    addi r3, r1, 0x40
    bl fn_8015EAE8
    mr r4, r31
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl fn_8013B2C8
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    stfs f0, 0x4(r30)
    lfs f1, 0x28(r1)
    lfs f2, 0x30(r1)
    bl fn_801FFCC0
    frsp f0, f1
    fadds f0, f31, f0
    fmuls f0, f29, f0
    fcmpo cr0, f0, f30
    stfs f0, 0x0(r30)
    ble L_8016CE7C
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF0(r0)
    fsubs f0, f1, f0
    stfs f0, 0x0(r30)
    b L_8016CE98
L_8016CE7C:
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF4(r0)
    fcmpo cr0, f1, f0
    bge L_8016CE98
    lfs f0, lbl_8038ACF0(r0)
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
L_8016CE98:
    addi r26, r26, 0x1
    addi r25, r25, 0xc
    addi r24, r24, 0xc
    addi r30, r30, 0x8
L_8016CEA8:
    lhz r0, 0x64(r29)
    cmpw r26, r0
    blt L_8016CE04
L_8016CEB4:
    lhz r0, 0x4(r28)
    lwz r3, 0x0(r28)
    slwi r4, r0, 3
    bl fn_8012F134
    bl fn_80189934
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0x88
    lfs f2, lbl_8038ACE0(r0)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013AE04
    lfs f1, lbl_8038ACDC(r0)
    addi r3, r1, 0xb8
    lfs f3, lbl_8038ACCC(r0)
    fmr f2, f1
    bl fn_8013ADD0
    addi r3, r1, 0xb8
    addi r4, r1, 0x88
    addi r5, r1, 0x58
    bl fn_8013AD04
    lwz r3, 0x88(r27)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016CF18
    li r0, 0x0
    b L_8016D150
L_8016CF18:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016CF74
    li r5, 0x0
    b L_8016CF80
    b L_8016CF74
L_8016CF30:
    cmpwi r0, 0x2
    beq L_8016CF68
    bge L_8016CF4C
    cmpwi r0, 0x0
    beq L_8016CF58
    bge L_8016CF60
    b L_8016CF74
L_8016CF4C:
    cmpwi r0, 0x4
    bge L_8016CF74
    b L_8016CF70
L_8016CF58:
    addi r5, r5, 0x18
    b L_8016CF74
L_8016CF60:
    addi r5, r5, 0x18
    b L_8016CF74
L_8016CF68:
    addi r5, r5, 0x8
    b L_8016CF74
L_8016CF70:
    addi r5, r5, 0x8
L_8016CF74:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016CF30
L_8016CF80:
    cmplwi r5, 0x0
    beq L_8016CFE0
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r27, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016D14C
L_8016CFE0:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016CFF0
    li r28, 0x0
    b L_8016D048
L_8016CFF0:
    lwz r28, 0x14(r3)
    b L_8016D03C
L_8016CFF8:
    cmpwi r0, 0x2
    beq L_8016D030
    bge L_8016D014
    cmpwi r0, 0x0
    beq L_8016D020
    bge L_8016D028
    b L_8016D03C
L_8016D014:
    cmpwi r0, 0x4
    bge L_8016D03C
    b L_8016D038
L_8016D020:
    addi r28, r28, 0x18
    b L_8016D03C
L_8016D028:
    addi r28, r28, 0x18
    b L_8016D03C
L_8016D030:
    addi r28, r28, 0x8
    b L_8016D03C
L_8016D038:
    addi r28, r28, 0x8
L_8016D03C:
    lwz r0, 0x0(r28)
    cmplwi r0, 0x1
    bne L_8016CFF8
L_8016D048:
    cmplwi r28, 0x0
    beq L_8016D144
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016D12C
    lwz r0, 0x14(r28)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016D12C
    stw r3, 0x14(r28)
    lfs f29, 0x4(r28)
    fmr f1, f29
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x170(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x174(r1)
    lfd f1, 0x170(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f29
    stfs f1, 0xc(r28)
    lfs f1, 0x4(r28)
    fcmpo cr0, f1, f0
    bge L_8016D0CC
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r28)
    fadds f0, f1, f0
    stfs f0, 0xc(r28)
L_8016D0CC:
    lfs f0, 0x8(r28)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x170(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r28)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x174(r1)
    lfd f2, 0x170(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r28)
    lfs f1, 0x8(r28)
    fcmpo cr0, f1, f0
    bge L_8016D12C
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r28)
    fadds f0, f1, f0
    stfs f0, 0x10(r28)
L_8016D12C:
    lfs f1, 0xc(r28)
    addi r3, r27, 0x2c
    lfs f2, 0x10(r28)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016D14C
L_8016D144:
    li r0, 0x0
    b L_8016D150
L_8016D14C:
    li r0, 0x1
L_8016D150:
    cmplwi r0, 0x0
    beq L_8016D168
    addi r3, r1, 0x58
    addi r4, r27, 0x2c
    mr r5, r3
    bl fn_8013AD04
L_8016D168:
    lwz r4, 0x24(r27)
    addi r3, r1, 0x58
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r27)
    lwz r3, 0x80(r27)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016D198
    b L_8016D1AC
L_8016D198:
    lis r4, fn_8016BC80@ha
    mr r3, r27
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B5B0
    b L_8016D1BC
L_8016D1AC:
    lis r4, fn_8016BC80@ha
    mr r3, r27
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B1E8
L_8016D1BC:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, 0xFE8(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, 0xFD8(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r24, -0x50(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
asm void fn_8016D1EC(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r31, r3
    lwz r3, 0x88(r3)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016D224
    li r0, 0x0
    b L_8016D45C
L_8016D224:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016D280
    li r5, 0x0
    b L_8016D28C
    b L_8016D280
L_8016D23C:
    cmpwi r0, 0x2
    beq L_8016D274
    bge L_8016D258
    cmpwi r0, 0x0
    beq L_8016D264
    bge L_8016D26C
    b L_8016D280
L_8016D258:
    cmpwi r0, 0x4
    bge L_8016D280
    b L_8016D27C
L_8016D264:
    addi r5, r5, 0x18
    b L_8016D280
L_8016D26C:
    addi r5, r5, 0x18
    b L_8016D280
L_8016D274:
    addi r5, r5, 0x8
    b L_8016D280
L_8016D27C:
    addi r5, r5, 0x8
L_8016D280:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016D23C
L_8016D28C:
    cmplwi r5, 0x0
    beq L_8016D2EC
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016D458
L_8016D2EC:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016D2FC
    li r30, 0x0
    b L_8016D354
L_8016D2FC:
    lwz r30, 0x14(r3)
    b L_8016D348
L_8016D304:
    cmpwi r0, 0x2
    beq L_8016D33C
    bge L_8016D320
    cmpwi r0, 0x0
    beq L_8016D32C
    bge L_8016D334
    b L_8016D348
L_8016D320:
    cmpwi r0, 0x4
    bge L_8016D348
    b L_8016D344
L_8016D32C:
    addi r30, r30, 0x18
    b L_8016D348
L_8016D334:
    addi r30, r30, 0x18
    b L_8016D348
L_8016D33C:
    addi r30, r30, 0x8
    b L_8016D348
L_8016D344:
    addi r30, r30, 0x8
L_8016D348:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016D304
L_8016D354:
    cmplwi r30, 0x0
    beq L_8016D450
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016D438
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016D438
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016D3D8
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016D3D8:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016D438
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016D438:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016D458
L_8016D450:
    li r0, 0x0
    b L_8016D45C
L_8016D458:
    li r0, 0x1
L_8016D45C:
    cmplwi r0, 0x0
    beq L_8016D538
    lwz r3, 0x88(r31)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne L_8016D47C
    li r30, 0x0
    b L_8016D4D4
L_8016D47C:
    lwz r30, 0x14(r3)
    b L_8016D4C8
L_8016D484:
    cmpwi r0, 0x2
    beq L_8016D4BC
    bge L_8016D4A0
    cmpwi r0, 0x0
    beq L_8016D4AC
    bge L_8016D4B4
    b L_8016D4C8
L_8016D4A0:
    cmpwi r0, 0x4
    bge L_8016D4C8
    b L_8016D4C4
L_8016D4AC:
    addi r30, r30, 0x18
    b L_8016D4C8
L_8016D4B4:
    addi r30, r30, 0x18
    b L_8016D4C8
L_8016D4BC:
    addi r30, r30, 0x8
    b L_8016D4C8
L_8016D4C4:
    addi r30, r30, 0x8
L_8016D4C8:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016D484
L_8016D4D4:
    cmplwi r30, 0x0
    beq L_8016D538
    lfs f1, lbl_8038AD00(r0)
    lfs f0, 0xc(r30)
    lfs f2, lbl_8038ACFC(r0)
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_8015F068
    lfs f2, lbl_8038AD00(r0)
    lfs f0, 0x10(r30)
    lfs f3, lbl_8038ACF8(r0)
    fmuls f0, f2, f0
    lfs f2, lbl_8038ACFC(r0)
    fmuls f31, f3, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    bl fn_8015F068
    lfs f0, lbl_8038ACF8(r0)
    fmuls f3, f0, f1
    b L_8016D580
L_8016D538:
    lwz r0, lbl_8038696C(r0)
    lis r3, 0x1b4f
    subi r3, r3, 0x7e4b
    slwi r0, r0, 16
    mulhwu r0, r3, r0
    srwi r3, r0, 5
    bl fn_8015F068
    lwz r0, lbl_8038696C(r0)
    lis r3, 0x1b4f
    lfs f0, lbl_8038AD04(r0)
    subi r3, r3, 0x7e4b
    slwi r0, r0, 16
    mulhwu r0, r3, r0
    fmuls f31, f0, f1
    srwi r3, r0, 5
    bl fn_8015F068
    lfs f0, lbl_8038AD08(r0)
    fmuls f3, f0, f1
L_8016D580:
    lfs f0, lbl_8038ACDC(r0)
    addi r4, r1, 0x8
    lfs f1, lbl_8038ACC8(r0)
    li r3, 0x1
    fmuls f2, f31, f0
    li r5, 0x1
    fmuls f0, f3, f0
    stfs f1, 0xc(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl fn_801828EC
    mr r3, r31
    li r4, 0x1
    bl fn_8016E80C
    lwz r0, 0x0(r31)
    li r4, 0x0
    lwz r3, 0x20(r31)
    li r5, 0x0
    slwi r0, r0, 2
    li r6, 0x0
    addi r8, r3, 0x1e
    li r7, 0x7d
    add r3, r31, r0
    stw r8, 0x94(r3)
    lwz r3, 0x20(r31)
    addi r0, r3, 0x3
    stw r0, 0x20(r31)
    lwz r3, 0x0(r31)
    bl fn_80182218
    lwz r3, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    addi r0, r3, 0x1
    li r7, 0x7d
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r5, 0x88(r31)
    lwz r3, 0x0(r31)
    lbz r5, 0x39(r5)
    addi r5, r5, 0x4
    bl fn_80182218
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x70(r31)
    addi r0, r3, 0x1
    stw r0, 0x70(r31)
    lwz r3, 0x74(r31)
    addi r0, r3, 0x1
    stw r0, 0x74(r31)
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
asm void fn_8016D684(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r31, r3
    lwz r3, 0x88(r3)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016D6BC
    li r0, 0x0
    b L_8016D8F4
L_8016D6BC:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016D718
    li r5, 0x0
    b L_8016D724
    b L_8016D718
L_8016D6D4:
    cmpwi r0, 0x2
    beq L_8016D70C
    bge L_8016D6F0
    cmpwi r0, 0x0
    beq L_8016D6FC
    bge L_8016D704
    b L_8016D718
L_8016D6F0:
    cmpwi r0, 0x4
    bge L_8016D718
    b L_8016D714
L_8016D6FC:
    addi r5, r5, 0x18
    b L_8016D718
L_8016D704:
    addi r5, r5, 0x18
    b L_8016D718
L_8016D70C:
    addi r5, r5, 0x8
    b L_8016D718
L_8016D714:
    addi r5, r5, 0x8
L_8016D718:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016D6D4
L_8016D724:
    cmplwi r5, 0x0
    beq L_8016D784
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016D8F0
L_8016D784:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016D794
    li r30, 0x0
    b L_8016D7EC
L_8016D794:
    lwz r30, 0x14(r3)
    b L_8016D7E0
L_8016D79C:
    cmpwi r0, 0x2
    beq L_8016D7D4
    bge L_8016D7B8
    cmpwi r0, 0x0
    beq L_8016D7C4
    bge L_8016D7CC
    b L_8016D7E0
L_8016D7B8:
    cmpwi r0, 0x4
    bge L_8016D7E0
    b L_8016D7DC
L_8016D7C4:
    addi r30, r30, 0x18
    b L_8016D7E0
L_8016D7CC:
    addi r30, r30, 0x18
    b L_8016D7E0
L_8016D7D4:
    addi r30, r30, 0x8
    b L_8016D7E0
L_8016D7DC:
    addi r30, r30, 0x8
L_8016D7E0:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016D79C
L_8016D7EC:
    cmplwi r30, 0x0
    beq L_8016D8E8
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016D8D0
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016D8D0
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016D870
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016D870:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016D8D0
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016D8D0:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016D8F0
L_8016D8E8:
    li r0, 0x0
    b L_8016D8F4
L_8016D8F0:
    li r0, 0x1
L_8016D8F4:
    cmplwi r0, 0x0
    beq L_8016D9D0
    lwz r3, 0x88(r31)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne L_8016D914
    li r30, 0x0
    b L_8016D96C
L_8016D914:
    lwz r30, 0x14(r3)
    b L_8016D960
L_8016D91C:
    cmpwi r0, 0x2
    beq L_8016D954
    bge L_8016D938
    cmpwi r0, 0x0
    beq L_8016D944
    bge L_8016D94C
    b L_8016D960
L_8016D938:
    cmpwi r0, 0x4
    bge L_8016D960
    b L_8016D95C
L_8016D944:
    addi r30, r30, 0x18
    b L_8016D960
L_8016D94C:
    addi r30, r30, 0x18
    b L_8016D960
L_8016D954:
    addi r30, r30, 0x8
    b L_8016D960
L_8016D95C:
    addi r30, r30, 0x8
L_8016D960:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016D91C
L_8016D96C:
    cmplwi r30, 0x0
    beq L_8016D9D0
    lfs f1, lbl_8038AD00(r0)
    lfs f0, 0xc(r30)
    lfs f2, lbl_8038ACFC(r0)
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_8015F068
    lfs f2, lbl_8038AD00(r0)
    lfs f0, 0x10(r30)
    lfs f3, lbl_8038ACF8(r0)
    fmuls f0, f2, f0
    lfs f2, lbl_8038ACFC(r0)
    fmuls f31, f3, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    bl fn_8015F068
    lfs f0, lbl_8038ACF8(r0)
    fmuls f3, f0, f1
    b L_8016DA18
L_8016D9D0:
    lwz r0, lbl_8038696C(r0)
    lis r3, 0x1b4f
    subi r3, r3, 0x7e4b
    slwi r0, r0, 16
    mulhwu r0, r3, r0
    srwi r3, r0, 5
    bl fn_8015F068
    lwz r0, lbl_8038696C(r0)
    lis r3, 0x1b4f
    lfs f0, lbl_8038AD04(r0)
    subi r3, r3, 0x7e4b
    slwi r0, r0, 16
    mulhwu r0, r3, r0
    fmuls f31, f0, f1
    srwi r3, r0, 5
    bl fn_8015F068
    lfs f0, lbl_8038AD08(r0)
    fmuls f3, f0, f1
L_8016DA18:
    lfs f0, lbl_8038ACDC(r0)
    addi r4, r1, 0x8
    lfs f1, lbl_8038ACC8(r0)
    li r3, 0x1
    fmuls f2, f31, f0
    li r5, 0x1
    fmuls f0, f3, f0
    stfs f1, 0xc(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl fn_801828EC
    mr r3, r31
    li r4, 0x0
    bl fn_8016E80C
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    li r7, 0x7d
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r5, 0x88(r31)
    lwz r3, 0x0(r31)
    lbz r5, 0x19(r5)
    addi r5, r5, 0x4
    bl fn_80182218
    lwz r3, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    addi r0, r3, 0x1
    li r7, 0x7d
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r5, 0x88(r31)
    lwz r3, 0x0(r31)
    lbz r5, 0x39(r5)
    addi r5, r5, 0x4
    bl fn_80182218
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x70(r31)
    addi r0, r3, 0x1
    stw r0, 0x70(r31)
    lwz r3, 0x74(r31)
    addi r0, r3, 0x1
    stw r0, 0x74(r31)
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
asm void fn_8016DB14(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lfs f0, lbl_8038ACC8(r0)
    mr r31, r3
    lfs f1, lbl_8038AD0C(r0)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    li r3, 0x1
    li r5, 0x1
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_801828EC
    mr r3, r31
    li r4, 0x1
    bl fn_8016E80C
    lwz r0, 0x0(r31)
    li r4, 0x0
    lwz r3, 0x20(r31)
    li r5, 0x0
    slwi r0, r0, 2
    li r6, 0x0
    addi r8, r3, 0x1e
    li r7, 0x7d
    add r3, r31, r0
    stw r8, 0x94(r3)
    lwz r3, 0x20(r31)
    addi r0, r3, 0x3
    stw r0, 0x20(r31)
    lwz r3, 0x0(r31)
    bl fn_80182218
    lwz r3, 0x88(r31)
    addi r0, r3, 0x20
    stw r0, 0x88(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016DBDC
    li r0, 0x0
    b L_8016DE14
L_8016DBDC:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016DC38
    li r5, 0x0
    b L_8016DC44
    b L_8016DC38
L_8016DBF4:
    cmpwi r0, 0x2
    beq L_8016DC2C
    bge L_8016DC10
    cmpwi r0, 0x0
    beq L_8016DC1C
    bge L_8016DC24
    b L_8016DC38
L_8016DC10:
    cmpwi r0, 0x4
    bge L_8016DC38
    b L_8016DC34
L_8016DC1C:
    addi r5, r5, 0x18
    b L_8016DC38
L_8016DC24:
    addi r5, r5, 0x18
    b L_8016DC38
L_8016DC2C:
    addi r5, r5, 0x8
    b L_8016DC38
L_8016DC34:
    addi r5, r5, 0x8
L_8016DC38:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016DBF4
L_8016DC44:
    cmplwi r5, 0x0
    beq L_8016DCA4
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016DE10
L_8016DCA4:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016DCB4
    li r30, 0x0
    b L_8016DD0C
L_8016DCB4:
    lwz r30, 0x14(r3)
    b L_8016DD00
L_8016DCBC:
    cmpwi r0, 0x2
    beq L_8016DCF4
    bge L_8016DCD8
    cmpwi r0, 0x0
    beq L_8016DCE4
    bge L_8016DCEC
    b L_8016DD00
L_8016DCD8:
    cmpwi r0, 0x4
    bge L_8016DD00
    b L_8016DCFC
L_8016DCE4:
    addi r30, r30, 0x18
    b L_8016DD00
L_8016DCEC:
    addi r30, r30, 0x18
    b L_8016DD00
L_8016DCF4:
    addi r30, r30, 0x8
    b L_8016DD00
L_8016DCFC:
    addi r30, r30, 0x8
L_8016DD00:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016DCBC
L_8016DD0C:
    cmplwi r30, 0x0
    beq L_8016DE08
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016DDF0
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016DDF0
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016DD90
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016DD90:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016DDF0
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016DDF0:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016DE10
L_8016DE08:
    li r0, 0x0
    b L_8016DE14
L_8016DE10:
    li r0, 0x1
L_8016DE14:
    cmplwi r0, 0x0
    beq L_8016DE78
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
    b L_8016DF1C
L_8016DE78:
    lis r3, 0x1b4f
    lwz r5, lbl_8038696C(r0)
    subi r3, r3, 0x7e4b
    lis r0, 0x4330
    mulhwu r4, r3, r5
    lfs f2, lbl_8038ACC8(r0)
    stw r0, 0x20(r1)
    addi r3, r31, 0x2c
    lfd f4, lbl_8038ACD0(r0)
    fmr f3, f2
    srwi r4, r4, 5
    lfs f0, lbl_8038AD10(r0)
    mulli r0, r4, 0x12c
    subf r0, r0, r5
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f4
    fdivs f1, f1, f0
    bl fn_8013ADD0
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
L_8016DF1C:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x70(r31)
    addi r0, r3, 0x1
    stw r0, 0x70(r31)
    lwz r3, 0x74(r31)
    addi r0, r3, 0x1
    stw r0, 0x74(r31)
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
asm void fn_8016DF60(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lfs f0, lbl_8038ACC8(r0)
    mr r31, r3
    lfs f1, lbl_8038AD0C(r0)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    li r3, 0x1
    li r5, 0x1
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_801828EC
    mr r3, r31
    li r4, 0x0
    bl fn_8016E80C
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    li r7, 0x7d
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r5, 0x88(r31)
    lwz r3, 0x0(r31)
    lbz r5, 0x19(r5)
    addi r5, r5, 0x4
    bl fn_80182218
    lwz r3, 0x88(r31)
    addi r0, r3, 0x20
    stw r0, 0x88(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016E020
    li r0, 0x0
    b L_8016E258
L_8016E020:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016E07C
    li r5, 0x0
    b L_8016E088
    b L_8016E07C
L_8016E038:
    cmpwi r0, 0x2
    beq L_8016E070
    bge L_8016E054
    cmpwi r0, 0x0
    beq L_8016E060
    bge L_8016E068
    b L_8016E07C
L_8016E054:
    cmpwi r0, 0x4
    bge L_8016E07C
    b L_8016E078
L_8016E060:
    addi r5, r5, 0x18
    b L_8016E07C
L_8016E068:
    addi r5, r5, 0x18
    b L_8016E07C
L_8016E070:
    addi r5, r5, 0x8
    b L_8016E07C
L_8016E078:
    addi r5, r5, 0x8
L_8016E07C:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016E038
L_8016E088:
    cmplwi r5, 0x0
    beq L_8016E0E8
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016E254
L_8016E0E8:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016E0F8
    li r30, 0x0
    b L_8016E150
L_8016E0F8:
    lwz r30, 0x14(r3)
    b L_8016E144
L_8016E100:
    cmpwi r0, 0x2
    beq L_8016E138
    bge L_8016E11C
    cmpwi r0, 0x0
    beq L_8016E128
    bge L_8016E130
    b L_8016E144
L_8016E11C:
    cmpwi r0, 0x4
    bge L_8016E144
    b L_8016E140
L_8016E128:
    addi r30, r30, 0x18
    b L_8016E144
L_8016E130:
    addi r30, r30, 0x18
    b L_8016E144
L_8016E138:
    addi r30, r30, 0x8
    b L_8016E144
L_8016E140:
    addi r30, r30, 0x8
L_8016E144:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016E100
L_8016E150:
    cmplwi r30, 0x0
    beq L_8016E24C
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016E234
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016E234
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016E1D4
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016E1D4:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016E234
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016E234:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016E254
L_8016E24C:
    li r0, 0x0
    b L_8016E258
L_8016E254:
    li r0, 0x1
L_8016E258:
    cmplwi r0, 0x0
    beq L_8016E2BC
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
    b L_8016E360
L_8016E2BC:
    lis r3, 0x1b4f
    lwz r5, lbl_8038696C(r0)
    subi r3, r3, 0x7e4b
    lis r0, 0x4330
    mulhwu r4, r3, r5
    lfs f2, lbl_8038ACC8(r0)
    stw r0, 0x20(r1)
    addi r3, r31, 0x2c
    lfd f4, lbl_8038ACD0(r0)
    fmr f3, f2
    srwi r4, r4, 5
    lfs f0, lbl_8038AD10(r0)
    mulli r0, r4, 0x12c
    subf r0, r0, r5
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f4
    fdivs f1, f1, f0
    bl fn_8013ADD0
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
L_8016E360:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x70(r31)
    addi r0, r3, 0x1
    stw r0, 0x70(r31)
    lwz r3, 0x74(r31)
    addi r0, r3, 0x1
    stw r0, 0x74(r31)
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
asm void fn_8016E3A4(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lfs f0, lbl_8038ACC8(r0)
    mr r31, r3
    lfs f1, lbl_8038AD0C(r0)
    addi r4, r1, 0x10
    stfs f0, 0x14(r1)
    li r3, 0x1
    li r5, 0x1
    stfs f1, 0x10(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x24(r1)
    bl fn_801828EC
    lwz r3, 0x70(r31)
    li r0, 0x0
    li r5, 0x0
    li r6, 0x3
    stw r3, lbl_80386968(r0)
    li r7, 0x1
    li r8, 0x0
    li r9, 0x0
    lwz r3, 0x74(r31)
    li r10, 0x0
    lwz r4, 0x0(r31)
    slwi r3, r3, 2
    addi r4, r4, 0x1
    add r3, r31, r3
    stw r4, 0xf4(r3)
    lwz r3, 0x74(r31)
    lwz r4, 0x4(r31)
    slwi r3, r3, 2
    addi r4, r4, 0x1
    add r3, r31, r3
    stw r4, 0x144(r3)
    stw r0, 0x8(r1)
    stw r0, 0xc(r1)
    lwz r3, 0x70(r31)
    lwz r4, 0x74(r31)
    bl fn_801827C4
    mr r3, r31
    bl fn_8016C918
    lwz r3, 0x88(r31)
    addi r0, r3, 0x20
    stw r0, 0x88(r31)
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016E488
    li r0, 0x0
    b L_8016E6C0
L_8016E488:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016E4E4
    li r5, 0x0
    b L_8016E4F0
    b L_8016E4E4
L_8016E4A0:
    cmpwi r0, 0x2
    beq L_8016E4D8
    bge L_8016E4BC
    cmpwi r0, 0x0
    beq L_8016E4C8
    bge L_8016E4D0
    b L_8016E4E4
L_8016E4BC:
    cmpwi r0, 0x4
    bge L_8016E4E4
    b L_8016E4E0
L_8016E4C8:
    addi r5, r5, 0x18
    b L_8016E4E4
L_8016E4D0:
    addi r5, r5, 0x18
    b L_8016E4E4
L_8016E4D8:
    addi r5, r5, 0x8
    b L_8016E4E4
L_8016E4E0:
    addi r5, r5, 0x8
L_8016E4E4:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016E4A0
L_8016E4F0:
    cmplwi r5, 0x0
    beq L_8016E550
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8(r0)
    addi r3, r31, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl fn_8013ADD0
    b L_8016E6BC
L_8016E550:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016E560
    li r30, 0x0
    b L_8016E5B8
L_8016E560:
    lwz r30, 0x14(r3)
    b L_8016E5AC
L_8016E568:
    cmpwi r0, 0x2
    beq L_8016E5A0
    bge L_8016E584
    cmpwi r0, 0x0
    beq L_8016E590
    bge L_8016E598
    b L_8016E5AC
L_8016E584:
    cmpwi r0, 0x4
    bge L_8016E5AC
    b L_8016E5A8
L_8016E590:
    addi r30, r30, 0x18
    b L_8016E5AC
L_8016E598:
    addi r30, r30, 0x18
    b L_8016E5AC
L_8016E5A0:
    addi r30, r30, 0x8
    b L_8016E5AC
L_8016E5A8:
    addi r30, r30, 0x8
L_8016E5AC:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016E568
L_8016E5B8:
    cmplwi r30, 0x0
    beq L_8016E6B4
    lwz r0, lbl_8038593C(r0)
    cmplwi r0, 0x0
    beq L_8016E69C
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974(r0)
    cmplw r0, r3
    beq L_8016E69C
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0(r0)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016E63C
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
L_8016E63C:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974(r0)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x2c(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016E69C
    lfs f1, lbl_8038ACCC(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
L_8016E69C:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8(r0)
    bl fn_8013ADD0
    b L_8016E6BC
L_8016E6B4:
    li r0, 0x0
    b L_8016E6C0
L_8016E6BC:
    li r0, 0x1
L_8016E6C0:
    cmplwi r0, 0x0
    beq L_8016E724
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
    b L_8016E7C8
L_8016E724:
    lis r3, 0x1b4f
    lwz r5, lbl_8038696C(r0)
    subi r3, r3, 0x7e4b
    lis r0, 0x4330
    mulhwu r4, r3, r5
    lfs f2, lbl_8038ACC8(r0)
    stw r0, 0x28(r1)
    addi r3, r31, 0x2c
    lfd f4, lbl_8038ACD0(r0)
    fmr f3, f2
    srwi r4, r4, 5
    lfs f0, lbl_8038AD10(r0)
    mulli r0, r4, 0x12c
    subf r0, r0, r5
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f4
    fdivs f1, f1, f0
    bl fn_8013ADD0
    lwz r4, 0x24(r31)
    addi r3, r31, 0x2c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    li r5, 0x3c
    li r4, 0x1
    li r6, 0x0
    slwi r0, r0, 2
    add r3, r31, r0
    stw r5, 0x94(r3)
    lwz r3, 0x88(r31)
    lwz r5, 0x24(r31)
    lbz r8, 0x19(r3)
    lwz r3, 0x0(r31)
    addi r7, r5, 0x40
    addi r5, r8, 0x4
    bl fn_80182218
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3
    stw r0, 0x24(r31)
L_8016E7C8:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x74(r31)
    addi r0, r3, 0x1
    stw r0, 0x74(r31)
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
asm void fn_8016E80C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x110
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, 0xFF8(r12), 0, 0
    stw r31, -0x14(r12)
    mr r31, r3
    cmplwi r4, 0x0
    lwz r0, 0x70(r3)
    stw r0, lbl_80386968(r0)
    beq L_8016E900
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r5, r1, 0xb0
    addi r4, r4, lbl_802FA0B0@l
    bl fn_8015CE60
    lfs f3, lbl_8038ACDC(r0)
    addi r3, r1, 0x50
    lfs f1, 0xb0(r1)
    lfs f2, 0xc0(r1)
    fmr f5, f3
    lfs f4, 0xd0(r1)
    fmr f6, f3
    lfs f31, 0xe0(r1)
    lfs f13, 0xb4(r1)
    lfs f12, 0xc4(r1)
    lfs f11, 0xd4(r1)
    lfs f10, 0xe4(r1)
    lfs f9, 0xb8(r1)
    lfs f8, 0xc8(r1)
    lfs f7, 0xd8(r1)
    lfs f0, 0xe8(r1)
    stfs f1, 0x80(r1)
    lfs f1, lbl_803868FC(r0)
    stfs f2, 0x84(r1)
    lfs f2, lbl_803868F8(r0)
    stfs f4, 0x88(r1)
    lfs f4, lbl_8038ACE0(r0)
    stfs f31, 0x8c(r1)
    stfs f13, 0x90(r1)
    stfs f12, 0x94(r1)
    stfs f11, 0x98(r1)
    stfs f10, 0x9c(r1)
    stfs f9, 0xa0(r1)
    stfs f8, 0xa4(r1)
    stfs f7, 0xa8(r1)
    stfs f0, 0xac(r1)
    bl fn_8013AFB8
    addi r3, r1, 0x50
    addi r4, r1, 0x80
    addi r5, r1, 0x20
    bl fn_8013AD04
    lwz r4, 0x20(r31)
    addi r3, r1, 0x20
    li r5, 0x0
    addi r4, r4, 0x1e
    bl fn_80187990
L_8016E900:
    lwz r3, 0x70(r31)
    li r0, 0x0
    lwz r4, 0x0(r31)
    li r5, 0x0
    slwi r3, r3, 2
    li r6, 0x3
    add r3, r31, r3
    li r7, 0x1
    stw r4, 0xb4(r3)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    lwz r4, 0x4(r31)
    addi r3, r4, 0x1
    stw r3, 0x4(r31)
    lwz r3, 0x70(r31)
    slwi r3, r3, 2
    add r3, r31, r3
    stw r4, 0x104(r3)
    lwz r3, 0x74(r31)
    lwz r4, 0x0(r31)
    slwi r3, r3, 2
    addi r4, r4, 0x1
    add r3, r31, r3
    stw r4, 0xf4(r3)
    lwz r4, 0x4(r31)
    addi r3, r4, 0x1
    stw r3, 0x4(r31)
    lwz r3, 0x74(r31)
    slwi r3, r3, 2
    add r3, r31, r3
    stw r4, 0x144(r3)
    stw r0, 0x8(r1)
    stw r0, 0xc(r1)
    lwz r3, 0x70(r31)
    lwz r4, 0x74(r31)
    bl fn_801827C4
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq L_8016EA80
    lwz r0, 0x70(r31)
    li r4, 0x4
    slwi r0, r0, 2
    add r3, r31, r0
    stw r4, 0x154(r3)
    lwz r3, 0x88(r31)
    lwz r0, 0x0(r3)
    rlwinm r3, r0, 0, 28, 0
    addis r0, r3, 0x8000
    cmplwi r0, 0x3
    bne L_8016EA0C
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    lwz r10, 0x8c(r31)
    lwz r3, 0x70(r31)
    lwz r0, 0x10(r10)
    extrwi r10, r0, 2, 4
    bl fn_80185370
    b L_8016EA40
L_8016EA0C:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    lwz r3, 0x70(r31)
    lwz r10, lbl_80386A7C(r0)
    bl fn_80185370
L_8016EA40:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    stw r0, 0xc(r1)
    li r7, 0x7
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r31)
    bl fn_801855BC
    b L_8016EBBC
L_8016EA80:
    lwz r0, 0x70(r31)
    li r4, 0xff
    slwi r0, r0, 2
    add r3, r31, r0
    stw r4, 0x154(r3)
    lwz r3, 0x70(r31)
    cmplwi r3, 0x0
    bne L_8016EB10
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r4, 0xf
    li r5, 0xf
    li r6, 0xf
    stw r0, 0xc(r1)
    li r7, 0x8
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80185370
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r31)
    bl fn_801855BC
    b L_8016EBBC
L_8016EB10:
    lwz r7, 0x88(r31)
    lbz r8, 0x1e(r7)
    cmplwi r8, 0xff
    bne L_8016EB54
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r4, 0x0
    li r5, 0x8
    li r6, 0x9
    stw r0, 0xc(r1)
    li r7, 0xf
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80185370
    b L_8016EB80
L_8016EB54:
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x8(r1)
    li r9, 0x0
    li r10, 0x0
    stw r0, 0xc(r1)
    lbz r4, 0x1a(r7)
    lbz r5, 0x1b(r7)
    lbz r6, 0x1c(r7)
    lbz r7, 0x1d(r7)
    bl fn_80185370
L_8016EB80:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x8(r1)
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    stw r0, 0xc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x10(r1)
    li r10, 0x0
    stw r0, 0x14(r1)
    lwz r3, 0x70(r31)
    bl fn_801855BC
L_8016EBBC:
    lwz r10, 0x0(r1)
    psq_l f31, 0xFF8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    mtlr r0
    mr r1, r10
    blr
}
void fn_8016EBDC(f32* p) {
    u8 color[4];
    u32 packed;

    fn_801849A4(4, 0, 0, 0, 0, 2, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 0);

    color[0] = (u8) (lbl_8038ACD8 * p[0]);
    color[1] = (u8) (lbl_8038ACD8 * p[1]);
    color[2] = (u8) (lbl_8038ACD8 * p[2]);
    color[3] = (u8) (lbl_8038ACD8 * p[3]);
    packed = *(u32*) color;
    fn_80184810(4, &packed);

    fn_80185370(0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
    fn_801855BC(0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    fn_80182604(0, 1, 1, 0, 1);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_8018916C(1);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_8018507C(1, 3, 0);
    fn_80184F1C(1, 4, 5, 7);
}

asm void fn_8016EDD4(void) {
    nofralloc
    stwu r1, -0x18(r1)
    slwi r7, r6, 1
    add r7, r7, r6
    addi r7, r7, 0x1
    srwi r7, r7, 1
    subi r7, r7, 0x1
    mtctr r7
    subi r3, r3, 0x8
    subi r4, r4, 0x8
    psq_lu f5, 0x8(r3), 0, 7
    subi r5, r5, 0x8
    psq_lu f6, 0x8(r4), 0, 7
    ps_sub f7, f6, f5
    ps_madds0 f8, f7, f1, f5
    psq_lu f6, 0x8(r4), 0, 7
L_8016EE10:
    psq_stu f8, 0x8(r5), 0, 7
    psq_lu f5, 0x8(r3), 0, 7
    ps_sub f7, f6, f5
    ps_madds0 f8, f7, f1, f5
    psq_lu f6, 0x8(r4), 0, 7
    bdnz L_8016EE10
    psq_stu f8, 0x8(r5), 0, 7
    addi r1, r1, 0x18
    blr
}
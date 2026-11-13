#include "types.h"

typedef struct S_auto_fn_800DABE8_text_0 {
    u8 * f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
    u8 pad_024[0x14];
    f32 f_038;
    u8 pad_03C[0x8];
    u16 f_044;
    u8 pad_046[0x1];
    u8 f_047;
    u8 pad_048[0xB];
    u8 f_053;
    u8 pad_054[0x1];
    u8 f_055;
    u8 f_056;
    u8 f_057;
    u8 pad_058[0x14];
    f32 f_06C;
    u8 f_070;
    u8 pad_071[0x8];
    u8 f_079;
    u8 pad_07A[0x75];
    u8 f_0EF;
} S_auto_fn_800DABE8_text_0;
extern void fn_800DC5B8();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern void fn_800C93A0();
extern void fn_800D6B68();
extern void fn_800D6CA0();
extern void fn_800D9760();
extern void fn_800DC318();
extern void fn_8018898C();
extern void fn_801EF254();
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f32 lbl_80389520;
extern const f32 lbl_80389524;
extern const f32 lbl_80389528;
extern const f32 lbl_8038952C;
extern const f32 lbl_80389530;
extern const f64 lbl_80389508;
extern const f64 lbl_80389510;
extern const f64 lbl_80389518;
extern f32 lbl_803861C0;
extern s32 lbl_803861C4;
extern s32 lbl_803861D8;
extern s32 lbl_803861DC;
extern s32 lbl_803861E0;
extern u32 *lbl_803861E4;
extern s32 lbl_80386AF0;
extern u8 lbl_802D2700[];
extern u8 lbl_802FA0B0[];
extern u8 lbl_802FA2B0[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [-0x2c8, -0x2c4, -0x2b8, -0x2b4, -0x2a8, -0x2a4, -0x298, -0x294, -0x288, -0x284, -0x278, -0x274, -0x268, -0x264, -0x258, -0x254, -0x248, -0x244, -0x238, -0x234, -0x228, -0x224, -0x218, -0x214, -0x208, -0x204, -0x1f8, -0x1f4, -0x1e8, -0x1e4, -0x1d8, -0x1d4, -0x1c8, -0x1c4, -0x1b8, -0x1b4, 0xcec, 0xcf0, 0xcf4, 0xcf8, 0xcfc, 0xd00, 0xd04, 0xd08, 0xd0c, 0xd10, 0xd14, 0xd18, 0xd1c, 0xd20, 0xd24, 0xd28, 0xd2c, 0xd30, 0xd34, 0xd40, 0xd44, 0xd50, 0xd54, 0xd60, 0xd64, 0xd70, 0xd74, 0xd80, 0xd84, 0xd90, 0xd94, 0xda0, 0xda4, 0xdb0, 0xdb4, 0xdc0, 0xdc4, 0xdd0, 0xdd4, 0xde0, 0xde4, 0xdf0, 0xdf4, 0xe00, 0xe04, 0xe10, 0xe14, 0xe20, 0xe24, 0xe30, 0xe34, 0xe40, 0xe44], gap at: -0x2c0. */
void fn_800DABE8(u8 *arg0) {
    u8 sp_frame[0xCA0] __attribute__((aligned(4)));
    #define unksp8 (*(f32 *)(sp_frame - 0x178))
    #define unkspC (*(f32 *)(sp_frame - 0x174))
    #define unksp10 (*(f32 *)(sp_frame - 0x170))
    #define unksp14 (*(f32 *)(sp_frame - 0x16C))
    #define unksp18 (*(f32 *)(sp_frame - 0x168))
    #define unksp1C (*(f32 *)(sp_frame - 0x164))
    #define unksp20 (*(f32 *)(sp_frame - 0x160))
    #define unksp24 (*(f32 *)(sp_frame - 0x15C))
    #define unksp28 (*(f32 *)(sp_frame - 0x158))
    #define unksp2C (*(f32 *)(sp_frame - 0x154))
    #define unksp30 (*(f32 *)(sp_frame - 0x150))
    #define unksp32 (*(f32 *)(sp_frame - 0x14E))
    #define unksp34 (*(u16 *)(sp_frame - 0x14C))
    #define unksp38 (*(u8 *)(sp_frame - 0x148))
    #define unksp39 (*(u8 *)(sp_frame - 0x147))
    #define unksp3A (*(u8 *)(sp_frame - 0x146))
    #define unksp3B (*(u8 *)(sp_frame - 0x145))
    #define unksp3C (*(f32 *)(sp_frame - 0x144))
    #define unksp3D (*(u8 *)(sp_frame - 0x143))
    #define unksp3E (*(u8 *)(sp_frame - 0x142))
    #define unksp3F (*(u8 *)(sp_frame - 0x141))
    #define unksp40 (*(f32 *)(sp_frame - 0x140))
    #define unksp44 (*(f32 *)(sp_frame - 0x13C))
    #define unksp48 (*(f32 *)(sp_frame - 0x138))
    #define unksp4C (*(f32 *)(sp_frame - 0x134))
    #define unksp50 (*(f32 *)(sp_frame - 0x130))
    #define unksp54 (*(f32 *)(sp_frame - 0x12C))
    #define unksp58 (*(f32 *)(sp_frame - 0x128))
    #define unksp5C (*(s32 *)(sp_frame - 0x124))
    #define unksp60 (*(s32 *)(sp_frame - 0x120))
    #define unksp64 (*(f32 *)(sp_frame - 0x11C))
    #define unksp68 (*(f32 *)(sp_frame - 0x118))
    #define unksp6C (*(f32 *)(sp_frame - 0x114))
    #define unksp70 (*(f32 *)(sp_frame - 0x110))
    #define unksp74 (*(f32 *)(sp_frame - 0x10C))
    #define unksp78 (*(f32 *)(sp_frame - 0x108))
    #define unksp7C (*(f32 *)(sp_frame - 0x104))
    #define unksp80 (*(f32 *)(sp_frame - 0x100))
    #define unksp84 (*(f32 *)(sp_frame - 0xFC))
    #define unksp88 (*(f32 *)(sp_frame - 0xF8))
    #define unksp8C (*(f32 *)(sp_frame - 0xF4))
    #define unksp90 (*(f32 *)(sp_frame - 0xF0))
    #define unksp94 (*(f32 *)(sp_frame - 0xEC))
    #define unksp98 (*(f32 *)(sp_frame - 0xE8))
    #define unksp9C (*(f32 *)(sp_frame - 0xE4))
    #define unkspA0 (*(f32 *)(sp_frame - 0xE0))
    #define unkspA4 (*(f32 *)(sp_frame - 0xDC))
    #define unkspA8 (*(f32 *)(sp_frame - 0xD8))
    #define unkspAC (*(s32 *)(sp_frame - 0xD4))
    #define unkspB0 (*(s32 *)(sp_frame - 0xD0))
    #define unkspB4 (*(f32 *)(sp_frame - 0xCC))
    #define unkspB8 (*(f32 *)(sp_frame - 0xC8))
    #define unkspBC (*(f32 *)(sp_frame - 0xC4))
    #define unkspC0 (*(f32 *)(sp_frame - 0xC0))
    #define unkspC4 (*(s32 *)(sp_frame - 0xBC))
    #define unkspC8 (*(s32 *)(sp_frame - 0xB8))
    #define unkspCC (*(s32 *)(sp_frame - 0xB4))
    #define unkspD0 (*(f32 *)(sp_frame - 0xB0))
    #define unkspD4 (*(f32 *)(sp_frame - 0xAC))
    #define unkspD8 (*(f32 *)(sp_frame - 0xA8))
    #define unkspDC (*(f32 *)(sp_frame - 0xA4))
    #define unkspE0 (*(f32 *)(sp_frame - 0xA0))
    #define unkspE4 (*(f32 *)(sp_frame - 0x9C))
    #define unkspE8 (*(f32 *)(sp_frame - 0x98))
    #define unkspEC (*(f32 *)(sp_frame - 0x94))
    #define unkspF0 (*(f32 *)(sp_frame - 0x90))
    #define unkspF4 (*(f32 *)(sp_frame - 0x8C))
    #define unkspF8 (*(f32 *)(sp_frame - 0x88))
    #define unkspFC (*(f32 *)(sp_frame - 0x84))
    #define unksp100 (*(f32 *)(sp_frame - 0x80))
    #define unksp104 (*(f32 *)(sp_frame - 0x7C))
    #define unksp108 (*(f32 *)(sp_frame - 0x78))
    #define unksp10C (*(f32 *)(sp_frame - 0x74))
    #define unksp110 (*(f32 *)(sp_frame - 0x70))
    #define unksp114 (*(f32 *)(sp_frame - 0x6C))
    #define unksp118 (*(f32 *)(sp_frame - 0x68))
    #define unksp11C (*(f32 *)(sp_frame - 0x64))
    #define unksp120 (*(f32 *)(sp_frame - 0x60))
    #define unksp124 (*(f32 *)(sp_frame - 0x5C))
    #define unksp128 (*(f32 *)(sp_frame - 0x58))
    #define unksp12C (*(s32 *)(sp_frame - 0x54))
    #define unksp130 (*(f32 *)(sp_frame - 0x50))
    #define unksp134 (*(f32 *)(sp_frame - 0x4C))
    #define unksp138 (*(f32 *)(sp_frame - 0x48))
    #define unksp13C (*(f32 *)(sp_frame - 0x44))
    #define unksp140 (*(f32 *)(sp_frame - 0x40))
    #define unksp144 (*(f32 *)(sp_frame - 0x3C))
    #define unksp148 (*(f32 *)(sp_frame - 0x38))
    #define unksp14C (*(f32 *)(sp_frame - 0x34))
    #define unksp150 (*(f32 *)(sp_frame - 0x30))
    #define unksp154 (*(f32 *)(sp_frame - 0x2C))
    #define unksp158 (*(f32 *)(sp_frame - 0x28))
    #define unksp15C (*(f32 *)(sp_frame - 0x24))
    #define unksp160 (*(f32 *)(sp_frame - 0x20))
    #define unksp164 (*(f32 *)(sp_frame - 0x1C))
    #define unksp168 (*(f32 *)(sp_frame - 0x18))
    #define unksp16C (*(f32 *)(sp_frame - 0x14))
    #define unksp170 (*(f32 *)(sp_frame - 0x10))
    #define unksp174 (*(f32 *)(sp_frame - 0xC))
    #define unksp178 (*(f32 *)(sp_frame - 0x8))
    #define unksp17C (*(f32 *)(sp_frame - 0x4))
    #define unksp180 (*(f32 *)(sp_frame + 0x0))
    #define unksp184 (*(f32 *)(sp_frame + 0x4))
    #define unksp188 (*(f32 *)(sp_frame + 0x8))
    #define unksp18C (*(f32 *)(sp_frame + 0xC))
    #define unksp190 (*(f32 *)(sp_frame + 0x10))
    #define unksp194 (*(f32 *)(sp_frame + 0x14))
    #define unksp198 (*(f32 *)(sp_frame + 0x18))
    #define unksp19C (*(f32 *)(sp_frame + 0x1C))
    #define unksp1A0 (*(f32 *)(sp_frame + 0x20))
    #define unksp1A4 (*(f32 *)(sp_frame + 0x24))
    #define unksp1A8 (*(f32 *)(sp_frame + 0x28))
    #define unksp1AC (*(f32 *)(sp_frame + 0x2C))
    #define unksp1B0 (*(f32 *)(sp_frame + 0x30))
    #define unksp1B4 (*(s32 *)(sp_frame + 0x34))
    #define unksp208 (*(s32 *)(sp_frame + 0x88))
    #define unksp25C (*(f32 *)(sp_frame + 0xDC))
    #define unksp330 (*(f32 *)(sp_frame + 0x1B0))
    #define unksp334 (*(f32 *)(sp_frame + 0x1B4))
    #define unksp338 (*(f32 *)(sp_frame + 0x1B8))
    #define unksp42C (*(s32 *)(sp_frame + 0x2AC))
    #define unksp51C (*(s32 *)(sp_frame + 0x39C))
    #define unksp520 (*(s32 *)(sp_frame + 0x3A0))
    #define unksp524 (*(s32 *)(sp_frame + 0x3A4))
    #define unksp528 (*(f32 *)(sp_frame + 0x3A8))
    #define unksp52C (*(f32 *)(sp_frame + 0x3AC))
    #define unksp530 (*(f32 *)(sp_frame + 0x3B0))
    #define unksp534 (*(f32 *)(sp_frame + 0x3B4))
    #define unksp538 (*(f32 *)(sp_frame + 0x3B8))
    #define unksp53C (*(f32 *)(sp_frame + 0x3BC))
    #define unksp7A4 (*(s32 *)(sp_frame + 0x624))
    #define unkspA14 (*(s32 *)(sp_frame + 0x894))
    #define unkspA18 (*(s32 *)(sp_frame + 0x898))
    #define unkspA1C (*(s32 *)(sp_frame + 0x89C))
    #define unkspA20 (*(f32 *)(sp_frame + 0x8A0))
    #define unkspA24 (*(f32 *)(sp_frame + 0x8A4))
    #define unkspA28 (*(f32 *)(sp_frame + 0x8A8))
    #define unkspA2C (*(f32 *)(sp_frame + 0x8AC))
    #define unkspA30 (*(f32 *)(sp_frame + 0x8B0))
    #define unkspA34 (*(f32 *)(sp_frame + 0x8B4))
    #define unkspCC8 (*(f32 *)(sp_frame + 0xB48))
    #define unkspCCC (*(s32 *)(sp_frame + 0xB4C))
    #define unkspCD0 (*(f32 *)(sp_frame + 0xB50))
    #define unkspCD8 (*(f32 *)(sp_frame + 0xB58))
    M2C_UNK *var_r15;
    M2C_UNK *var_r19_2;
    M2C_UNK *var_r20;
    M2C_UNK *var_r26;
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6_4;
    M2C_UNK *var_r6_7;
    u8 *temp_r5;
    f32 *var_r17;
    f32 *var_r18;
    f32 *var_r27;
    f32 *var_r4_4;
    f32 *var_r4_8;
    f32 *var_r5;
    f32 *var_r5_3;
    f32 *var_r5_5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 temp_f15;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f16_3;
    f32 temp_f16_4;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f17_3;
    f32 temp_f17_4;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f18_3;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f20;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f23_5;
    f32 temp_f23_6;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 var_f18;
    f32 var_f1;
    f32 var_f22;
    f32 var_f24;
    f32 var_f25;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f3;
    f32 var_f4_2;
    f32 var_f5;
    f32 var_f6;
    f32 var_f6_2;
    f32 var_f7;
    f32 var_f7_2;
    f32 var_f8;
    f32 var_f8_2;
    f64 var_f0;
    f64 var_f1_2;
    f64 var_f4;
    s32 temp_r0_6;
    s32 temp_r0_8;
    s32 temp_r15;
    s32 temp_r20;
    s32 temp_r22;
    s32 temp_r28;
    s32 temp_r3_3;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r6_4;
    s32 temp_r7_2;
    s32 var_ctr;
    s32 var_ctr_12;
    s32 var_ctr_2;
    s32 var_ctr_6;
    s32 var_ctr_8;
    s32 var_r0_5;
    s32 var_r16;
    s32 var_r19;
    s32 var_r21;
    s32 var_r24;
    s32 var_r30;
    u32 *var_r3_4;
    u32 *var_r5_4;
    s32 var_r5_6;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_5;
    u32 *var_r7;
    s8 *temp_r6_10;
    s8 *temp_r6_11;
    s8 *temp_r6_12;
    s8 *temp_r6_13;
    s8 *temp_r6_14;
    s8 *temp_r6_15;
    s8 *temp_r6_5;
    s8 *temp_r6_6;
    s8 *temp_r6_7;
    s8 *temp_r6_8;
    s8 *temp_r6_9;
    s8 *temp_r7_3;
    s8 *temp_r7_4;
    s8 *temp_r8_2;
    s8 temp_r0_9;
    s8 temp_r3;
    u8 *var_r4_7;
    u16 temp_r6_3;
    u32 temp_r0_10;
    u32 temp_r0_7;
    u32 var_ctr_10;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_7;
    u32 var_ctr_9;
    void *var_r0_2;
    u32 var_r4_6;
    u32 var_r5_2;
    u32 var_r6_6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r25;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r7;
    u8 var_ctr_11;
    u8 var_ctr_5;
    u8 var_r0;
    u8 var_r0_4;
    u8 var_r3_3;
    u8 var_r3_5;
    u8 var_r4_5;
    void **var_r4_2;
    void **var_r4_3;
    void *temp_r4_4;
    void *temp_r8;
    void *var_r0_3;
    void *var_r3_2;
    void *var_r6_3;
    void *var_r7_2;

    var_f18 = lbl_803894F0;
    temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    if ((temp_f0 > var_f18) != 0) {
        temp_f1 = (*(f32 *)arg0);
        if (temp_f1 == temp_f0) {
            var_f18 = lbl_803894F4;
        } else {
            var_f18 = temp_f1 / temp_f0;
        }
    }
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) == 0) {
        var_r30 = 2;
    } else if (M2C_FIELD(arg0, u8 *, 4) & 4) {
        var_r30 = *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 9)) + 2;
    } else {
        var_r30 = *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 9)) + 1;
    }
    if (1 < var_r30) {
        temp_r8 = M2C_FIELD(lbl_803861E0, void **, 0x64);
        temp_r7 = M2C_FIELD(temp_r8, u8 *, 0x34);
        if (temp_r7 > 1U) {
            var_f4 = lbl_80389510;
            temp_f6 = M2C_FIELD(temp_r8, f32 *, 0x24);
            var_f8 = temp_f6;
            temp_r6 = M2C_FIELD(temp_r8, u8 *, 0x35);
            var_f5 = M2C_FIELD(temp_r8, f32 *, 0x20);
            temp_f0_2 = (f32) M2C_FIELD(lbl_803861D8, u8 *, 0x1AA) + (((*(f32 *)arg0) * (f32) M2C_FIELD(lbl_803861E0, u8 *, 0x84)) + (f32) M2C_FIELD(arg0, u8 *, 6));
  var_f6 = var_f5 * (f32) (((s32) temp_f0_2 % temp_r7) % temp_r6);
             var_f7 = temp_f6 * (f32) ((s32) ((s32) temp_f0_2 % temp_r7) / (s32) temp_r6);
        } else {
            var_f7 = lbl_803894F0;
            var_f4 = (f64) (f32) M2C_FIELD(lbl_803861E0, u8 *, 0x86);
            var_f6 = var_f7;
            var_f5 = ((f32) var_f4 * ((M2C_FIELD(temp_r8, f32 *, 0x20) * (f32) M2C_FIELD(temp_r8, u8 *, 0x31)) / lbl_80389528)) / lbl_80389528;
            var_f8 = ((f32) M2C_FIELD(lbl_803861E0, u8 *, 0x87) * ((M2C_FIELD(temp_r8, f32 *, 0x24) * (f32) M2C_FIELD(temp_r8, u8 *, 0x33)) / lbl_80389528)) / lbl_80389528;
        }
        temp_f19 = (f32) var_f5;
        temp_f3 = M2C_FIELD(lbl_803861E0, f32 *, 0x80);
        temp_f20 = (f32) var_f8;
        temp_f15 = (var_f5 * lbl_8038952C) + var_f6;
        temp_f16 = (var_f8 * lbl_8038952C) + var_f7;
        if (lbl_803894F0 == temp_f3) {
            var_f2 = M2C_FIELD(lbl_803861E0, f32 *, 0xAC);
        } else {
            if (var_f18 == temp_f3) {
                temp_f2 = M2C_FIELD(lbl_803861E0, f32 *, 0xAC);
                var_f2 = ((var_f18 / temp_f3) * (M2C_FIELD(lbl_803861E0, f32 *, 0xB0) - temp_f2)) + temp_f2;
            } else {
                var_f4 = (f64) M2C_FIELD(lbl_803861E0, f32 *, 0xB0);
                var_f2 = (((var_f18 - temp_f3) / (lbl_803894F4 - temp_f3)) * (M2C_FIELD(lbl_803861E0, f32 *, 0xB4) - (f32) var_f4)) + (f32) var_f4;
            }
        }
        temp_f1_2 = lbl_80389520 * var_f2;
        unksp30 = 0;
        unksp32 = 0;
        unksp34 = (s16) (temp_f1_2 / lbl_80389524);
        fn_800139B8((void *)(sp_frame + 0x4), (void *)(sp_frame - 0x150), 4, 0, temp_f1_2, (f32) var_f4);
        temp_f23 = lbl_80389530 * unksp190;
        temp_f2_2 = lbl_80389530 * unksp194;
        temp_f10 = lbl_80389530 * unksp198;
        temp_f5 = lbl_803894F0 * unksp19C;
        temp_f8 = lbl_803894F0 * unksp1A0;
        temp_f12 = lbl_803894F0 * unksp1A4;
        temp_f1_3 = unksp1A8 + (temp_f5 + ((lbl_80389530 * unksp184) + temp_f23));
        temp_f0_3 = unksp1AC + (temp_f8 + ((lbl_80389530 * unksp188) + temp_f2_2));
        unksp10C = temp_f1_3;
        temp_f24 = unksp1B0 + (temp_f12 + ((lbl_80389530 * unksp18C) + temp_f10));
        unksp110 = temp_f0_3;
        unksp114 = temp_f24;
        temp_f23_2 = unksp1A8 + (temp_f5 + ((lbl_8038952C * unksp184) + temp_f23));
        temp_f14 = unksp1AC + (temp_f8 + ((lbl_8038952C * unksp188) + temp_f2_2));
        temp_f10_2 = unksp1B0 + (temp_f12 + ((lbl_8038952C * unksp18C) + temp_f10));
        unkspF4 = temp_f23_2;
        unkspF8 = temp_f14;
        temp_f25 = (f32) temp_f1_3 * temp_f19;
        temp_f26 = (f32) temp_f0_3 * temp_f20;
        unkspFC = temp_f10_2;
        temp_f24_2 = (f32) temp_f24 * lbl_803894F0;
        unksp118 = temp_f25;
        unksp11C = temp_f26;
        unksp120 = temp_f24_2;
        temp_f24_3 = (f32) temp_f23_2 * temp_f19;
        temp_f23_3 = (f32) temp_f14 * temp_f20;
        temp_f2_3 = (f32) temp_f10_2 * lbl_803894F0;
        temp_f27 = (f32) temp_f25 + temp_f15;
        unksp100 = temp_f24_3;
        temp_f26_2 = (f32) temp_f26 + temp_f16;
        temp_f14_2 = (f32) temp_f24_2 + lbl_803894F0;
        unksp104 = temp_f23_3;
        unksp108 = temp_f2_3;
        temp_f1_4 = (f32) temp_f24_3;
        temp_f8_2 = unksp1A8 + (temp_f5 + ((lbl_803894F0 * unksp184) + (lbl_803894F4 * unksp190)));
        temp_f6_2 = unksp1AC + (temp_f8 + ((lbl_803894F0 * unksp188) + (lbl_803894F4 * unksp194)));
        temp_f7 = (f32) temp_f2_3;
        temp_f4 = (f32) temp_f8_2;
        unkspE8 = temp_f8_2;
        temp_f2_4 = (f32) temp_f6_2;
        temp_f5_2 = unksp1B0 + (temp_f12 + ((lbl_803894F0 * unksp18C) + (lbl_803894F4 * unksp198)));
        unkspEC = temp_f6_2;
        temp_f17 = temp_f7 + lbl_803894F0;
        unkspF0 = temp_f5_2;
        var_f29 = temp_f4 * temp_f19;
        var_f28 = temp_f2_4 * temp_f20;
        fn_801EF254((s32) (void *)(sp_frame + 0x8A0), (s32) &fn_800DC5B8, 0, 0xC, 0x35, temp_f1_4, temp_f2_4, lbl_803894F0, temp_f4, temp_f5_2, temp_f6_2, temp_f7);
        var_r29 = (void *)(sp_frame + 0x8A0);
        var_r16 = 0;
        var_r15 = var_r29;
loop_21:
        if (var_r16 < var_r30) {
            fn_800DC318((s32) (void *)(sp_frame - 0xA4));
            var_r16 += 1;
            M2C_FIELD(var_r15, f32 *, 0) = unkspDC;
            M2C_FIELD(var_r15, f32 *, 4) = unkspE0;
            M2C_FIELD(var_r15, f32 *, 8) = unkspE4;
            var_r15 = (void *)((u8 *)var_r15 + 0xC);
            goto loop_21;
        }
        temp_r15 = var_r30 * 0xC;
        *(f32 *)(sp_frame + 0xA20 + (temp_r15)) = *(f32 *)(sp_frame + 0xA14 + (temp_r15));
        *(f32 *)(sp_frame + 0xA24 + (temp_r15)) = *(f32 *)(sp_frame + 0xA18 + (temp_r15));
        *(f32 *)(sp_frame + 0xA28 + (temp_r15)) = *(f32 *)(sp_frame + 0xA1C + (temp_r15));
        fn_801EF254((s32) (void *)(sp_frame + 0x624), (s32) &fn_800DC5B8, 0, 0xC, 0x35);
        temp_f4_2 = unkspA2C - unkspA20;
        temp_f2_5 = unkspA30 - unkspA24;
        unkspD0 = temp_f4_2;
        var_f22 = lbl_803894F0;
        unkspD4 = temp_f2_5;
        unkspD8 = unkspA34 - unkspA28;
        unksp148 = unkspD0;
        unksp14C = unkspD4;
        unksp150 = unkspD8;
        fn_801EF254((s32) (void *)(sp_frame + 0x3A8), (s32) &fn_800DC5B8, 0, 0xC, 0x35, unkspA34, temp_f2_5, unkspA30, temp_f4_2);
        var_r26 = (void *)(sp_frame + 0x3A8);
        var_r27 = (void *)(sp_frame + 0xDC);
        var_r3 = var_r29;
        var_r6 = 0;
        var_r4 = var_r26;
        var_r5 = var_r27;
        var_ctr = var_r30;
        if (var_r30 > 0) {
            do {
                temp_f5_3 = M2C_FIELD(var_r3, f32 *, 0xC) - M2C_FIELD(var_r3, f32 *, 0);
                temp_f4_3 = M2C_FIELD(var_r3, f32 *, 0x10) - M2C_FIELD(var_r3, f32 *, 4);
                temp_f6_3 = unksp148;
                temp_f7_2 = unksp14C;
                temp_f3_2 = M2C_FIELD(var_r3, f32 *, 0x14) - M2C_FIELD(var_r3, f32 *, 8);
                temp_f8_3 = unksp150;
                temp_f2_6 = temp_f6_3 + (f32) temp_f5_3;
                unksp148 = temp_f5_3;
                M2C_FIELD(var_r4, f32 *, 0) = temp_f2_6;
                temp_f0_4 = temp_f8_3 + (f32) temp_f3_2;
                M2C_FIELD(var_r4, f32 *, 4) = (f32) (temp_f7_2 + (f32) temp_f4_3);
                unksp14C = temp_f4_3;
                unksp150 = temp_f3_2;
                M2C_FIELD(var_r4, f32 *, 8) = temp_f0_4;
                if (var_r6) {
                    var_f2_2 = lbl_803894F0;
                    temp_f1_5 = (temp_f8_3 * temp_f8_3) + ((temp_f6_3 * temp_f6_3) + (temp_f7_2 * temp_f7_2));
                    if (temp_f1_5 != var_f2_2) {
                        if (var_f2_2 == temp_f1_5) {
                            var_f0 = lbl_80389518;
                        } else {
                            var_f0 = (f64) temp_f1_5 * __frsqrte(temp_f1_5);
                        }
                        var_f2_2 = (f32) var_f0;
                    }
                    var_f22 += var_f2_2;
                }
                *var_r5 = var_f22;
                var_r3 = (void *)((u8 *)var_r3 + 0xC);
                var_r4 = (void *)((u8 *)var_r4 + 0xC);
                var_r5 = (void *)((u8 *)var_r5 + 4);
                var_r6 += 1;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        *(f32 *)(sp_frame + 0x528 + (temp_r15)) = *(f32 *)(sp_frame + 0x51C + (temp_r15));
        *(f32 *)(sp_frame + 0x52C + (temp_r15)) = *(f32 *)(sp_frame + 0x520 + (temp_r15));
        *(f32 *)(sp_frame + 0x530 + (temp_r15)) = *(f32 *)(sp_frame + 0x524 + (temp_r15));
        if (lbl_803894F0 != var_f22) {
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x20) {
                var_f29 = (f32) ((f64) var_f29 / (f64) var_f22);
                var_f28 = (f32) ((f64) var_f28 / (f64) var_f22);
            }
            var_r0 = 0;
            if ((unksp528 == M2C_FIELD(lbl_802D2700, f32 *, 0)) && (unksp52C == M2C_FIELD(lbl_802D2700, f32 *, 4)) && (unksp530 == M2C_FIELD(lbl_802D2700, f32 *, 8))) {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                unksp528 = unksp534;
                unksp52C = unksp538;
                unksp530 = unksp53C;
            }
            fn_800D9760((s32) (void *)(sp_frame - 0xBC), lbl_803861E0 + 0x88, var_f18, M2C_FIELD(lbl_803861E0, f32 *, 0x80));
            temp_r6_2 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
            unksp13C = unkspC4;
            unksp140 = unkspC8;
            unksp144 = unkspCC;
            if (temp_r6_2 != 0) {
                var_f1 = *(arg0 + temp_r6_2);
            } else {
                var_f1 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
            }
            temp_f3_3 = var_f1 * lbl_8038952C;
            temp_f2_7 = (f32) ((f64) unksp13C * (f64) temp_f3_3);
            temp_f1_6 = (f32) ((f64) unksp140 * (f64) temp_f3_3);
            unksp13C = temp_f2_7;
            unksp140 = temp_f1_6;
            unksp144 = (f32) ((f64) unksp144 * (f64) temp_f3_3);
            if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 8) {
                fn_800D6CA0(lbl_803861DC, lbl_803861D8, unkspC4, (s32) temp_r6_2, temp_f1_6, temp_f2_7);
            }
            temp_r25 = M2C_FIELD(lbl_803861E0, u8 *, 0x79);
            var_r17 = (void *)(sp_frame + 0x34);
            var_r18 = (void *)(sp_frame + 0x88);
            temp_r20 = 0x10000 / (s32) temp_r25;
            var_r19 = 0;
            var_r21 = 0;
loop_47:
            if (var_r21 < (s32) temp_r25) {
                *var_r17 = unksp13C * fn_8015EFD0(var_r19);
                temp_f0_5 = unksp140 * fn_8015F068((u32) var_r19);
                var_r19 += temp_r20;
                var_r17 = (void *)((u8 *)var_r17 + 4);
                var_r21 += 1;
                *var_r18 = temp_f0_5;
                var_r18 = (void *)((u8 *)var_r18 + 4);
                goto loop_47;
            }
            temp_r5 = (u8 *)(arg0 + 8);
            temp_r0 = M2C_FIELD(*(void **)(arg0 + 8), u8 *, 4);
            unksp130 = lbl_803894F0;
            unksp134 = lbl_803894F4;
            unksp138 = lbl_803894F0;
            if (temp_r0 != 0) {
                var_r0_2 = *(void **)(temp_r5 + temp_r0);
            } else {
                var_r0_2 = NULL;
            }
            if (var_r0_2 != NULL) {
                temp_r0_2 = M2C_FIELD(*(void **)(arg0 + 8), u8 *, 4);
                if (temp_r0_2 != 0) {
                    var_r4_2 = *(void **)(temp_r5 + temp_r0_2);
                } else {
                    var_r4_2 = NULL;
                }
                temp_r0_3 = M2C_FIELD(var_r4_2[0], u8 *, 7);
                if (temp_r0_3 != 0) {
                    var_r0_3 = (void *)((u8 *)var_r4_2 + temp_r0_3);
                } else {
                    var_r0_3 = NULL;
                }
                if (var_r0_3 != NULL) {
                    temp_r0_4 = M2C_FIELD(*(void **)(arg0 + 8), u8 *, 4);
                    if (temp_r0_4 != 0) {
                        var_r4_3 = *(void **)(temp_r5 + temp_r0_4);
                    } else {
                        var_r4_3 = NULL;
                    }
                    temp_r0_5 = M2C_FIELD(var_r4_3[0], u8 *, 7);
                    if (temp_r0_5 != 0) {
                        var_r3_2 = (void *)((u8 *)var_r4_3 + temp_r0_5);
                    } else {
                        var_r3_2 = NULL;
                    }
                    unksp40 = (unksp138 * M2C_FIELD(var_r3_2, f32 *, 0x18)) + ((unksp130 * M2C_FIELD(var_r3_2, f32 *, 0)) + (unksp134 * M2C_FIELD(var_r3_2, f32 *, 0xC)));
                    unksp44 = (unksp138 * M2C_FIELD(var_r3_2, f32 *, 0x1C)) + ((unksp130 * M2C_FIELD(var_r3_2, f32 *, 4)) + (unksp134 * M2C_FIELD(var_r3_2, f32 *, 0x10)));
                    unksp48 = (unksp138 * M2C_FIELD(var_r3_2, f32 *, 0x20)) + ((unksp130 * M2C_FIELD(var_r3_2, f32 *, 8)) + (unksp134 * M2C_FIELD(var_r3_2, f32 *, 0x14)));
                    unkspB8 = unksp40;
                    unkspBC = unksp44;
                    unkspC0 = unksp48;
                    unksp130 = unkspB8;
                    unksp134 = unkspBC;
                    unksp138 = unkspC0;
                }
            }
            var_r0_4 = 0;
            temp_r4 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
            if ((temp_r4 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
                var_r0_4 = 1;
            }
            if (var_r0_4 != 0) {
                temp_r5_2 = temp_r4 + 1;
                var_r6_2 = *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8)) % temp_r5_2;
                if (temp_r5_2 <= 2) {
                    var_r6_3 = arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6_2 * 4));
                } else {
                    var_r5_2 = (u32) var_r6_2 / 11U;
                    var_r7 = lbl_803861E4;
                    if (var_r6_2 >= 0xB) {
                        temp_r4_2 = (u32) var_r6_2 / 88;
                        temp_r0_6 = var_r5_2 * -0xB;
                        var_ctr_2 = temp_r4_2;
                        if (temp_r4_2 != 0) {
                            do {
                                var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
var_r7 = *(u32 **)var_r7;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                            var_r5_2 &= 7;
                            if (var_r5_2 != 0) {
                                goto block_76;
                            }
                        } else {
block_76:
                            var_ctr_3 = var_r5_2;
                            do {
                                var_r7 = *(u32 **)var_r7;
                                var_ctr_3 -= 1;
                            } while (var_ctr_3 != 0);
                        }
                        var_r6_2 += temp_r0_6;
                    }
                    var_r6_3 = (u8 *)var_r7 + ((var_r6_2 * 4) + 0x9E);
                }
            } else {
                var_r6_3 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57);
            }
            unksp3C = M2C_FIELD(var_r6_3, u8 *, 0);
            unksp3D = M2C_FIELD(var_r6_3, u8 *, 1);
            unksp3E = M2C_FIELD(var_r6_3, u8 *, 2);
            unksp3F = M2C_FIELD(var_r6_3, u8 *, 3);
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
                var_f2_3 = lbl_803861C0 * (lbl_803894F4 - (unksp25C / var_f22));
            } else {
                var_f2_3 = lbl_803861C0;
            }
            temp_r3 = (s8) ((f32) unksp3F * var_f2_3);
            unksp3F = temp_r3;
            if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                unksp3C = (s8) ((s32) (unksp3C * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                unksp3D = (s8) ((s32) (unksp3D * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8);
                unksp3E = (s8) ((s32) (unksp3E * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8);
                unksp3F = (s8) ((s32) ((u8) temp_r3 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
            }
            fn_801EF254((s32) (void *)(sp_frame + 0x1B0), (s32) &fn_800DC5B8, 0, 0xC, 0x2A, (f32) lbl_80389510, var_f2_3);
            unkspA0 = unksp130;
            unkspA4 = unksp134;
            unkspA8 = unksp138;
            unkspAC = unksp528;
            unkspB0 = unksp52C;
            unkspB4 = unksp530;
            fn_800C93A0((s32) (void *)(sp_frame - 0x2C), (s32) (void *)(sp_frame - 0xD4), (s32) (void *)(sp_frame - 0xE0), unksp52C, unksp528, unksp138, unksp134);
            var_r4_4 = (void *)(sp_frame + 0x34);
            var_r5_3 = (void *)(sp_frame + 0x88);
            var_r3_3 = temp_r25;
            var_r6_4 = (void *)(sp_frame + 0x1B0);
            if ((s32) temp_r25 > 0) {
                temp_r0_7 = temp_r25 >> 1U;
                var_ctr_4 = temp_r0_7;
                if (temp_r0_7 != 0) {
                    do {
                        temp_f23_4 = M2C_FIELD(var_r5_3, f32 *, 0);
                        temp_f5_4 = M2C_FIELD(var_r4_4, f32 *, 0);
                        temp_f2_8 = (f32) temp_f23_4;
                        unksp98 = temp_f23_4;
                        temp_f23_5 = M2C_FIELD(var_r5_3, f32 *, 4);
                        temp_f3_4 = (f32) temp_f5_4;
                        unksp94 = temp_f5_4;
                        var_r5_3 = (void *)((u8 *)var_r5_3 + 8);
                        temp_f5_5 = M2C_FIELD(var_r4_4, f32 *, 4);
                        unksp9C = lbl_803894F0;
                        var_r4_4 = (void *)((u8 *)var_r4_4 + 8);
                        unksp98 = temp_f23_5;
                        temp_f2_9 = (f32) temp_f23_5;
                        unksp94 = temp_f5_5;
                        unksp9C = lbl_803894F0;
                        temp_f3_5 = (f32) temp_f5_5;
                        M2C_FIELD(var_r6_4, f32 *, 0) = (f32) (unksp178 + ((lbl_803894F0 * unksp16C) + ((temp_f3_4 * unksp154) + (temp_f2_8 * unksp160))));
                        M2C_FIELD(var_r6_4, f32 *, 4) = (f32) (unksp17C + ((lbl_803894F0 * unksp170) + ((temp_f3_4 * unksp158) + (temp_f2_8 * unksp164))));
                        M2C_FIELD(var_r6_4, f32 *, 8) = (f32) (unksp180 + ((lbl_803894F0 * unksp174) + ((temp_f3_4 * unksp15C) + (temp_f2_8 * unksp168))));
                        M2C_FIELD(var_r6_4, f32 *, 0xC) = (f32) (unksp178 + ((lbl_803894F0 * unksp16C) + ((temp_f3_5 * unksp154) + (temp_f2_9 * unksp160))));
                        M2C_FIELD(var_r6_4, f32 *, 0x10) = (f32) (unksp17C + ((lbl_803894F0 * unksp170) + ((temp_f3_5 * unksp158) + (temp_f2_9 * unksp164))));
                        M2C_FIELD(var_r6_4, f32 *, 0x14) = (f32) (unksp180 + ((lbl_803894F0 * unksp174) + ((temp_f3_5 * unksp15C) + (temp_f2_9 * unksp168))));
                        var_r6_4 = (void *)((u8 *)var_r6_4 + 0x18);
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                    var_r3_3 &= 1;
                    if (var_r3_3 != 0) {
                        goto block_90;
                    }
                } else {
block_90:
                    var_ctr_5 = var_r3_3;
                    do {
                        temp_f23_6 = *var_r5_3;
                        var_r5_3 = (void *)((u8 *)var_r5_3 + 4);
                        temp_f5_6 = *var_r4_4;
                        var_r4_4 = (void *)((u8 *)var_r4_4 + 4);
                        temp_f2_10 = (f32) temp_f23_6;
                        unksp98 = temp_f23_6;
                        temp_f3_6 = (f32) temp_f5_6;
                        unksp94 = temp_f5_6;
                        unksp9C = lbl_803894F0;
                        M2C_FIELD(var_r6_4, f32 *, 0) = (f32) (unksp178 + ((lbl_803894F0 * unksp16C) + ((temp_f3_6 * unksp154) + (temp_f2_10 * unksp160))));
                        M2C_FIELD(var_r6_4, f32 *, 4) = (f32) (unksp17C + ((lbl_803894F0 * unksp170) + ((temp_f3_6 * unksp158) + (temp_f2_10 * unksp164))));
                        M2C_FIELD(var_r6_4, f32 *, 8) = (f32) (unksp180 + ((lbl_803894F0 * unksp174) + ((temp_f3_6 * unksp15C) + (temp_f2_10 * unksp168))));
                        var_r6_4 = (void *)((u8 *)var_r6_4 + 0xC);
                        var_ctr_5 -= 1;
                    } while (var_ctr_5 != 0);
                }
            }
            temp_r28 = temp_r25 * 0xC;
            *(f32 *)(sp_frame + 0x330 + (temp_r28)) = unksp330;
            *(f32 *)(sp_frame + 0x334 + (temp_r28)) = unksp334;
            *(f32 *)(sp_frame + 0x338 + (temp_r28)) = unksp338;
            fn_8018898C((s32) lbl_802FA2B0, 0, (s32) (void *)(sp_frame + 0x1B8), (s32) (void *)(sp_frame + 0x1B4));
            var_f7_2 = temp_f1_4 + (temp_f15 - temp_f27);
            var_f6_2 = ((f32) temp_f23_3 + temp_f16) - temp_f26_2;
            var_f8_2 = unksp25C;
            temp_f5_7 = temp_f17 - temp_f14_2;
            temp_r22 = temp_r25 + 1;
            var_f4_2 = (f32) var_f6_2;
            temp_f31 = lbl_803894F0;
            var_r24 = 0;
            var_f25 = var_f29 * var_f8_2;
            unksp88 = (f32) var_f7_2 / (f32) temp_r25;
            var_f3 = var_f4_2 / (f32) temp_r25;
            unksp7C = var_f7_2;
            unksp124 = unksp88;
            unksp8C = var_f3;
            var_f24 = var_f28 * var_f8_2;
            unkspCD8 = lbl_80389510;
            unksp80 = var_f6_2;
            unksp128 = unksp8C;
            unksp84 = temp_f5_7;
            unksp90 = (f32) temp_f5_7 / (f32) temp_r25;
            unksp12C = unksp90;
loop_139:
            if (var_r24 < (s32) (var_r30 - 1)) {
                temp_f14_3 = var_f24;
                temp_f0_6 = M2C_FIELD(var_r27, f32 *, 4);
                temp_r3_2 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
                var_f24 = var_f28 * temp_f0_6;
                unkspCD0 = var_f25;
                var_f25 = var_f29 * temp_f0_6;
                unksp38 = unksp3C;
                var_r4_5 = 0;
                unksp39 = unksp3D;
                unksp3A = unksp3E;
                unksp3B = unksp3F;
                if ((temp_r3_2 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
                    var_r4_5 = 1;
                }
                if (var_r4_5 != 0) {
                    temp_r5_3 = temp_r3_2 + 1;
                    var_r6_5 = (var_r24 + 1 + *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8))) % temp_r5_3;
                    if (temp_r5_3 <= 2) {
                        var_r7_2 = arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6_5 * 4));
                    } else {
                        var_r4_6 = (u32) var_r6_5 / 11U;
                        var_r5_4 = lbl_803861E4;
                        if (var_r6_5 >= 0xB) {
                            temp_r3_3 = (u32) var_r6_5 / 88;
                            temp_r0_8 = var_r4_6 * -0xB;
                            var_ctr_6 = temp_r3_3;
                            if (temp_r3_3 != 0) {
                                do {
                                    var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
var_r5_4 = *(u32 **)var_r5_4;
                                    var_ctr_6 -= 1;
                                } while (var_ctr_6 != 0);
                                var_r4_6 &= 7;
                                if (var_r4_6 != 0) {
                                    goto block_103;
                                }
                            } else {
block_103:
                                var_ctr_7 = var_r4_6;
                                do {
                                    var_r5_4 = *(u32 **)var_r5_4;
                                    var_ctr_7 -= 1;
                                } while (var_ctr_7 != 0);
                            }
                            var_r6_5 += temp_r0_8;
                        }
                        var_r7_2 = (u8 *)var_r5_4 + ((var_r6_5 * 4) + 0x9E);
                    }
                } else {
                    var_r7_2 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57);
                }
                unksp3C = M2C_FIELD(var_r7_2, u8 *, 0);
                unksp3D = M2C_FIELD(var_r7_2, u8 *, 1);
                unksp3E = M2C_FIELD(var_r7_2, u8 *, 2);
                unksp3F = M2C_FIELD(var_r7_2, u8 *, 3);
                if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
                    var_f2_4 = lbl_803861C0 * (lbl_803894F4 - (M2C_FIELD(var_r27, f32 *, 4) / var_f22));
                } else {
                    var_f2_4 = lbl_803861C0;
                }
                unkspCC8 = 0x43300000;
                unkspCCC = (s32) unksp3F;
                var_f1_2 = unkspCC8;
                temp_r0_9 = (s8) ((f32) unksp3F * var_f2_4);
                unksp3F = temp_r0_9;
                if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                    unksp3C = (s8) ((s32) (unksp3C * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                    unksp3D = (s8) ((s32) (unksp3D * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8);
                    unksp3E = (s8) ((s32) (unksp3E * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8);
                    unksp3F = (s8) ((s32) ((u8) temp_r0_9 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
                }
                if (var_r24 & 1) {
                    var_r20 = (void *)(sp_frame + 0x2AC);
                    var_r19_2 = (void *)(sp_frame + 0x1B0);
                } else {
                    var_r20 = (void *)(sp_frame + 0x1B0);
                    var_r19_2 = (void *)(sp_frame + 0x2AC);
                }
                if (M2C_FIELD(lbl_803861D8, u8 *, 0x47) & 0x10) {
                    temp_r5_4 = M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1;
                    var_r0_5 = (var_r24 + *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8))) % temp_r5_4;
                    if (temp_r5_4 <= 2) {
                        var_r4_7 = arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x56) + 0x18 + (var_r0_5 * 2));
                    } else {
                        var_r6_6 = (u32) var_r0_5 / 11U;
                        var_r3_4 = lbl_803861E4;
                        if (var_r0_5 >= 0xB) {
                            temp_r5_5 = (u32) var_r0_5 / 88;
                            temp_r4_3 = var_r6_6 * -0xB;
                            var_ctr_8 = temp_r5_5;
                            if (temp_r5_5 != 0) {
                                do {
                                    var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
var_r3_4 = *(u32 **)var_r3_4;
                                    var_ctr_8 -= 1;
                                } while (var_ctr_8 != 0);
                                var_r6_6 &= 7;
                                if (var_r6_6 != 0) {
                                    goto block_123;
                                }
                            } else {
block_123:
                                var_ctr_9 = var_r6_6;
                                do {
                                    var_r3_4 = *(u32 **)var_r3_4;
                                    var_ctr_9 -= 1;
                                } while (var_ctr_9 != 0);
                            }
                            var_r0_5 += temp_r4_3;
                        }
                        var_r4_7 = (u8 *)var_r3_4 + ((var_r0_5 * 2) + 0x88);
                    }
                    temp_r6_3 = *var_r4_7;
                    var_f4_2 = lbl_803894F0;
                    temp_f1_7 = (f32) (f64) (s16) ((temp_r6_3 << 0xB) & 0xF800);
                    var_f3 = (f32) (f64) (s16) ((temp_r6_3 << 6) & 0xF800);
                    unksp70 = temp_f1_7;
                    unksp74 = var_f3;
                    temp_f2_11 = (f32) (f64) (s16) ((temp_r6_3 * 2) & 0xF800);
                    unksp78 = temp_f2_11;
                    temp_f0_7 = (temp_f2_11 * temp_f2_11) + ((temp_f1_7 * temp_f1_7) + (var_f3 * var_f3));
                    if (temp_f0_7 != var_f4_2) {
                        var_f4_2 = (f32) __frsqrte(temp_f0_7);
                    }
                    var_f2_4 = unksp70 * var_f4_2;
                    var_f1_2 = (f64) (unksp74 * var_f4_2);
                    unksp130 = var_f2_4;
                    unksp134 = (f32) var_f1_2;
                    unksp138 = unksp78 * var_f4_2;
                }
                temp_r7_2 = M2C_FIELD(var_r26, s32 *, 0xC);
                temp_r6_4 = M2C_FIELD(var_r26, s32 *, 0x10);
                unksp58 = unksp130;
                unksp5C = unksp134;
                unksp60 = unksp138;
                unksp64 = temp_r7_2;
                unksp68 = temp_r6_4;
                unksp6C = M2C_FIELD(var_r26, s32 *, 0x14);
                fn_800C93A0((s32) (void *)(sp_frame - 0x2C), (s32) (void *)(sp_frame - 0x11C), (s32) (void *)(sp_frame - 0x128), temp_r6_4, temp_r7_2, unksp138, unksp134, (f32) var_f1_2, var_f2_4, var_f3, var_f4_2, var_f6_2, var_f7_2, var_f8_2);
                var_r4_8 = (void *)(sp_frame + 0x34);
                var_r5_5 = (void *)(sp_frame + 0x88);
                var_r6_7 = var_r19_2;
                var_r3_5 = temp_r25;
                var_f8_2 = unksp174;
                var_f7_2 = unksp15C;
                var_f6_2 = unksp168;
                if ((s32) temp_r25 > 0) {
                    temp_r0_10 = temp_r25 >> 1U;
                    var_ctr_10 = temp_r0_10;
                    if (temp_r0_10 != 0) {
                        do {
                            temp_f4_4 = M2C_FIELD(var_r5_5, f32 *, 0);
                            temp_f18 = M2C_FIELD(var_r4_8, f32 *, 0);
                            temp_f17_2 = (f32) temp_f4_4;
                            unksp50 = temp_f4_4;
                            temp_f4_5 = M2C_FIELD(var_r5_5, f32 *, 4);
                            temp_f16_2 = (f32) temp_f18;
                            unksp4C = temp_f18;
                            var_r5_5 = (void *)((u8 *)var_r5_5 + 8);
                            temp_f18_2 = M2C_FIELD(var_r4_8, f32 *, 4);
                            unksp54 = temp_f31;
                            var_r4_8 = (void *)((u8 *)var_r4_8 + 8);
                            unksp50 = temp_f4_5;
                            temp_f17_3 = (f32) temp_f4_5;
                            unksp4C = temp_f18_2;
                            unksp54 = temp_f31;
                            temp_f16_3 = (f32) temp_f18_2;
                            M2C_FIELD(var_r6_7, f32 *, 0) = (f32) (unksp178 + ((temp_f31 * unksp16C) + ((temp_f16_2 * unksp154) + (temp_f17_2 * unksp160))));
                            M2C_FIELD(var_r6_7, f32 *, 4) = (f32) (unksp17C + ((temp_f31 * unksp170) + ((temp_f16_2 * unksp158) + (temp_f17_2 * unksp164))));
                            M2C_FIELD(var_r6_7, f32 *, 8) = (f32) (unksp180 + ((temp_f31 * var_f8_2) + ((temp_f16_2 * var_f7_2) + (temp_f17_2 * var_f6_2))));
                            M2C_FIELD(var_r6_7, f32 *, 0xC) = (f32) (unksp178 + ((temp_f31 * unksp16C) + ((temp_f16_3 * unksp154) + (temp_f17_3 * unksp160))));
                            M2C_FIELD(var_r6_7, f32 *, 0x10) = (f32) (unksp17C + ((temp_f31 * unksp170) + ((temp_f16_3 * unksp158) + (temp_f17_3 * unksp164))));
                            M2C_FIELD(var_r6_7, f32 *, 0x14) = (f32) (unksp180 + ((temp_f31 * var_f8_2) + ((temp_f16_3 * var_f7_2) + (temp_f17_3 * var_f6_2))));
                            var_r6_7 = (void *)((u8 *)var_r6_7 + 0x18);
                            var_ctr_10 -= 1;
                        } while (var_ctr_10 != 0);
                        var_r3_5 &= 1;
                        if (var_r3_5 != 0) {
                            goto block_134;
                        }
                    } else {
block_134:
                        var_ctr_11 = var_r3_5;
                        do {
                            temp_f4_6 = *var_r5_5;
                            var_r5_5 = (void *)((u8 *)var_r5_5 + 4);
                            temp_f18_3 = *var_r4_8;
                            var_r4_8 = (void *)((u8 *)var_r4_8 + 4);
                            temp_f17_4 = (f32) temp_f4_6;
                            unksp50 = temp_f4_6;
                            temp_f16_4 = (f32) temp_f18_3;
                            unksp4C = temp_f18_3;
                            unksp54 = temp_f31;
                            M2C_FIELD(var_r6_7, f32 *, 0) = (f32) (unksp178 + ((temp_f31 * unksp16C) + ((temp_f16_4 * unksp154) + (temp_f17_4 * unksp160))));
                            M2C_FIELD(var_r6_7, f32 *, 4) = (f32) (unksp17C + ((temp_f31 * unksp170) + ((temp_f16_4 * unksp158) + (temp_f17_4 * unksp164))));
                            M2C_FIELD(var_r6_7, f32 *, 8) = (f32) (unksp180 + ((temp_f31 * var_f8_2) + ((temp_f16_4 * var_f7_2) + (temp_f17_4 * var_f6_2))));
                            var_r6_7 = (void *)((u8 *)var_r6_7 + 0xC);
                            var_ctr_11 -= 1;
                        } while (var_ctr_11 != 0);
                    }
                }
                temp_r4_4 = var_r19_2 + temp_r28;
                M2C_FIELD(temp_r4_4, f32 *, 0) = (f32) M2C_FIELD(var_r19_2, f32 *, 0);
                var_r5_6 = 0;
                M2C_FIELD(temp_r4_4, f32 *, 4) = (f32) M2C_FIELD(var_r19_2, f32 *, 4);
                var_f3 = temp_f26_2 + var_f24;
                var_f4_2 = M2C_FIELD(var_r19_2, f32 *, 8);
                M2C_FIELD(temp_r4_4, f32 *, 8) = var_f4_2;
                temp_r8_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r8_2 + 1);
                *temp_r8_2 = 0x98;
                temp_r6_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_5 + 2);
                *(s16 *)temp_r6_5 = (s16) (temp_r22 * 2);
                var_ctr_12 = temp_r22;
                if (temp_r22 > 0) {
                    do {
                        temp_r7_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        unksp2C = M2C_FIELD(var_r29, f32 *, 0) + M2C_FIELD(var_r20, f32 *, 0);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_3 + 4);
                        *(u32 *)temp_r7_3 = *(u32 *)&(unksp2C);
                        unksp28 = M2C_FIELD(var_r29, f32 *, 4) + M2C_FIELD(var_r20, f32 *, 4);
                        temp_r6_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        unksp24 = M2C_FIELD(var_r29, f32 *, 8) + M2C_FIELD(var_r20, f32 *, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_6 + 4);
                        *(u32 *)temp_r6_6 = *(u32 *)&(unksp28);
                        temp_r6_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_7 + 4);
                        *(u32 *)temp_r6_7 = *(u32 *)&(unksp24);
                        temp_r6_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        temp_f9 = unksp124 * (f32) var_r5_6;
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_8 + 4);
                        *(u32 *)temp_r6_8 = unksp38;
                        unksp20 = temp_f27 + unkspCD0 + temp_f9;
                        temp_r6_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        temp_f10_3 = unksp128 * (f32) var_r5_6;
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_9 + 4);
                        *(u32 *)temp_r6_9 = *(u32 *)&(unksp20);
                        unksp1C = temp_f26_2 + temp_f14_3 + temp_f10_3;
                        temp_r6_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_10 + 4);
                        *(u32 *)temp_r6_10 = *(u32 *)&(unksp1C);
                        temp_r6_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        var_f8_2 = M2C_FIELD(var_r29, f32 *, 0x14);
                        var_f6_2 = M2C_FIELD(var_r29, f32 *, 0x10);
                        unksp18 = M2C_FIELD(var_r29, f32 *, 0xC) + M2C_FIELD(var_r19_2, f32 *, 0);
                        var_f7_2 = var_f8_2 + M2C_FIELD(var_r19_2, f32 *, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_11 + 4);
                        unksp14 = var_f6_2 + M2C_FIELD(var_r19_2, f32 *, 4);
                        *(u32 *)temp_r6_11 = *(u32 *)&(unksp18);
                        unksp10 = var_f7_2;
                        temp_r6_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_12 + 4);
                        *(u32 *)temp_r6_12 = *(u32 *)&(unksp14);
                        var_f4_2 = var_f3 + temp_f10_3;
                        temp_r6_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        var_r20 = (void *)((u8 *)var_r20 + 0xC);
                        unkspC = temp_f27 + var_f25 + temp_f9;
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_13 + 4);
                        var_r19_2 = (void *)((u8 *)var_r19_2 + 0xC);
                        var_r5_6 += 1;
                        *(u32 *)temp_r6_13 = *(u32 *)&(unksp10);
                        unksp8 = var_f4_2;
                        temp_r6_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_14 + 4);
                        *(u32 *)temp_r6_14 = *(u32 *)&(unksp3C);
                        temp_r6_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_15 + 4);
                        *(u32 *)temp_r6_15 = unkspC;
                        temp_r7_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_4 + 4);
                        *(u32 *)temp_r7_4 = *(u32 *)&(unksp8);
                        var_ctr_12 -= 1;
                    } while (var_ctr_12 != 0);
                }
                var_r27 = (void *)((u8 *)var_r27 + 4);
                var_r26 = (void *)((u8 *)var_r26 + 0xC);
                var_r29 = (void *)((u8 *)var_r29 + 0xC);
                var_r24 += 1;
                goto loop_139;
            }
            if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 8) {
                temp_f2_12 = -M2C_FIELD(lbl_802FA0B0, f32 *, 0x38);
                fn_800D6B68(lbl_803861DC, a = (s32) lbl_802FA0B0;   /* once, before the first call that uses it */, temp_f2_12 + (f32) (s8) M2C_FIELD(lbl_803861E0, u8 *, 0xEF), temp_f2_12);
            }
        }
    }
}

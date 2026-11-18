#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213CB0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802D28D8;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern void *lbl_80385B10;
extern s32 lbl_80385B14;
extern u32 lbl_80385DD0;
extern f32 lbl_803861B4;
extern f32 lbl_803861B8;
extern f32 lbl_803861C0;
extern M2C_UNK lbl_803861C4;
extern f32 lbl_803862C8;
extern const s32 lbl_80389468;
extern const f32 lbl_8038946C;
extern const f32 lbl_80389470;
extern const f32 lbl_80389474;
extern const f32 lbl_80389478;
extern const f32 lbl_8038947C;
extern const f32 lbl_80389480;

extern void *memcpy(...);
u32 fn_800D3FD4(u32 arg0) {
    f32 __m2c_bw1;
    u8 sp_frame[592] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(s32 *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(s32 *)(sp_frame + 0x78))
#define arg_sp9C (*(s32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(s32 *)(sp_frame + 0x80))
#define arg_spA4 (*(s32 *)(sp_frame + 0x84))
#define arg_spA8 (*(s32 *)(sp_frame + 0x88))
#define arg_spAC (*(s32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(s32 *)(sp_frame + 0x90))
#define arg_spB4 (*(s32 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(s32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(s32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(s32 *)(sp_frame + 0xA8))
#define arg_spCC (*(s32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(s32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(s32 *)(sp_frame + 0xB8))
#define arg_spDC (*(s32 *)(sp_frame + 0xBC))
#define arg_spE0 (*(s32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(s32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(s32 *)(sp_frame + 0xC8))
#define arg_spEC (*(s32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_spFC (*(s32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(s32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(s32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(s32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(s32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(s32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(f32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(f32 *)(sp_frame + 0x100))
#define arg_sp124 (*(f32 *)(sp_frame + 0x104))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp12C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp13C (*(f32 *)(sp_frame + 0x11C))
#define arg_sp140 (*(f32 *)(sp_frame + 0x120))
#define arg_sp144 (*(f32 *)(sp_frame + 0x124))
#define arg_sp148 (*(s32 *)(sp_frame + 0x128))
#define arg_sp14C (*(s32 *)(sp_frame + 0x12C))
#define arg_sp150 (*(s32 *)(sp_frame + 0x130))
#define arg_sp154 (*(s32 *)(sp_frame + 0x134))
#define arg_sp158 (*(s32 *)(sp_frame + 0x138))
#define arg_sp15C (*(s32 *)(sp_frame + 0x13C))
#define arg_sp160 (*(s32 *)(sp_frame + 0x140))
#define arg_sp164 (*(s32 *)(sp_frame + 0x144))
#define arg_sp168 (*(s32 *)(sp_frame + 0x148))
#define arg_sp16C (*(f32 *)(sp_frame + 0x14C))
#define arg_sp170 (*(f32 *)(sp_frame + 0x150))
#define arg_sp174 (*(f32 *)(sp_frame + 0x154))
#define arg_sp180 (*(f64 *)(sp_frame + 0x160))
#define arg_sp188 (*(f64 *)(sp_frame + 0x168))
#define arg_sp190 (*(f64 *)(sp_frame + 0x170))
#define arg_sp198 (*(f64 *)(sp_frame + 0x178))
#define arg_sp1A0 (*(f64 *)(sp_frame + 0x180))
#define arg_sp1A8 (*(f64 *)(sp_frame + 0x188))
#define arg_sp1B0 (*(f64 *)(sp_frame + 0x190))
#define arg_sp1B8 (*(f64 *)(sp_frame + 0x198))
#define arg_sp1C0 (*(s32 *)(sp_frame + 0x1A0))
#define arg_sp1C4 (*(s32 *)(sp_frame + 0x1A4))
#define arg_sp1C8 (*(s32 *)(sp_frame + 0x1A8))
#define arg_sp1CC (*(s32 *)(sp_frame + 0x1AC))
#define arg_sp1D0 (*(s32 *)(sp_frame + 0x1B0))
#define arg_sp1D4 (*(s32 *)(sp_frame + 0x1B4))
#define arg_sp1D8 (*(s32 *)(sp_frame + 0x1B8))
#define arg_sp1DC (*(s32 *)(sp_frame + 0x1BC))
#define arg_sp1E0 (*(s32 *)(sp_frame + 0x1C0))
#define arg_sp1E4 (*(s32 *)(sp_frame + 0x1C4))
#define arg_sp1E8 (*(u32 *)(sp_frame + 0x1C8))
#define arg_sp1EC (*(s32 *)(sp_frame + 0x1CC))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f2;
    s32 *var_r3_4;
    s32 var_r19;
    s32 var_r20;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r5_2;
    s8 var_r23;
    u16 temp_r0;
    u16 temp_r3_8;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_7;
    u32 temp_r18;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 var_r3;
    u8 temp_r0_2;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_8;
    u8 temp_r21;
    u8 temp_r3_2;
    u8 temp_r7;
    u8 var_r0;
    u8 var_r28;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 var_r4;
    void **temp_r3_9;
    u8 *temp_r15;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    u8 *temp_r6;
    u8 *var_r3_5;
    u8 *var_r4_2;
    u8 *var_r5;

    var_r3 = arg0;
    temp_r18 = var_r3;
    if (M2C_FIELD(var_r3, f32 *, 0x50) < lbl_8038946C) {
        goto block_104;
    }
    temp_r0 = M2C_FIELD(temp_r18, u16 *, 0x4A);
    var_r3 = (u32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A);
    if (var_r3 & temp_r0) {
        goto block_104;
    }
    temp_r15 = M2C_FIELD(temp_r18, void **, 0x10);
    /* add `extern f32 fn_801752A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_801752A4();
    if (temp_r3 >= (u32) M2C_FIELD(temp_r15, u32 *, 0x54)) {
        goto block_4;
    }
    return temp_r3;
block_4:
    if ((u8) M2C_FIELD(temp_r18, u8 *, 0x1A8) == 0) {
        goto block_10;
    }
    if ((u32) M2C_FIELD(temp_r18, u32 *, 0x198) == 0U) {
        goto block_10;
    }
    var_r3 = M2C_FIELD(temp_r18, u32 *, 0x1AC);
    var_r4 = 0;
    if (var_r3 == 0) {
        goto block_9;
    }
    var_r3 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if (var_r3 != (u32) M2C_FIELD(temp_r18, u32 *, 0x1B0)) {
        goto block_9;
    }
    var_r4 = 1;
block_9:
    if (var_r4 == 0) {
        goto block_104;
    }
block_10:
    temp_r3_2 = M2C_FIELD(M2C_FIELD(temp_r18, void **, 0x6C), u8 *, 7);
    temp_r21 = 1 << lbl_80385B14;
    if (temp_r3_2 == 0) {
        goto block_12;
    }
    var_r5 = (unsigned char *) (temp_r18 + temp_r3_2 + 0x6C);
    goto block_13;
block_12:
    var_r5 = NULL;
block_13:
    temp_f28 = M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C);
    var_r3_2 = 0;
    arg_sp1C0 = M2C_FIELD(var_r5, s32 *, 0);
    arg_sp1C4 = M2C_FIELD(var_r5, s32 *, 4);
    arg_sp1C8 = M2C_FIELD(var_r5, s32 *, 8);
    arg_sp1CC = M2C_FIELD(var_r5, s32 *, 0xC);
    arg_sp1D0 = M2C_FIELD(var_r5, s32 *, 0x10);
    arg_sp1D4 = M2C_FIELD(var_r5, s32 *, 0x14);
    arg_sp1D8 = M2C_FIELD(var_r5, s32 *, 0x18);
    arg_sp1DC = M2C_FIELD(var_r5, s32 *, 0x1C);
    arg_sp1E0 = M2C_FIELD(var_r5, s32 *, 0x20);
    arg_sp1E4 = M2C_FIELD(var_r5, s32 *, 0x24);
    arg_sp1E8 = M2C_FIELD(var_r5, u32 *, 0x28);
    arg_sp1EC = M2C_FIELD(var_r5, s32 *, 0x2C);
    temp_r7 = M2C_FIELD(temp_r18, u8 *, 0x1AB);
    arg_sp4C = M2C_FIELD(temp_r18, f32 *, 0x178);
    temp_f29 = M2C_FIELD(temp_r18, f32 *, 0xE8);
    arg_sp50 = M2C_FIELD(temp_r18, f32 *, 0x17C);
    arg_sp54 = M2C_FIELD(temp_r18, f32 *, 0x180);
    if (!(temp_r7 & 2)) {
        goto block_18;
    }
    if (!(temp_r7 & 4)) {
        goto block_18;
    }
    temp_f1 = M2C_FIELD(temp_r18, f32 *, 0x1B4);
    if (!(M2C_FIELD(temp_r18, f32 *, 0x50) >= temp_f1)) {
        goto block_18;
    }
    if (!(M2C_FIELD(temp_r18, f32 *, 0x1B8) > temp_f1)) {
        goto block_18;
    }
    var_r3_2 = 1;
block_18:
    if (var_r3_2 == 0) {
        goto block_20;
    }
    temp_f2 = M2C_FIELD(temp_r18, f32 *, 0x1B4);
    var_f2 = (M2C_FIELD(temp_r18, f32 *, 0x50) - temp_f2) / (M2C_FIELD(temp_r18, f32 *, 0x1B8) - temp_f2);
    goto block_21;
block_20:
    var_f2 = lbl_8038946C;
block_21:
    var_r3_3 = 0;
    if (!(temp_r7 & 0x20)) {
        goto block_26;
    }
    if (!(temp_r7 & 0x40)) {
        goto block_26;
    }
    temp_f1_2 = M2C_FIELD(temp_r18, f32 *, 0x1BC);
    if (!(M2C_FIELD(temp_r18, f32 *, 0x50) >= temp_f1_2)) {
        goto block_26;
    }
    if (!(M2C_FIELD(temp_r18, f32 *, 0x1C0) > temp_f1_2)) {
        goto block_26;
    }
    var_r3_3 = 1;
block_26:
    if (var_r3_3 == 0) {
        goto block_28;
    }
    temp_f3 = M2C_FIELD(temp_r18, f32 *, 0x1BC);
    var_f0 = (M2C_FIELD(temp_r18, f32 *, 0x50) - temp_f3) / (M2C_FIELD(temp_r18, f32 *, 0x1C0) - temp_f3);
    goto block_29;
block_28:
    var_f0 = lbl_8038946C;
block_29:
    if (!(var_f2 > var_f0)) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_f2 = var_f0;
block_32:
    var_f0_2 = lbl_8038946C;
    if (!(var_f2 < var_f0_2)) {
        goto block_34;
    }
    goto block_37;
block_34:
    if (!(var_f2 > lbl_80389470)) {
        goto block_36;
    }
    var_f0_2 = lbl_80389470;
    goto block_37;
block_36:
    var_f0_2 = var_f2;
block_37:
    temp_f27 = lbl_80389470 - var_f0_2;
    if (!(M2C_FIELD(temp_r18, u8 *, 0x46) & 4)) {
        goto block_39;
    }
    arg_sp180 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0);
    arg_sp188 = M2C_FIELD(&lbl_802FA2B0, f64 *, 8);
    arg_sp190 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x10);
    arg_sp198 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18);
    arg_sp1A0 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x20);
    arg_sp1A8 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28);
    arg_sp1B0 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x30);
    arg_sp1B8 = M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38);
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0) = (f32) lbl_80389470;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 4) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 8) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0xC) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x10) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14) = (f32) lbl_80389474;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x1C) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x20) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x2C) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x30) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) = (f32) lbl_8038946C;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) = (f32) lbl_80389478;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x3C) = (f32) lbl_80389470;
block_39:
    if (!(M2C_FIELD(temp_r18, u16 *, 0x44) & 0x20)) {
        goto block_44;
    }
    var_f0_3 = (f32) M2C_FIELD(temp_r18, u8 *, 0x4D);
    if (!(lbl_803862C8 < var_f0_3)) {
        goto block_42;
    }
    goto block_43;
block_42:
    var_f0_3 = lbl_803862C8;
block_43:
    lbl_803861B4 = var_f0_3;
block_44:
    var_r28 = 1;
    arg_sp10 = lbl_80389468;
    M2C_FIELD(&lbl_803861C4, u8 *, 0) = (u8) arg_sp10;
    M2C_FIELD(&lbl_803861C4, u8 *, 1) = (u8) arg_sp10;
    M2C_FIELD(&lbl_803861C4, u8 *, 2) = (u8) (s16) arg_sp10;
    M2C_FIELD(&lbl_803861C4, u8 *, 3) = (u8) arg_sp10;
    temp_r0_2 = M2C_FIELD(temp_r18, u8 *, 0x1A8);
    if (temp_r0_2 == 0) {
        goto block_46;
    }
    var_r28 = temp_r0_2;
block_46:
    var_r26 = 0;
    var_r25 = 0;
    var_r24 = 0;
    var_r23 = 0;
    var_r20 = 0;
    goto loop_97;
block_47:
    temp_r3_3 = M2C_FIELD(temp_r18, u32 *, 0x1A0);
    if (temp_r3_3 == 0U) {
        goto block_49;
    }
    var_r0 = M2C_FIELD(temp_r3_3 + var_r20, M2C_UNK *, 0);
    goto block_50;
block_49:
    var_r0 = M2C_FIELD(temp_r18, u8 *, 0x4C);
block_50:
    if (!(var_r0 & temp_r21)) {
        goto block_96;
    }
    if ((u8) M2C_FIELD(temp_r18, u8 *, 0x1A8) == 0) {
        goto block_78;
    }
    temp_r0_3 = M2C_FIELD(temp_r18, u32 *, 0x190);
    if (temp_r0_3 == 0U) {
        goto block_54;
    }
    fn_800139B8((s32) &arg_sp148, temp_r0_3 + var_r26, 4, 0);
    goto block_55;
block_54:
    arg_sp148 = M2C_FIELD(&lbl_802D270C, s32 *, 0);
    arg_sp14C = M2C_FIELD(&lbl_802D270C, s32 *, 4);
    arg_sp150 = M2C_FIELD(&lbl_802D270C, s32 *, 8);
    arg_sp154 = M2C_FIELD(&lbl_802D270C, s32 *, 0xC);
    arg_sp158 = M2C_FIELD(&lbl_802D270C, s32 *, 0x10);
    arg_sp15C = M2C_FIELD(&lbl_802D270C, s32 *, 0x14);
    arg_sp160 = M2C_FIELD(&lbl_802D270C, s32 *, 0x18);
    arg_sp164 = M2C_FIELD(&lbl_802D270C, s32 *, 0x1C);
    arg_sp168 = M2C_FIELD(&lbl_802D270C, s32 *, 0x20);
    arg_sp16C = M2C_FIELD(&lbl_802D270C, f32 *, 0x24);
    arg_sp170 = M2C_FIELD(&lbl_802D270C, f32 *, 0x28);
    arg_sp174 = M2C_FIELD(&lbl_802D270C, f32 *, 0x2C);
block_55:
    temp_r3_4 = M2C_FIELD(temp_r18, u32 *, 0x194);
    if (temp_r3_4 == 0U) {
        goto block_57;
    }
    M2C_FIELD(temp_r18, f32 *, 0xE8) = (f32) M2C_FIELD(temp_r3_4 + var_r25, M2C_UNK *, 0);
block_57:
    temp_r0_4 = M2C_FIELD(temp_r18, u32 *, 0x18C);
    if (temp_r0_4 == 0U) {
        goto block_59;
    }
    temp_r3_5 = (unsigned char *) (temp_r0_4 + var_r24);
    arg_sp16C = M2C_FIELD(temp_r3_5, f32 *, 0);
    arg_sp170 = M2C_FIELD(temp_r3_5, f32 *, 4);
    arg_sp174 = M2C_FIELD(temp_r3_5, f32 *, 8);
block_59:
    if (!(M2C_FIELD(temp_r18, u8 *, 0x46) & 4)) {
        goto block_61;
    }
    arg_sp170 *= lbl_80389474;
block_61:
    temp_r3_6 = M2C_FIELD(temp_r18, u32 *, 0x198);
    if (temp_r3_6 == 0U) {
        goto block_63;
    }
    temp_r6 = (unsigned char *) (M2C_FIELD(temp_r3_6 + var_r25, M2C_UNK *, 0));
    temp_f8 = M2C_FIELD(temp_r6, f32 *, 0x28);
    temp_f7 = M2C_FIELD(temp_r6, f32 *, 0x24);
    temp_f6 = M2C_FIELD(temp_r6, f32 *, 0x20);
    temp_f5 = M2C_FIELD(temp_r6, f32 *, 0x18);
    temp_f4 = M2C_FIELD(temp_r6, f32 *, 0x14);
    temp_f3_2 = M2C_FIELD(temp_r6, f32 *, 0x10);
    temp_f2_2 = M2C_FIELD(temp_r6, f32 *, 8);
    temp_f1_3 = M2C_FIELD(temp_r6, f32 *, 4);
    arg_sp118 = M2C_FIELD(temp_r6, f32 *, 0);
    arg_sp11C = temp_f1_3;
    arg_sp120 = temp_f2_2;
    arg_sp124 = temp_f3_2;
    arg_sp128 = temp_f4;
    arg_sp12C = temp_f5;
    arg_sp130 = temp_f6;
    arg_sp134 = temp_f7;
    arg_sp138 = temp_f8;
    arg_sp13C = M2C_FIELD(temp_r6, f32 *, 0x30);
    arg_sp140 = M2C_FIELD(temp_r6, f32 *, 0x34);
    arg_sp144 = M2C_FIELD(temp_r6, f32 *, 0x38);
    fn_800134B4(temp_f1_3, temp_f2_2, temp_f3_2, temp_f4, temp_f5, temp_f6, temp_f7, temp_f8);
block_63:
    if (!(M2C_FIELD(temp_r18, u16 *, 0x44) & 0x800)) {
        goto block_68;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(temp_r18, void **, 0x6C), u8 *, 9) == 0) {
        goto block_66;
    }
    goto block_67;
block_66:
block_67:
    fn_800134B4();
    arg_spE8 = arg_sp88;
    arg_spEC = arg_sp8C;
    arg_spF0 = arg_sp90;
    arg_spF4 = arg_sp94;
    arg_spF8 = arg_sp98;
    arg_spFC = arg_sp9C;
    arg_sp100 = arg_spA0;
    arg_sp104 = arg_spA4;
    arg_sp108 = arg_spA8;
    arg_sp10C = arg_spAC;
    arg_sp110 = arg_spB0;
    arg_sp114 = arg_spB4;
    fn_800134B4();
    var_r3_4 = &arg_spB8;
    arg_spB8 = arg_sp58;
    arg_spBC = arg_sp5C;
    arg_spC0 = arg_sp60;
    arg_spC4 = arg_sp64;
    arg_spC8 = arg_sp68;
    arg_spCC = arg_sp6C;
    arg_spD0 = arg_sp70;
    arg_spD4 = arg_sp74;
    arg_spD8 = arg_sp78;
    arg_spDC = arg_sp7C;
    arg_spE0 = arg_sp80;
    arg_spE4 = arg_sp84;
    goto block_69;
block_68:
    var_r3_4 = &arg_sp148;
block_69:
    temp_r0_5 = M2C_FIELD(M2C_FIELD(temp_r18, void **, 0x6C), u8 *, 7);
    if (temp_r0_5 == 0) {
        goto block_71;
    }
    var_r5_2 = temp_r18 + temp_r0_5 + 0x6C;
    goto block_72;
block_71:
    var_r5_2 = 0;
block_72:
    M2C_STRUCT_COPY(var_r5_2, var_r3_4, 0x30);
    temp_r0_6 = M2C_FIELD(M2C_FIELD(temp_r18, void **, 0x6C), u8 *, 7);
    if (temp_r0_6 == 0) {
        goto block_74;
    }
    var_r3_5 = (unsigned char *) (temp_r18 + temp_r0_6 + 0x6C);
    goto block_75;
block_74:
    var_r3_5 = NULL;
block_75:
    M2C_FIELD(temp_r18, f32 *, 0x178) = (f32) (M2C_FIELD(var_r3_5, f32 *, 0x24) + ((arg_sp54 * M2C_FIELD(var_r3_5, f32 *, 0x18)) + ((arg_sp4C * M2C_FIELD(var_r3_5, f32 *, 0)) + (arg_sp50 * M2C_FIELD(var_r3_5, f32 *, 0xC)))));
    M2C_FIELD(temp_r18, f32 *, 0x17C) = (f32) (M2C_FIELD(var_r3_5, f32 *, 0x28) + ((arg_sp54 * M2C_FIELD(var_r3_5, f32 *, 0x1C)) + ((arg_sp4C * M2C_FIELD(var_r3_5, f32 *, 4)) + (arg_sp50 * M2C_FIELD(var_r3_5, f32 *, 0x10)))));
    M2C_FIELD(temp_r18, f32 *, 0x180) = (f32) (M2C_FIELD(var_r3_5, f32 *, 0x2C) + ((arg_sp54 * M2C_FIELD(var_r3_5, f32 *, 0x20)) + ((arg_sp4C * M2C_FIELD(var_r3_5, f32 *, 8)) + (arg_sp50 * M2C_FIELD(var_r3_5, f32 *, 0x14)))));
    temp_r0_7 = M2C_FIELD(temp_r18, u32 *, 0x19C);
    if (temp_r0_7 == 0U) {
        goto block_77;
    }
    temp_r3_7 = (unsigned char *) (temp_r0_7 + var_r25);
    M2C_FIELD(&lbl_803861C4, u8 *, 0) = (u8) M2C_FIELD(temp_r3_7, u8 *, 0);
    M2C_FIELD(&lbl_803861C4, u8 *, 1) = (u8) M2C_FIELD(temp_r3_7, u8 *, 1);
    M2C_FIELD(&lbl_803861C4, u8 *, 2) = (u8) M2C_FIELD(temp_r3_7, u8 *, 2);
    M2C_FIELD(&lbl_803861C4, u8 *, 3) = (u8) M2C_FIELD(temp_r3_7, u8 *, 3);
block_77:
    M2C_FIELD(temp_r18, s8 *, 0x1AA) = var_r23;
block_78:
    lbl_803861C0 = lbl_80389470;
    temp_r3_8 = M2C_FIELD(temp_r18, u16 *, 0x44);
    temp_f26 = -((f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) + ((M2C_FIELD(temp_r18, f32 *, 0x180) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28)) + ((M2C_FIELD(temp_r18, f32 *, 0x178) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 8)) + (M2C_FIELD(temp_r18, f32 *, 0x17C) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18)))));
    if (temp_r3_8 & 0x2000) {
        goto block_86;
    }
    if ((u32) lbl_80385DD0 == 0U) {
        goto block_86;
    }
    temp_f0 = M2C_FIELD(&lbl_802FA270, f32 *, 0x38) / M2C_FIELD(&lbl_802FA270, f32 *, 0x28);
    if (!(temp_f26 > temp_f0)) {
        goto block_83;
    }
    fn_80070C78(temp_r18 + 0x178);
    __m2c_bw1 = (fn_80070B80());
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw1);
    lbl_803861C0 = temp_f1_4;
    if (lbl_8038946C == temp_f1_4) {
        goto block_96;
    }
    goto block_86;
block_83:
    if (temp_r3_8 & 0x10) {
        goto block_86;
    }
    temp_f1_5 = M2C_FIELD(temp_r18, f32 *, 0x184);
    if (temp_f1_5 < (temp_f0 - temp_f26)) {
        goto block_96;
    }
    arg_sp14 = M2C_FIELD(temp_r18, f32 *, 0x178) - M2C_FIELD(lbl_80385B10, f32 *, 0x100);
    arg_sp18 = M2C_FIELD(temp_r18, f32 *, 0x17C) - M2C_FIELD(lbl_80385B10, f32 *, 0x104);
    arg_sp1C = M2C_FIELD(temp_r18, f32 *, 0x180) - M2C_FIELD(lbl_80385B10, f32 *, 0x108);
    arg_sp40 = arg_sp14;
    arg_sp44 = arg_sp18;
    arg_sp48 = arg_sp1C;
    if ((temp_f1_5 * temp_f1_5) < ((arg_sp48 * arg_sp48) + ((arg_sp40 * arg_sp40) + (arg_sp44 * arg_sp44)))) {
        goto block_96;
    }
block_86:
    temp_f1_6 = M2C_FIELD(temp_r18, f32 *, 0x15C);
    if (lbl_8038946C == temp_f1_6) {
        goto block_91;
    }
    if (temp_f26 > temp_f1_6) {
        goto block_96;
    }
    temp_f2_3 = lbl_8038947C * temp_f1_6;
    if (!(temp_f26 > temp_f2_3)) {
        goto block_91;
    }
    temp_f1_7 = lbl_80389470 - ((temp_f26 - temp_f2_3) / (lbl_80389480 * temp_f1_6));
    if (!(temp_f1_7 < lbl_803861C0)) {
        goto block_91;
    }
    lbl_803861C0 = temp_f1_7;
block_91:
    if ((u8) M2C_FIELD(temp_r18, u8 *, 0x158) == 0) {
        goto block_93;
    }
    arg_sp30 = M2C_FIELD(&lbl_80213CB0, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_80213CB0, s32 *, 4);
    arg_sp38 = M2C_FIELD(&lbl_80213CB0, f32 *, 8);
    arg_sp38 = (f32) -(s32) M2C_FIELD(temp_r18, u8 *, 0x15B);
    fn_8015D214((s32) &lbl_802FA2B0);
    fn_8015DE64();
    fn_8015E974(&arg_sp20, &arg_sp30);
    M2C_FIELD(&lbl_802D28D8, f32 *, 4) = arg_sp24;
    M2C_FIELD(&lbl_802D28D8, f32 *, 0) = arg_sp20;
    M2C_FIELD(&lbl_802D28D8, f32 *, 8) = arg_sp28;
block_93:
    var_r19 = 0;
    M2C_FIELD(temp_r18, u8 *, 0x1A9) = (u8) (M2C_FIELD(temp_r18, u8 *, 0x1A9) + 1);
    lbl_803861B8 = M2C_FIELD(&lbl_802FA270, f32 *, 0x38) / M2C_FIELD(&lbl_802FA270, f32 *, 0x28);
    lbl_803861C0 *= M2C_FIELD(temp_r18, f32 *, 0x54) * temp_f27;
    M2C_FIELD(temp_r18, f32 *, 0x188) = (f32) ((f32) (s8) M2C_FIELD(temp_r18, u8 *, 0x49) - ((f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) + ((M2C_FIELD(temp_r18, f32 *, 0x180) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28)) + ((M2C_FIELD(temp_r18, f32 *, 0x178) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 8)) + (M2C_FIELD(temp_r18, f32 *, 0x17C) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18))))));
    goto loop_95;
block_94:
    temp_r3_9 = (void **) (M2C_FIELD(temp_r18, s32 *, 0x1D8) + (M2C_FIELD(temp_r18, u16 *, 0x1D4) * var_r19));
    M2C_FIELD(*temp_r3_9, M2C_UNK (**)(void **), 0x2C)(temp_r3_9);
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = temp_f28;
    var_r19 += 1;
loop_95:
    if (var_r19 < (s32) M2C_FIELD(temp_r18, u8 *, 0x1D6)) {
        goto block_94;
    }
block_96:
    var_r26 += 6;
    var_r25 += 4;
    var_r24 += 0xC;
    var_r23 += 7;
    var_r20 += 1;
loop_97:
    if (var_r20 < (s32) var_r28) {
        goto block_47;
    }
    if (!(M2C_FIELD(temp_r18, u8 *, 0x46) & 4)) {
        goto block_100;
    }
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0) = arg_sp180;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 8) = arg_sp188;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x10) = arg_sp190;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18) = arg_sp198;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x20) = arg_sp1A0;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28) = arg_sp1A8;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x30) = arg_sp1B0;
    M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) = arg_sp1B8;
block_100:
    temp_r0_8 = M2C_FIELD(M2C_FIELD(temp_r18, void **, 0x6C), u8 *, 7);
    if (temp_r0_8 == 0) {
        goto block_102;
    }
    var_r4_2 = (unsigned char *) (temp_r18 + temp_r0_8 + 0x6C);
    goto block_103;
block_102:
    var_r4_2 = NULL;
block_103:
    M2C_FIELD(var_r4_2, s32 *, 0) = arg_sp1C0;
    M2C_FIELD(var_r4_2, s32 *, 4) = arg_sp1C4;
    M2C_FIELD(var_r4_2, s32 *, 8) = arg_sp1C8;
    M2C_FIELD(var_r4_2, s32 *, 0xC) = arg_sp1CC;
    M2C_FIELD(var_r4_2, s32 *, 0x10) = arg_sp1D0;
    M2C_FIELD(var_r4_2, s32 *, 0x14) = arg_sp1D4;
    M2C_FIELD(var_r4_2, s32 *, 0x18) = arg_sp1D8;
    M2C_FIELD(var_r4_2, s32 *, 0x1C) = arg_sp1DC;
    M2C_FIELD(var_r4_2, s32 *, 0x20) = arg_sp1E0;
    M2C_FIELD(var_r4_2, s32 *, 0x24) = arg_sp1E4;
    var_r3 = arg_sp1E8;
    M2C_FIELD(var_r4_2, u32 *, 0x28) = var_r3;
    M2C_FIELD(var_r4_2, s32 *, 0x2C) = arg_sp1EC;
    M2C_FIELD(temp_r18, f32 *, 0x178) = arg_sp4C;
    M2C_FIELD(temp_r18, f32 *, 0x17C) = arg_sp50;
    M2C_FIELD(temp_r18, f32 *, 0x180) = arg_sp54;
    M2C_FIELD(temp_r18, f32 *, 0xE8) = temp_f29;
block_104:
    return var_r3;
}

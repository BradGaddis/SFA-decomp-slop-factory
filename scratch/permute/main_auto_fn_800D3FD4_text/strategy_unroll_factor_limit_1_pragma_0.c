#pragma ppc_unroll_factor_limit 1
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
void fn_800D3FD4(u32 arg0) {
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
#define arg_sp1E8 (*(s32 *)(sp_frame + 0x1C8))
#define arg_sp1EC (*(s32 *)(sp_frame + 0x1CC))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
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
    s32 *var_r3_3;
    s32 var_r19;
    s32 var_r20;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r5_2;
    s8 var_r23;
    u16 temp_r3_8;
    u32 *temp_r3;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_6;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u8 temp_r0;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_7;
    u8 temp_r21;
    u8 temp_r3_2;
    u8 temp_r7;
    u8 var_r0;
    u8 var_r28;
    u8 var_r3;
    u8 var_r3_2;
    u8 var_r4;
    void **temp_r3_9;
    u8 *temp_r15;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    u8 *temp_r6;
    u8 *var_r3_4;
    u8 *var_r4_2;
    u8 *var_r5;

    __typeof__(fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_80070B80(((s32)0))) __m2c_bw2;
    if (!(M2C_FIELD(arg0, f32 *, 0x50) < lbl_8038946C) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & M2C_FIELD(arg0, u16 *, 0x4A))) {
        temp_r15 = M2C_FIELD(arg0, void **, 0x10);
        if (fn_801752A4() < (u32) M2C_FIELD(temp_r15, u32 *, 0x54)) {
            return;
        }
        if (((u8) M2C_FIELD(arg0, u8 *, 0x1A8) != 0) && ((u32) M2C_FIELD(arg0, u32 *, 0x198) != 0U)) {
            temp_r3 = M2C_FIELD(arg0, u32 **, 0x1AC);
            var_r4 = 0;
            if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x1B0))) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                goto block_10;
            }
        } else {
block_10:
            temp_r3_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
            temp_r21 = 1 << lbl_80385B14;
            if (temp_r3_2 != 0) {
                var_r5 = (unsigned char *) (arg0 + temp_r3_2 + 0x6C);
            } else {
                var_r5 = NULL;
            }
            temp_f28 = M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C);
            var_r3 = 0;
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
            arg_sp1E8 = M2C_FIELD(var_r5, s32 *, 0x28);
            arg_sp1EC = M2C_FIELD(var_r5, s32 *, 0x2C);
            temp_r7 = M2C_FIELD(arg0, u8 *, 0x1AB);
            arg_sp4C = M2C_FIELD(arg0, f32 *, 0x178);
            temp_f29 = M2C_FIELD(arg0, f32 *, 0xE8);
            arg_sp50 = M2C_FIELD(arg0, f32 *, 0x17C);
            arg_sp54 = M2C_FIELD(arg0, f32 *, 0x180);
            if ((temp_r7 & 2) && (temp_r7 & 4)) {
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x1B4);
                ((s32)0);
                if ((M2C_FIELD(arg0, f32 *, 0x50) == temp_f1) && (M2C_FIELD(arg0, f32 *, 0x1B8) > temp_f1)) {
                    var_r3 = 1;
                }
            }
            if (var_r3 != 0) {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x1B4);
                var_f2 = (M2C_FIELD(arg0, f32 *, 0x50) - temp_f2) / (M2C_FIELD(arg0, f32 *, 0x1B8) - temp_f2);
            } else {
                var_f2 = lbl_8038946C;
            }
            var_r3_2 = 0;
            if ((temp_r7 & 0x20) && (temp_r7 & 0x40)) {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1BC);
                ((s32)0);
                if ((M2C_FIELD(arg0, f32 *, 0x50) == temp_f1_2) && (M2C_FIELD(arg0, f32 *, 0x1C0) > temp_f1_2)) {
                    var_r3_2 = 1;
                }
            }
            if (var_r3_2 != 0) {
                temp_f3 = M2C_FIELD(arg0, f32 *, 0x1BC);
                var_f0 = (M2C_FIELD(arg0, f32 *, 0x50) - temp_f3) / (M2C_FIELD(arg0, f32 *, 0x1C0) - temp_f3);
            } else {
                var_f0 = lbl_8038946C;
            }
            if (var_f2 > var_f0) {

            } else {
                var_f2 = var_f0;
            }
            var_f0_2 = lbl_8038946C;
            if (var_f2 < var_f0_2) {

            } else if (var_f2 > lbl_80389470) {
                var_f0_2 = lbl_80389470;
            } else {
                var_f0_2 = var_f2;
            }
            temp_f27 = lbl_80389470 - var_f0_2;
            if (M2C_FIELD(arg0, u8 *, 0x46) & 4) {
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
            }
            if (M2C_FIELD(arg0, u16 *, 0x44) & 0x20) {
                var_f0_3 = (f32) M2C_FIELD(arg0, u8 *, 0x4D);
                if (lbl_803862C8 < var_f0_3) {

                } else {
                    var_f0_3 = lbl_803862C8;
                }
                lbl_803861B4 = var_f0_3;
            }
            var_r28 = 1;
            arg_sp10 = lbl_80389468;
            M2C_FIELD(&lbl_803861C4, u8 *, 0) = (u8) arg_sp10;
            M2C_FIELD(&lbl_803861C4, u8 *, 1) = (u8) arg_sp10;
            M2C_FIELD(&lbl_803861C4, u8 *, 2) = (u8) (s16) arg_sp10;
            M2C_FIELD(&lbl_803861C4, u8 *, 3) = (u8) arg_sp10;
            temp_r0 = M2C_FIELD(arg0, u8 *, 0x1A8);
            if (temp_r0 != 0) {
                var_r28 = temp_r0;
            }
            var_r26 = 0;
            var_r25 = 0;
            var_r24 = 0;
            var_r23 = 0;
            var_r20 = 0;
loop_97:
            if (var_r20 < (s32) var_r28) {
                temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x1A0);
                if (temp_r3_3 != 0U) {
                    var_r0 = M2C_FIELD(temp_r3_3 + var_r20, M2C_UNK *, 0);
                } else {
                    var_r0 = M2C_FIELD(arg0, u8 *, 0x4C);
                }
                if (var_r0 & temp_r21) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x1A8) != 0) {
                        temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x190);
                        if (temp_r0_2 != 0U) {
                            fn_800139B8((s32) &arg_sp148, temp_r0_2 + var_r26, 4, 0);
                        } else {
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
                        }
                        temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x194);
                        if (temp_r3_4 != 0U) {
                            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(temp_r3_4 + var_r25, M2C_UNK *, 0);
                        }
                        temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x18C);
                        if (temp_r0_3 != 0U) {
                            temp_r3_5 = (unsigned char *) (temp_r0_3 + var_r24);
                            arg_sp16C = M2C_FIELD(temp_r3_5, f32 *, 0);
                            arg_sp170 = M2C_FIELD(temp_r3_5, f32 *, 4);
                            arg_sp174 = M2C_FIELD(temp_r3_5, f32 *, 8);
                        }
                        if (M2C_FIELD(arg0, u8 *, 0x46) & 4) {
                            arg_sp170 *= lbl_80389474;
                        }
                        temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x198);
                        if (temp_r3_6 != 0U) {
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
                        }
                        if (M2C_FIELD(arg0, u16 *, 0x44) & 0x800) {
                            if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9) != 0) {

                            }
                            __m2c_bw1 = (fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            temp_f1_4 = (*( f32 *)(void *)&__m2c_bw1);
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
                            fn_800134B4(temp_f1_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                            var_r3_3 = &arg_spB8;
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
                        } else {
                            var_r3_3 = &arg_sp148;
                        }
                        temp_r0_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
                        if (temp_r0_4 != 0) {
                            var_r5_2 = arg0 + temp_r0_4 + 0x6C;
                        } else {
                            var_r5_2 = 0;
                        }
                        M2C_STRUCT_COPY(var_r5_2, var_r3_3, 0x30);
                        temp_r0_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
                        if (temp_r0_5 != 0) {
                            var_r3_4 = (unsigned char *) (arg0 + temp_r0_5 + 0x6C);
                        } else {
                            var_r3_4 = NULL;
                        }
                        M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(var_r3_4, f32 *, 0x24) + ((arg_sp54 * M2C_FIELD(var_r3_4, f32 *, 0x18)) + ((arg_sp4C * M2C_FIELD(var_r3_4, f32 *, 0)) + (arg_sp50 * M2C_FIELD(var_r3_4, f32 *, 0xC)))));
                        M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(var_r3_4, f32 *, 0x28) + ((arg_sp54 * M2C_FIELD(var_r3_4, f32 *, 0x1C)) + ((arg_sp4C * M2C_FIELD(var_r3_4, f32 *, 4)) + (arg_sp50 * M2C_FIELD(var_r3_4, f32 *, 0x10)))));
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(var_r3_4, f32 *, 0x2C) + ((arg_sp54 * M2C_FIELD(var_r3_4, f32 *, 0x20)) + ((arg_sp4C * M2C_FIELD(var_r3_4, f32 *, 8)) + (arg_sp50 * M2C_FIELD(var_r3_4, f32 *, 0x14)))));
                        temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x19C);
                        if (temp_r0_6 != 0U) {
                            temp_r3_7 = (unsigned char *) (temp_r0_6 + var_r25);
                            M2C_FIELD(&lbl_803861C4, u8 *, 0) = (u8) M2C_FIELD(temp_r3_7, u8 *, 0);
                            M2C_FIELD(&lbl_803861C4, u8 *, 1) = (u8) M2C_FIELD(temp_r3_7, u8 *, 1);
                            M2C_FIELD(&lbl_803861C4, u8 *, 2) = (u8) M2C_FIELD(temp_r3_7, u8 *, 2);
                            M2C_FIELD(&lbl_803861C4, u8 *, 3) = (u8) M2C_FIELD(temp_r3_7, u8 *, 3);
                        }
                        M2C_FIELD(arg0, s8 *, 0x1AA) = var_r23;
                    }
                    lbl_803861C0 = lbl_80389470;
                    temp_r3_8 = M2C_FIELD(arg0, u16 *, 0x44);
                    temp_f26 = -((f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) + ((M2C_FIELD(arg0, f32 *, 0x180) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28)) + ((M2C_FIELD(arg0, f32 *, 0x178) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 8)) + (M2C_FIELD(arg0, f32 *, 0x17C) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18)))));
                    if (!(temp_r3_8 & 0x2000) && ((u32) lbl_80385DD0 != 0U)) {
                        temp_f0 = M2C_FIELD(&lbl_802FA270, f32 *, 0x38) / M2C_FIELD(&lbl_802FA270, f32 *, 0x28);
                        if (temp_f26 > temp_f0) {
                            fn_80070C78(arg0 + 0x178, ((s32)0), ((s32)0));
                            __m2c_bw2 = (fn_80070B80(((s32)0)));
                            temp_f1_5 = (*( f32 *)(void *)&__m2c_bw2);
                            lbl_803861C0 = temp_f1_5;
                            if (lbl_8038946C != temp_f1_5) {
                                goto block_86;
                            }
                        } else if ((temp_r3_8 & 0x10) || ((temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x184), ((temp_f1_6 < (temp_f0 - temp_f26)) == 0)) && (arg_sp14 = M2C_FIELD(arg0, f32 *, 0x178) - M2C_FIELD(lbl_80385B10, f32 *, 0x100), arg_sp18 = M2C_FIELD(arg0, f32 *, 0x17C) - M2C_FIELD(lbl_80385B10, f32 *, 0x104), arg_sp1C = M2C_FIELD(arg0, f32 *, 0x180) - M2C_FIELD(lbl_80385B10, f32 *, 0x108), arg_sp40 = arg_sp14, arg_sp44 = arg_sp18, arg_sp48 = arg_sp1C, (((temp_f1_6 * temp_f1_6) < ((arg_sp48 * arg_sp48) + ((arg_sp40 * arg_sp40) + (arg_sp44 * arg_sp44)))) == 0)))) {
                            goto block_86;
                        }
                    } else {
block_86:
                        temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x15C);
                        if (lbl_8038946C != temp_f1_7) {
                            if (!(temp_f26 > temp_f1_7)) {
                                temp_f2_3 = lbl_8038947C * temp_f1_7;
                                if (temp_f26 > temp_f2_3) {
                                    temp_f1_8 = lbl_80389470 - ((temp_f26 - temp_f2_3) / (lbl_80389480 * temp_f1_7));
                                    if (temp_f1_8 < lbl_803861C0) {
                                        lbl_803861C0 = temp_f1_8;
                                    }
                                }
                                goto block_91;
                            }
                        } else {
block_91:
                            if ((u8) M2C_FIELD(arg0, u8 *, 0x158) != 0) {
                                arg_sp30 = M2C_FIELD(&lbl_80213CB0, s32 *, 0);
                                arg_sp34 = M2C_FIELD(&lbl_80213CB0, s32 *, 4);
                                arg_sp38 = M2C_FIELD(&lbl_80213CB0, f32 *, 8);
                                arg_sp38 = (f32) -(s32) M2C_FIELD(arg0, u8 *, 0x15B);
                                fn_8015D214((s32) &lbl_802FA2B0);
                                fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                fn_8015E974(&arg_sp20, &arg_sp30);
                                M2C_FIELD(&lbl_802D28D8, f32 *, 4) = arg_sp24;
                                M2C_FIELD(&lbl_802D28D8, f32 *, 0) = arg_sp20;
                                M2C_FIELD(&lbl_802D28D8, f32 *, 8) = arg_sp28;
                            }
                            var_r19 = 0;
                            M2C_FIELD(arg0, u8 *, 0x1A9) = (u8) (M2C_FIELD(arg0, u8 *, 0x1A9) + 1);
                            lbl_803861B8 = M2C_FIELD(&lbl_802FA270, f32 *, 0x38) / M2C_FIELD(&lbl_802FA270, f32 *, 0x28);
                            lbl_803861C0 *= M2C_FIELD(arg0, f32 *, 0x54) * temp_f27;
                            M2C_FIELD(arg0, f32 *, 0x188) = (f32) ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x49) - ((f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) + ((M2C_FIELD(arg0, f32 *, 0x180) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28)) + ((M2C_FIELD(arg0, f32 *, 0x178) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 8)) + (M2C_FIELD(arg0, f32 *, 0x17C) * (f32) M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18))))));
loop_95:
                            if (var_r19 < (s32) M2C_FIELD(arg0, u8 *, 0x1D6)) {
                                temp_r3_9 = (void **) (M2C_FIELD(arg0, s32 *, 0x1D8) + (M2C_FIELD(arg0, u16 *, 0x1D4) * var_r19));
                                M2C_FIELD(*temp_r3_9, M2C_UNK (**)(void **), 0x2C)(temp_r3_9);
                                M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = temp_f28;
                                var_r19 += 1;
                                goto loop_95;
                            }
                        }
                    }
                }
                var_r26 += 6;
                var_r25 += 4;
                var_r24 += 0xC;
                var_r23 += 7;
                var_r20 += 1;
                goto loop_97;
            }
            if (M2C_FIELD(arg0, u8 *, 0x46) & 4) {
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0) = arg_sp180;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 8) = arg_sp188;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x10) = arg_sp190;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x18) = arg_sp198;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x20) = arg_sp1A0;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x28) = arg_sp1A8;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x30) = arg_sp1B0;
                M2C_FIELD(&lbl_802FA2B0, f64 *, 0x38) = arg_sp1B8;
            }
            temp_r0_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
            if (temp_r0_7 != 0) {
                var_r4_2 = (unsigned char *) (arg0 + temp_r0_7 + 0x6C);
            } else {
                var_r4_2 = NULL;
            }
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
            M2C_FIELD(var_r4_2, s32 *, 0x28) = arg_sp1E8;
            M2C_FIELD(var_r4_2, s32 *, 0x2C) = arg_sp1EC;
            M2C_FIELD(arg0, f32 *, 0x178) = arg_sp4C;
            M2C_FIELD(arg0, f32 *, 0x17C) = arg_sp50;
            M2C_FIELD(arg0, f32 *, 0x180) = arg_sp54;
            M2C_FIELD(arg0, f32 *, 0xE8) = temp_f29;
        }
    }
}

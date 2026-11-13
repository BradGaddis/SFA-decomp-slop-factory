#include "types.h"

typedef struct S_auto_fn_800DD68C_text_0 {
    s32 f_000;
    f32 f_004;
    u8 pad_008[0x2];
    u16 f_00A;
    u8 pad_00C[0x38];
    u16 f_044;
    u8 pad_046[0xD];
    u8 f_053;
    u8 pad_054[0x1];
    u8 f_055;
    u8 pad_056[0x1];
    u8 f_057;
    u8 pad_058[0x19];
    u8 f_071;
    u8 pad_072[0x7];
    u8 f_079;
    u8 pad_07A[0x75];
    u8 f_0EF;
} S_auto_fn_800DD68C_text_0;
typedef struct S_auto_fn_800DD68C_text_1 {
    s32 f_000;
    u8 pad_004[0x4];
    u8 * f_008;
    u8 pad_00C[0x38];
    u16 f_044;
    u8 pad_046[0xA];
    f32 f_050;
    u8 pad_054[0x14];
    f32 f_068;
    u8 pad_06C[0x14];
    f32 f_080;
    u8 pad_084[0x64];
    f32 f_0E8;
    u8 pad_0EC[0xBE];
    u8 f_1AA;
} S_auto_fn_800DD68C_text_1;
typedef struct S_auto_fn_800DD68C_text_2 {
    f32 f_000;
    f32 f_004;
    u8 * f_008;
    u8 pad_00C[0x2C];
    f32 f_038;
} S_auto_fn_800DD68C_text_2;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern f32 fn_801FFD00();
extern void fn_800D6B68();
extern void fn_800D6CA0();
extern void fn_800D7534();
extern void fn_800D9760();
extern void fn_800D9878();
extern void fn_800D9E0C();
extern void fn_800DA6DC();
extern void fn_8018898C();
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f32 lbl_803894F8;
extern const f32 lbl_80389528;
extern const f32 lbl_8038952C;
extern const f32 lbl_80389534;
extern const f32 lbl_80389538;
extern const f64 lbl_80389508;
extern const f64 lbl_80389510;
extern f32 lbl_80385510;
extern f32 lbl_80385514;
extern f32 lbl_80385518;
extern f32 lbl_8038551C;
extern f32 lbl_803861B4;
extern f32 lbl_803861B8;
extern f32 lbl_803861C0;
extern u8 lbl_803861C4[];
extern s32 lbl_803861D0;
extern u8 *lbl_803861D8;
extern u8 *lbl_803861DC;
extern u8 *lbl_803861E0;
extern u32 *lbl_803861E4;
extern u8 *lbl_80386AF0;
extern u8 lbl_80212980[];
extern u8 lbl_802D28D8[];
extern u8 lbl_802FA0B0[];
extern u8 lbl_802FA270[];

void fn_800DD68C(u8 *arg0, s32 arg1, s32 arg2) {
    u8 sp_frame[0x380] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x10))
#define arg_sp4 (*(f32 *)(sp_frame - 0xC))
#define arg_sp8 (*(f32 *)(sp_frame - 0x8))
#define arg_spC (*(f32 *)(sp_frame - 0x4))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(f32 *)(sp_frame + 0x4))
#define arg_sp18 (*(f32 *)(sp_frame + 0x8))
#define arg_sp1C (*(f32 *)(sp_frame + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp2C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp4C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x40))
#define arg_sp54 (*(f32 *)(sp_frame + 0x44))
#define arg_sp58 (*(f32 *)(sp_frame + 0x48))
#define arg_sp5C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x50))
#define arg_sp64 (*(f32 *)(sp_frame + 0x54))
#define arg_sp68 (*(f32 *)(sp_frame + 0x58))
#define arg_sp6C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x60))
#define arg_sp74 (*(f32 *)(sp_frame + 0x64))
#define arg_sp78 (*(f32 *)(sp_frame + 0x68))
#define arg_sp7C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x70))
#define arg_sp84 (*(f32 *)(sp_frame + 0x74))
#define arg_sp88 (*(f32 *)(sp_frame + 0x78))
#define arg_sp8C (*(f32 *)(sp_frame + 0x7C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x80))
#define arg_sp94 (*(f32 *)(sp_frame + 0x84))
#define arg_sp98 (*(f32 *)(sp_frame + 0x88))
#define arg_sp9C (*(f32 *)(sp_frame + 0x8C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x90))
#define arg_spA4 (*(f32 *)(sp_frame + 0x94))
#define arg_spA8 (*(f32 *)(sp_frame + 0x98))
#define arg_spAC (*(f32 *)(sp_frame + 0x9C))
#define arg_spB0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spB4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spB8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spBC (*(f32 *)(sp_frame + 0xAC))
#define arg_spC0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spCC (*(f32 *)(sp_frame + 0xBC))
#define arg_spD0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spDC (*(f32 *)(sp_frame + 0xCC))
#define arg_spE0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xD8))
#define arg_spEC (*(f32 *)(sp_frame + 0xDC))
#define arg_spF0 (*(f32 *)(sp_frame + 0xE0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xE4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xE8))
#define arg_spFC (*(f32 *)(sp_frame + 0xEC))
#define arg_sp100 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp10C (*(f32 *)(sp_frame + 0xFC))
#define arg_sp110 (*(f32 *)(sp_frame + 0x100))
#define arg_sp114 (*(f32 *)(sp_frame + 0x104))
#define arg_sp118 (*(f32 *)(sp_frame + 0x108))
#define arg_sp11C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp120 (*(f32 *)(sp_frame + 0x110))
#define arg_sp124 (*(f32 *)(sp_frame + 0x114))
#define arg_sp128 (*(s32 *)(sp_frame + 0x118))
#define arg_sp12C (*(f32 *)(sp_frame + 0x11C))
#define arg_sp130 (*(f32 *)(sp_frame + 0x120))
#define arg_sp134 (*(f32 *)(sp_frame + 0x124))
#define arg_sp138 (*(f32 *)(sp_frame + 0x128))
#define arg_sp13C (*(f32 *)(sp_frame + 0x12C))
#define arg_sp140 (*(f32 *)(sp_frame + 0x130))
#define arg_sp144 (*(f32 *)(sp_frame + 0x134))
#define arg_sp148 (*(f32 *)(sp_frame + 0x138))
#define arg_sp14C (*(f32 *)(sp_frame + 0x13C))
#define arg_sp150 (*(f32 *)(sp_frame + 0x140))
#define arg_sp154 (*(f32 *)(sp_frame + 0x144))
#define arg_sp158 (*(f32 *)(sp_frame + 0x148))
#define arg_sp15C (*(f32 *)(sp_frame + 0x14C))
#define arg_sp160 (*(f32 *)(sp_frame + 0x150))
#define arg_sp164 (*(f32 *)(sp_frame + 0x154))
#define arg_sp170 (*(f32 *)(sp_frame + 0x160))
#define arg_sp174 (*(f32 *)(sp_frame + 0x164))
#define arg_sp178 (*(f32 *)(sp_frame + 0x168))
#define arg_sp17C (*(f32 *)(sp_frame + 0x16C))
#define arg_sp180 (*(f32 *)(sp_frame + 0x170))
#define arg_sp184 (*(f32 *)(sp_frame + 0x174))
#define arg_sp188 (*(f32 *)(sp_frame + 0x178))
#define arg_sp18C (*(f32 *)(sp_frame + 0x17C))
#define arg_sp190 (*(f32 *)(sp_frame + 0x180))
#define arg_sp194 (*(f32 *)(sp_frame + 0x184))
#define arg_sp198 (*(f32 *)(sp_frame + 0x188))
#define arg_sp19C (*(f32 *)(sp_frame + 0x18C))
#define arg_sp1A0 (*(f32 *)(sp_frame + 0x190))
#define arg_sp1F4 (*(f32 *)(sp_frame + 0x1E4))
#define arg_sp248 (*(f32 *)(sp_frame + 0x238))
#define arg_sp29C (*(f32 *)(sp_frame + 0x28C))
#define arg_sp2F0 (*(f32 *)(sp_frame + 0x2E0))
#define arg_sp344 (*(f32 *)(sp_frame + 0x334))
#define arg_sp398 (*(s32 *)(sp_frame + 0x388))
#define arg_sp39C (*(s32 *)(sp_frame + 0x38C))
#define arg_sp3A8 (*(s32 *)(sp_frame + 0x398))
#define arg_sp3AC (*(s32 *)(sp_frame + 0x39C))

    f32 *var_r21;
    f32 *var_r21_2;
    f32 *var_r21_3;
    f32 *var_r22;
    f32 *var_r22_2;
    f32 *var_r22_3;
    f32 *var_r29;
    f32 *var_r29_2;
    f32 *var_r30;
    f32 *var_r30_2;
    f32 *var_r4;
    f32 *var_r5_3;
    f32 *var_r6_3;
    f32 *var_r7_2;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f10;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f30_2;
    f32 var_f31;
    f32 var_f31_2;
    f32 var_f31_3;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f32 var_f8;
    f64 var_f2;
    f64 var_f4;
    u8 *var_r5;
    s32 temp_r0_3;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r25_3;
    s32 temp_r28;
    s32 temp_r3_4;
    s32 temp_r5_2;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r26_3;
    s32 var_r6_2;
    u8 *var_r7;
    s32 var_r9;
    s8 *temp_r11;
    s8 *temp_r11_10;
    s8 *temp_r11_11;
    s8 *temp_r11_12;
    s8 *temp_r11_13;
    s8 *temp_r11_14;
    s8 *temp_r11_2;
    s8 *temp_r11_3;
    s8 *temp_r11_4;
    s8 *temp_r11_5;
    s8 *temp_r11_6;
    s8 *temp_r11_7;
    s8 *temp_r11_8;
    s8 *temp_r11_9;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r4_10;
    s8 *temp_r4_11;
    s8 *temp_r4_12;
    s8 *temp_r4_13;
    s8 *temp_r4_14;
    s8 *temp_r4_15;
    s8 *temp_r4_16;
    s8 *temp_r4_17;
    s8 *temp_r4_18;
    s8 *temp_r4_19;
    s8 *temp_r4_20;
    s8 *temp_r4_21;
    s8 *temp_r4_22;
    s8 *temp_r4_23;
    s8 *temp_r4_24;
    s8 *temp_r4_25;
    s8 *temp_r4_26;
    s8 *temp_r4_27;
    s8 *temp_r4_28;
    s8 *temp_r4_29;
    s8 *temp_r4_2;
    s8 *temp_r4_30;
    s8 *temp_r4_31;
    s8 *temp_r4_32;
    s8 *temp_r4_33;
    s8 *temp_r4_34;
    s8 *temp_r4_35;
    s8 *temp_r4_36;
    s8 *temp_r4_37;
    s8 *temp_r4_38;
    s8 *temp_r4_39;
    s8 *temp_r4_3;
    s8 *temp_r4_40;
    s8 *temp_r4_41;
    s8 *temp_r4_42;
    s8 *temp_r4_43;
    s8 *temp_r4_44;
    s8 *temp_r4_45;
    s8 *temp_r4_46;
    s8 *temp_r4_47;
    s8 *temp_r4_48;
    s8 *temp_r4_49;
    s8 *temp_r4_4;
    s8 *temp_r4_50;
    s8 *temp_r4_51;
    s8 *temp_r4_52;
    s8 *temp_r4_53;
    s8 *temp_r4_54;
    s8 *temp_r4_55;
    s8 *temp_r4_56;
    s8 *temp_r4_57;
    s8 *temp_r4_58;
    s8 *temp_r4_59;
    s8 *temp_r4_5;
    s8 *temp_r4_60;
    s8 *temp_r4_61;
    s8 *temp_r4_62;
    s8 *temp_r4_63;
    s8 *temp_r4_64;
    s8 *temp_r4_65;
    s8 *temp_r4_66;
    s8 *temp_r4_67;
    s8 *temp_r4_68;
    s8 *temp_r4_69;
    s8 *temp_r4_6;
    s8 *temp_r4_70;
    s8 *temp_r4_71;
    s8 *temp_r4_72;
    s8 *temp_r4_73;
    s8 *temp_r4_74;
    s8 *temp_r4_7;
    s8 *temp_r4_8;
    s8 *temp_r4_9;
    s8 var_r5_2;
    u32 var_ctr_2;
    u32 var_r24;
    u32 var_r24_2;
    u32 var_r24_3;
    u32 var_r6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r23;
    u8 temp_r23_2;
    u8 temp_r23_3;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r9;
    u8 var_r0;
    s32 var_r8;
    u8 *temp_r29;

    var_f31 = lbl_803894F0;
    temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    if ((temp_f0 > var_f31) != 0) {
        var_f1 = (*(f32 *)arg0);
        if (var_f1 >= temp_f0) {
            var_f31 = lbl_803894F4;
        } else {
            var_f31 = var_f1 / temp_f0;
        }
    }
    fn_800D9878((s32) &arg_sp138, arg0, arg1);
    *(u32 *)(sp_frame + 0x14C) = *(u32 *)(sp_frame + 0x128);
    *(u32 *)(sp_frame + 0x150) = *(u32 *)(sp_frame + 0x12C);
    var_f30 = lbl_803861C0;
    *(u32 *)(sp_frame + 0x154) = *(u32 *)(sp_frame + 0x130);
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
        var_f30 *= (f32) (arg2 - arg1) / (f32) arg2;
    }
    if (!(var_f30 < lbl_803894F8)) {
        temp_r0 = M2C_FIELD(lbl_803861D8, u8 *, 0x158);
        if (temp_r0 != 0) {
            temp_r4 = M2C_FIELD(lbl_803861D8, u8 *, 0x15A);
            temp_r0_2 = M2C_FIELD(lbl_803861D8, u8 *, 0x159);
            temp_f3 = lbl_8038952C * (f32) temp_r0;
            arg_sp39C = (s32) temp_r0_2;
            temp_f8 = (f32) temp_f3;
            arg_sp398 = 0x43300000;
            arg_sp150 = temp_f3;
            arg_sp158 = lbl_8038952C * (f32) temp_r4;
            arg_sp154 = lbl_8038952C * (f32) temp_r0_2;
            temp_ret = fn_801FFD00(0x43300000U, (u32) temp_r4, (u32) lbl_802D28D8, (u32) lbl_803861D8, arg_sp15C - (M2C_FIELD(lbl_802D28D8, f32 *, 0) - temp_f8), lbl_80389534 * temp_f8);
            temp_f2 = (f32) temp_ret;
            if (temp_f2 < lbl_803894F0) {
                var_f0 = M2C_FIELD(lbl_802D28D8, f32 *, 0) + arg_sp150;
            } else {
                var_f0 = M2C_FIELD(lbl_802D28D8, f32 *, 0) - arg_sp150;
            }
            arg_sp15C = temp_f2 + var_f0;
            /* add `extern f32 fn_801FFD00(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_801FFD00(M2C_BITWISE(u32, temp_ret), (u32) M2C_BITWISE(u64, temp_ret), arg_sp160 - (M2C_FIELD(lbl_802D28D8, f32 *, 4) - arg_sp154), lbl_80389534 * arg_sp154);
            temp_f2_2 = (f32) temp_ret_2;
            if (lbl_803894F0 > temp_f2_2) {
                var_f0_2 = M2C_FIELD(lbl_802D28D8, f32 *, 4) + arg_sp154;
            } else {
                var_f0_2 = M2C_FIELD(lbl_802D28D8, f32 *, 4) - arg_sp154;
            }
            arg_sp160 = temp_f2_2 + var_f0_2;
            temp_f3_2 = (f32) fn_801FFD00(M2C_BITWISE(u32, temp_ret_2), (u32) M2C_BITWISE(u64, temp_ret_2), arg_sp164 - (M2C_FIELD(lbl_802D28D8, f32 *, 8) - arg_sp158), lbl_80389534 * arg_sp158);
            if (temp_f3_2 < lbl_803894F0) {
                var_f0_3 = M2C_FIELD(lbl_802D28D8, f32 *, 8) + arg_sp158;
            } else {
                var_f0_3 = M2C_FIELD(lbl_802D28D8, f32 *, 8) - arg_sp158;
            }
            arg_sp164 = temp_f3_2 + var_f0_3;
            temp_f5 = lbl_8038952C * arg_sp150;
            temp_f0_2 = (f32) fabs(arg_sp15C - M2C_FIELD(lbl_802D28D8, f32 *, 0));
            if (temp_f0_2 > temp_f5) {
                var_f30 *= lbl_803894F4 - ((temp_f0_2 - temp_f5) / (arg_sp150 - temp_f5));
            }
            temp_f5_2 = lbl_8038952C * arg_sp154;
            temp_f0_3 = (f32) fabs(arg_sp160 - M2C_FIELD(lbl_802D28D8, f32 *, 4));
            if (temp_f0_3 > temp_f5_2) {
                var_f30 *= lbl_803894F4 - ((temp_f0_3 - temp_f5_2) / (arg_sp154 - temp_f5_2));
            }
            temp_f5_3 = lbl_8038952C * arg_sp158;
            temp_f0_4 = (f32) fabs(arg_sp164 - M2C_FIELD((lbl_802D28D8 + 4), f32 *, 4));
            if (temp_f0_4 > temp_f5_3) {
                var_f30 *= lbl_803894F4 - ((temp_f0_4 - temp_f5_3) / (arg_sp158 - temp_f5_3));
            }
            if (!(var_f30 < lbl_80389538)) {
                goto block_25;
            }
        } else {
block_25:
            fn_800DA6DC((s32) arg0, (s32) &arg_sp15C);
            M2C_FIELD(lbl_802FA0B0, f32 *, 0x30) = arg_sp15C;
            M2C_FIELD(lbl_802FA0B0, f32 *, 0x34) = arg_sp160;
            M2C_FIELD(lbl_802FA0B0, f32 *, 0x38) = arg_sp164;
            fn_800D7534((s32) lbl_802FA0B0, arg_sp160, arg_sp15C);
            var_f31_2 = -M2C_FIELD(lbl_802FA0B0, f32 *, 0x38);
            fn_800D9760((s32) &arg_sp12C, lbl_803861E0 + 0x88, var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80));
            temp_r6 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
            arg_sp144 = arg_sp12C;
            arg_sp148 = arg_sp130;
            arg_sp14C = arg_sp134;
            if (temp_r6 != 0) {
                var_f1_2 = *(arg0 + temp_r6);
            } else {
                var_f1_2 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
            }
            temp_f3_3 = var_f1_2 * lbl_8038952C;
            temp_f2_3 = (f32) ((f64) arg_sp144 * (f64) temp_f3_3);
            arg_sp144 = temp_f2_3;
            arg_sp148 = (f32) ((f64) arg_sp148 * (f64) temp_f3_3);
            arg_sp14C = (f32) ((f64) arg_sp14C * (f64) temp_f3_3);
            if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 0x10) {
                temp_f4 = lbl_803894F4 - M2C_FIELD(lbl_802FA270, f32 *, 0x38);
                temp_f0_5 = -(temp_f2_3 - lbl_80389534);
                if ((var_f31_2 > temp_f0_5) && (var_f31_2 < temp_f4)) {
                    var_f31_2 = -M2C_FIELD(lbl_802FA270, f32 *, 0x38) + (((var_f31_2 - temp_f0_5) * (temp_f4 + M2C_FIELD(lbl_802FA270, f32 *, 0x38))) / (temp_f4 - temp_f0_5));
                    M2C_FIELD(lbl_802FA0B0, f32 *, 0x38) = (f32) -var_f31_2;
                }
            }
            if ((M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 0x20) && (var_f31_2 < (lbl_803861B4 + lbl_80385518))) {
                var_f5 = lbl_803894F4;
                if (var_f31_2 > lbl_803861B4) {
                    var_f5 -= (var_f31_2 - lbl_803861B4) / lbl_80385518;
                }
                temp_f1 = M2C_FIELD(lbl_803861D8, f32 *, 0x50);
                if (temp_f1 < lbl_8038551C) {
                    var_f5 *= temp_f1 / lbl_8038551C;
                }
                var_f30 *= -((((lbl_80385514 * (f32) lbl_803861D0) + lbl_80385510) * var_f5) - lbl_803894F4);
                if (!(var_f30 < lbl_80389538)) {
                    goto block_39;
                }
            } else {
block_39:
                temp_f2_4 = M2C_FIELD(lbl_803861D8, f32 *, 0x68);
                if (temp_f2_4 != lbl_803894F0) {
                    if (!(var_f31_2 < lbl_803861B8)) {
                        if (var_f31_2 < temp_f2_4) {
                            var_f30 *= (var_f31_2 - lbl_803861B8) / (temp_f2_4 - lbl_803861B8);
                        }
                        goto block_43;
                    }
                } else {
block_43:
                    var_r7 = lbl_803861E0;
                    temp_r29 = M2C_FIELD(var_r7, void **, 0x64);
                    var_r8 = M2C_FIELD(temp_r29, u8 *, 0x34);
                    if (var_r8 > 1U) {
                        temp_r5 = M2C_FIELD(lbl_803861D8, u8 *, 0x1AA);
                        temp_r9 = M2C_FIELD(temp_r29, u8 *, 0x35);
                        arg_sp3AC = (s32) temp_r5;
                        var_f2 = lbl_80389508;
                        arg_sp3A8 = 0x43300000;
                        temp_f6 = M2C_FIELD(temp_r29, f32 *, 0x20);
                        var_f4 = M2C_BITWISE(f64, arg_sp3A8);
                        var_f3 = M2C_FIELD(temp_r29, f32 *, 0x24);
                        temp_f0_6 = (f32) temp_r5 + (((*(f32 *)arg0) * (f32) M2C_FIELD(var_r7, u8 *, 0x84)) + (f32) M2C_FIELD(arg0, u8 *, 6));
                        var_f28 = var_f3 * (f32) ((s32) ((s32) temp_f0_6 % var_r8) / (s32) temp_r9);
                        var_f27 = var_f28 + var_f3;
                        var_f31_3 = temp_f6 * (f32) (((s32) temp_f0_6 % var_r8) % temp_r9);
                        var_f29 = var_f31_3 + temp_f6;
                    } else {
                        var_f3 = lbl_80389528;
                        var_f28 = lbl_803894F0;
                        var_f4 = (f64) (f32) M2C_FIELD(var_r7, u8 *, 0x86);
                        var_f31_3 = var_f28;
                        var_f2 = (f64) ((f32) var_f4 * ((M2C_FIELD(temp_r29, f32 *, 0x20) * (f32) M2C_FIELD(temp_r29, u8 *, 0x31)) / var_f3));
                        var_f29 = (f32) var_f2 / var_f3;
                        var_f27 = ((f32) M2C_FIELD(var_r7, u8 *, 0x87) * ((M2C_FIELD(temp_r29, f32 *, 0x24) * (f32) M2C_FIELD(temp_r29, u8 *, 0x33)) / var_f3)) / var_f3;
                    }
                    temp_r6_2 = M2C_FIELD(var_r7, u8 *, 0x70);
                    var_r0 = 0;
                    if ((temp_r6_2 != 0) && (M2C_FIELD(var_r7, f32 *, 0x6C) != lbl_803894F0)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        temp_r6_3 = temp_r6_2 + 1;
                        var_r8 = (s32) (arg1 + *((u8 *)arg0 + 8 + M2C_FIELD(lbl_803861DC, u8 *, 0x55))) % temp_r6_3;
                        if (temp_r6_3 <= 2) {
                            var_r5 = arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r8 * 4));
                        } else {
                            var_r6 = var_r8 / 11U;
                            var_r7 = (u8 *)lbl_803861E4;
                            if ((s32) var_r8 >= 0xB) {
                                temp_r5_2 = var_r8 / 88;
                                temp_r0_3 = var_r6 * -0xB;
                                var_ctr = temp_r5_2;
                                if (temp_r5_2 != 0) {
                                    do {
                                        var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
var_r7 = (u8 *)*(u32 **)var_r7;
                                        var_ctr -= 1;
                                    } while (var_ctr != 0);
                                    var_r6 &= 7;
                                    if (var_r6 != 0) {
                                        goto block_56;
                                    }
                                } else {
block_56:
                                    var_ctr_2 = var_r6;
                                    do {
                                        var_r7 = (u8 *)*(u32 **)var_r7;
                                        var_ctr_2 -= 1;
                                    } while (var_ctr_2 != 0);
                                }
                                var_r8 += temp_r0_3;
                            }
                            var_r5 = var_r7 + ((var_r8 * 4) + 0x9E);
                        }
                    } else {
                        var_r5 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57);
                    }
                    var_r6_2 = 0x43300000;
                    arg_sp128 = *var_r5;
                    var_r5_2 = (s8) ((f32) (u8) arg_sp128 * var_f30);
                    arg_sp128 = var_r5_2;
                    if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                        var_r5_2 = (s8) (u8) var_r5_2;
                        var_r7 = (u8 *)(s32)(u8)(s16)arg_sp128;
                        temp_r8 = (u8) arg_sp128 * M2C_FIELD(&lbl_803861C4, u8 *, 1);
                        arg_sp128 = (s8) ((s32) ((u8) arg_sp128 * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                        var_r8 = (u8) (temp_r8 >> 8);
                        arg_sp128 = var_r8;
                        var_r6_2 = (s32) ((s32)var_r7 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8;
                        arg_sp128 = (s8) var_r6_2;
                        arg_sp128 = (s8) ((s32) (var_r5_2 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
                    }
                    if ((u8) arg_sp128 != 0) {
                        if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 8) {
                            fn_800D6CA0(lbl_803861DC, lbl_803861D8, (s32) var_r5_2, var_r6_2, var_r7, (s32) var_r8, (f32) lbl_80389510, (f32) var_f2, var_f3, (f32) var_f4, (f32) lbl_80389510);
                        }
                        temp_r0_4 = M2C_FIELD(lbl_803861E0, u8 *, 0x71);
                        switch (temp_r0_4) {        /* irregular */
                        case 1:
                            fn_800D9E0C((s32) arg0, (s32) arg1, (s32) &arg_sp170, arg_sp144, arg_sp148);
                            fn_8018898C((s32) lbl_80212980, 0U);
                            arg_sp118 = var_f31_3;
                            temp_r4_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp114 = var_f28;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_2 + 1);
                            *temp_r4_2 = 0x80;
                            arg_sp104 = var_f29;
                            temp_r4_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_3 + 2);
                            *(s16 *)temp_r4_3 = 4;
                            temp_r4_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp124 = arg_sp170;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_4 + 4);
                            *(u32 *)temp_r4_4 = *(u32 *)&(arg_sp124);
                            arg_sp120 = arg_sp174;
                            temp_r4_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp11C = arg_sp178;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_5 + 4);
                            *(u32 *)temp_r4_5 = *(u32 *)&(arg_sp120);
                            temp_r4_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_6 + 4);
                            *(u32 *)temp_r4_6 = *(u32 *)&(arg_sp11C);
                            temp_r4_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_7 + 4);
                            *(s32 *)temp_r4_7 = arg_sp128;
                            temp_r4_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_8 + 4);
                            *(u32 *)temp_r4_8 = *(u32 *)&(arg_sp118);
                            temp_r4_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_9 + 4);
                            *(u32 *)temp_r4_9 = *(u32 *)&(arg_sp114);
                            temp_r4_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp110 = arg_sp17C;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_10 + 4);
                            *(u32 *)temp_r4_10 = *(u32 *)&(arg_sp110);
                            arg_sp10C = arg_sp180;
                            temp_r4_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp108 = arg_sp184;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_11 + 4);
                            *(u32 *)temp_r4_11 = *(u32 *)&(arg_sp10C);
                            temp_r4_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_12 + 4);
                            *(u32 *)temp_r4_12 = *(u32 *)&(arg_sp108);
                            temp_r4_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_13 + 4);
                            *(s32 *)temp_r4_13 = arg_sp128;
                            temp_r4_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_14 + 4);
                            *(u32 *)temp_r4_14 = *(u32 *)&(arg_sp104);
                            arg_sp100 = var_f28;
                            temp_r4_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spF0 = var_f29;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_15 + 4);
                            *(u32 *)temp_r4_15 = *(u32 *)&(arg_sp100);
                            temp_r4_16 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spFC = arg_sp188;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_16 + 4);
                            *(u32 *)temp_r4_16 = *(u32 *)&(arg_spFC);
                            arg_spF8 = arg_sp18C;
                            temp_r4_17 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spF4 = arg_sp190;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_17 + 4);
                            *(u32 *)temp_r4_17 = *(u32 *)&(arg_spF8);
                            arg_spEC = var_f27;
                            temp_r4_18 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spDC = var_f31_3;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_18 + 4);
                            *(u32 *)temp_r4_18 = *(u32 *)&(arg_spF4);
                            arg_spD8 = var_f27;
                            temp_r4_19 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_19 + 4);
                            *(s32 *)temp_r4_19 = arg_sp128;
                            temp_r4_20 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_20 + 4);
                            *(u32 *)temp_r4_20 = *(u32 *)&(arg_spF0);
                            temp_r4_21 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_21 + 4);
                            *(u32 *)temp_r4_21 = *(u32 *)&(arg_spEC);
                            temp_r4_22 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spE8 = arg_sp194;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_22 + 4);
                            *(u32 *)temp_r4_22 = *(u32 *)&(arg_spE8);
                            arg_spE4 = arg_sp198;
                            temp_r4_23 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_spE0 = arg_sp19C;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_23 + 4);
                            *(u32 *)temp_r4_23 = *(u32 *)&(arg_spE4);
                            temp_r4_24 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_24 + 4);
                            *(u32 *)temp_r4_24 = *(u32 *)&(arg_spE0);
                            temp_r4_25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_25 + 4);
                            *(s32 *)temp_r4_25 = arg_sp128;
                            temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 4);
                            *(u32 *)temp_r3 = *(u32 *)&(arg_spDC);
                            temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 4);
                            *(u32 *)temp_r3_2 = *(u32 *)&(arg_spD8);
                            break;
                        case 4:
                            fn_8018898C((s32) lbl_802FA0B0, 0U);
                            var_r30 = &arg_sp344;
                            var_r29 = &arg_sp2F0;
                            temp_r23 = M2C_FIELD(lbl_803861E0, u8 *, 0x79);
                            var_r21 = var_r30;
                            var_r22 = var_r29;
                            var_r24 = 0;
                            temp_r25 = 0x10000 / (s32) temp_r23;
                            var_r26 = 0;
loop_71:
                            if (var_r26 < (s32) temp_r23) {
                                *var_r21 = fn_8015F068(var_r24);
                                *var_r22 = fn_8015EFD0((s32) var_r24);
                                var_r24 += temp_r25;
                                var_r21 += 4;
                                var_r22 += 4;
                                var_r26 += 1;
                                goto loop_71;
                            }
                            var_f10 = var_f31_3;
                            (&arg_sp344)[temp_r23] = arg_sp344;
                            (&arg_sp2F0)[temp_r23] = arg_sp2F0;
                            if (arg_sp14C < arg_sp144) {
                                var_f6 = arg_sp144 - arg_sp14C;
                            } else {
                                var_f6 = lbl_803894F0;
                            }
                            if (arg_sp148 > arg_sp14C) {
                                var_f7 = arg_sp148 - arg_sp14C;
                            } else {
                                var_f7 = lbl_803894F0;
                            }
                            temp_r7 = temp_r23 + 1;
                            temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 1);
                            *temp_r3_3 = 0x98;
                            temp_r4_26 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_26 + 2);
                            *(s16 *)temp_r4_26 = (s16) ((temp_r7 * 2) & 0xFFFE);
                            var_ctr_3 = temp_r7;
                            if (temp_r7 > 0) {
                                do {
                                    temp_f1_2 = *var_r30;
                                    var_r30 += 4;
                                    temp_f0_7 = *var_r29;
                                    var_r29 += 4;
                                    arg_spCC = lbl_803894F0;
                                    temp_r4_27 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_spD4 = arg_sp144 * temp_f1_2;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_27 + 4);
                                    arg_spD0 = arg_sp148 * temp_f0_7;
                                    *(u32 *)temp_r4_27 = *(u32 *)&(arg_spD4);
                                    arg_spC8 = var_f10;
                                    temp_r4_28 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_spB4 = var_f10;
                                    var_f10 += var_f29 - var_f31_3;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_28 + 4);
                                    *(u32 *)temp_r4_28 = *(u32 *)&(arg_spD0);
                                    arg_spC4 = var_f28;
                                    temp_r4_29 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_spC0 = var_f6 * temp_f1_2;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_29 + 4);
                                    *(u32 *)temp_r4_29 = *(u32 *)&(arg_spCC);
                                    arg_spBC = var_f7 * temp_f0_7;
                                    temp_r4_30 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_spB8 = lbl_803894F0;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_30 + 4);
                                    *(s32 *)temp_r4_30 = arg_sp128;
                                    arg_spB0 = var_f27;
                                    temp_r4_31 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_31 + 4);
                                    *(u32 *)temp_r4_31 = *(u32 *)&(arg_spC8);
                                    temp_r4_32 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_32 + 4);
                                    *(u32 *)temp_r4_32 = *(u32 *)&(arg_spC4);
                                    temp_r4_33 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_33 + 4);
                                    *(u32 *)temp_r4_33 = *(u32 *)&(arg_spC0);
                                    temp_r4_34 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_34 + 4);
                                    *(u32 *)temp_r4_34 = *(u32 *)&(arg_spBC);
                                    temp_r4_35 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_35 + 4);
                                    *(u32 *)temp_r4_35 = *(u32 *)&(arg_spB8);
                                    temp_r4_36 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_36 + 4);
                                    *(s32 *)temp_r4_36 = arg_sp128;
                                    temp_r4_37 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_37 + 4);
                                    *(u32 *)temp_r4_37 = *(u32 *)&(arg_spB4);
                                    temp_r4_38 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_38 + 4);
                                    *(u32 *)temp_r4_38 = *(u32 *)&(arg_spB0);
                                    var_ctr_3 -= 1;
                                } while (var_ctr_3 != 0);
                            }
                            break;
                        case 6:
                            fn_8018898C((s32) lbl_802FA0B0, 0U);
                            temp_r23_2 = M2C_FIELD(lbl_803861E0, u8 *, 0x79);
                            var_r21_2 = &arg_sp29C;
                            var_r22_2 = &arg_sp248;
                            var_r24_2 = 0;
                            temp_r25_2 = 0x10000 / (s32) temp_r23_2;
                            var_r26_2 = 0;
                            temp_r28 = (s32) ((temp_r23_2 >> 0x1FU) + temp_r23_2) >> 1;
loop_84:
                            if (var_r26_2 < (s32) temp_r23_2) {
                                *var_r21_2 = fn_8015F068(var_r24_2);
                                *var_r22_2 = fn_8015EFD0((s32) var_r24_2);
                                var_r24_2 += temp_r25_2;
                                var_r21_2 += 4;
                                var_r22_2 += 4;
                                var_r26_2 += 1;
                                goto loop_84;
                            }
                            temp_r3_4 = temp_r23_2 + 1;
                            var_f27_2 = var_f28;
                            temp_f28 = (var_f27 - var_f28) / (f32) temp_r28;
                            (&arg_sp29C)[temp_r23_2] = arg_sp29C;
                            var_r6_3 = &arg_sp29C;
                            var_r7_2 = &arg_sp248;
                            (&arg_sp248)[temp_r23_2] = arg_sp248;
                            var_r9 = 0;
loop_89:
                            if (var_r9 < temp_r28) {
                                temp_f0_8 = M2C_FIELD(var_r6_3, f32 *, 0);
                                var_f30_2 = var_f31_3;
                                temp_r11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                var_r4 = &arg_sp248;
                                temp_f2_5 = M2C_FIELD(var_r6_3, f32 *, 4);
                                var_r5_3 = &arg_sp29C;
                                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11 + 1);
                                *temp_r11 = 0x98;
                                temp_r11_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_2 + 2);
                                *(s16 *)temp_r11_2 = (s16) (temp_r3_4 * 2);
                                var_ctr_4 = temp_r3_4;
                                if (temp_r3_4 > 0) {
                                    do {
                                        temp_f0_9 = *var_r5_3;
                                        var_r5_3 += 4;
                                        temp_f2_6 = *var_r4;
                                        var_r4 += 4;
                                        arg_spA4 = arg_sp14C * M2C_FIELD(var_r7_2, f32 *, 0);
                                        temp_r11_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        arg_spAC = arg_sp144 * temp_f0_8 * temp_f0_9;
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_3 + 4);
                                        arg_spA8 = arg_sp148 * temp_f0_8 * temp_f2_6;
                                        *(u32 *)temp_r11_3 = *(u32 *)&(arg_spAC);
                                        arg_spA0 = var_f30_2;
                                        temp_r11_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        arg_sp8C = var_f30_2;
                                        var_f30_2 += (var_f29 - var_f31_3) / (f32) temp_r23_2;
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_4 + 4);
                                        *(u32 *)temp_r11_4 = *(u32 *)&(arg_spA8);
                                        arg_sp9C = var_f27_2;
                                        temp_r11_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        arg_sp98 = arg_sp144 * temp_f2_5 * temp_f0_9;
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_5 + 4);
                                        *(u32 *)temp_r11_5 = *(u32 *)&(arg_spA4);
                                        arg_sp94 = arg_sp148 * temp_f2_5 * temp_f2_6;
                                        temp_r11_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        arg_sp90 = arg_sp14C * M2C_FIELD(var_r7_2, f32 *, 4);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_6 + 4);
                                        *(s32 *)temp_r11_6 = arg_sp128;
                                        arg_sp88 = var_f27_2 + temp_f28;
                                        temp_r11_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_7 + 4);
                                        *(u32 *)temp_r11_7 = *(u32 *)&(arg_spA0);
                                        temp_r11_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_8 + 4);
                                        *(u32 *)temp_r11_8 = *(u32 *)&(arg_sp9C);
                                        temp_r11_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_9 + 4);
                                        *(u32 *)temp_r11_9 = *(u32 *)&(arg_sp98);
                                        temp_r11_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_10 + 4);
                                        *(u32 *)temp_r11_10 = *(u32 *)&(arg_sp94);
                                        temp_r11_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_11 + 4);
                                        *(u32 *)temp_r11_11 = *(u32 *)&(arg_sp90);
                                        temp_r11_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_12 + 4);
                                        *(s32 *)temp_r11_12 = arg_sp128;
                                        temp_r11_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_13 + 4);
                                        *(u32 *)temp_r11_13 = *(u32 *)&(arg_sp8C);
                                        temp_r11_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r11_14 + 4);
                                        *(u32 *)temp_r11_14 = *(u32 *)&(arg_sp88);
                                        var_ctr_4 -= 1;
                                    } while (var_ctr_4 != 0);
                                }
                                var_f27_2 += temp_f28;
                                var_r6_3 += 4;
                                var_r7_2 += 4;
                                var_r9 += 1;
                                goto loop_89;
                            }
                            break;
                        case 5:
                            fn_8018898C((s32) lbl_802FA0B0, 0U);
                            var_r29_2 = &arg_sp1F4;
                            var_r30_2 = &arg_sp1A0;
                            temp_r23_3 = M2C_FIELD(lbl_803861E0, u8 *, 0x79);
                            var_r21_3 = var_r29_2;
                            var_r22_3 = var_r30_2;
                            var_r24_3 = 0;
                            temp_r25_3 = 0x10000 / (s32) temp_r23_3;
                            var_r26_3 = 0;
loop_94:
                            if (var_r26_3 < (s32) temp_r23_3) {
                                *var_r21_3 = fn_8015F068(var_r24_3);
                                *var_r22_3 = fn_8015EFD0((s32) var_r24_3);
                                var_r24_3 += temp_r25_3;
                                var_r21_3 += 4;
                                var_r22_3 += 4;
                                var_r26_3 += 1;
                                goto loop_94;
                            }
                            var_f3_2 = lbl_803894F0;
                            (&arg_sp1F4)[temp_r23_3] = arg_sp1F4;
                            (&arg_sp1A0)[temp_r23_3] = arg_sp1A0;
                            if (arg_sp14C < var_f3_2) {
                                var_f3_2 = -arg_sp14C;
                            }
                            temp_r7_2 = temp_r23_3 + 1;
                            temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            var_f8 = var_f31_3;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 1);
                            *temp_r3_5 = 0x98;
                            temp_r4_39 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_39 + 2);
                            *(s16 *)temp_r4_39 = (s16) ((temp_r7_2 * 2) & 0xFFFE);
                            var_ctr_5 = temp_r7_2;
                            if (temp_r7_2 > 0) {
                                do {
                                    temp_f1_3 = *var_r29_2;
                                    var_r29_2 += 4;
                                    temp_f0_10 = *var_r30_2;
                                    var_r30_2 += 4;
                                    temp_f1_4 = arg_sp144 * temp_f1_3;
                                    temp_f0_11 = arg_sp148 * temp_f0_10;
                                    arg_sp7C = var_f3_2 + arg_sp14C;
                                    temp_r4_40 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_sp84 = temp_f1_4;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_40 + 4);
                                    arg_sp80 = temp_f0_11;
                                    *(u32 *)temp_r4_40 = *(u32 *)&(arg_sp84);
                                    arg_sp78 = var_f8;
                                    temp_r4_41 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_sp64 = var_f8;
                                    var_f8 += (var_f29 - var_f31_3) / (f32) temp_r23_3;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_41 + 4);
                                    *(u32 *)temp_r4_41 = *(u32 *)&(arg_sp80);
                                    arg_sp74 = var_f28;
                                    temp_r4_42 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_sp70 = temp_f1_4;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_42 + 4);
                                    *(u32 *)temp_r4_42 = *(u32 *)&(arg_sp7C);
                                    arg_sp6C = temp_f0_11;
                                    temp_r4_43 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    arg_sp68 = var_f3_2 - arg_sp14C;
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_43 + 4);
                                    *(s32 *)temp_r4_43 = arg_sp128;
                                    arg_sp60 = var_f27;
                                    temp_r4_44 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_44 + 4);
                                    *(u32 *)temp_r4_44 = *(u32 *)&(arg_sp78);
                                    temp_r4_45 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_45 + 4);
                                    *(u32 *)temp_r4_45 = *(u32 *)&(arg_sp74);
                                    temp_r4_46 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_46 + 4);
                                    *(u32 *)temp_r4_46 = *(u32 *)&(arg_sp70);
                                    temp_r4_47 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_47 + 4);
                                    *(u32 *)temp_r4_47 = *(u32 *)&(arg_sp6C);
                                    temp_r4_48 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_48 + 4);
                                    *(u32 *)temp_r4_48 = *(u32 *)&(arg_sp68);
                                    temp_r4_49 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_49 + 4);
                                    *(s32 *)temp_r4_49 = arg_sp128;
                                    temp_r4_50 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_50 + 4);
                                    *(u32 *)temp_r4_50 = *(u32 *)&(arg_sp64);
                                    temp_r4_51 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                                    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_51 + 4);
                                    *(u32 *)temp_r4_51 = *(u32 *)&(arg_sp60);
                                    var_ctr_5 -= 1;
                                } while (var_ctr_5 != 0);
                            }
                            break;
                        default:
                            arg_sp148 *= M2C_FIELD(temp_r29, f32 *, 0x28);
                            fn_8018898C((s32) lbl_802FA0B0, 0U);
                            temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            temp_f3_4 = -arg_sp144;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 1);
                            *temp_r3_6 = 0x80;
                            arg_sp5C = temp_f3_4;
                            temp_r4_52 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp58 = arg_sp148;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_52 + 2);
                            *(s16 *)temp_r4_52 = 4;
                            arg_sp54 = lbl_803894F0;
                            temp_r4_53 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp50 = var_f31_3;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_53 + 4);
                            *(u32 *)temp_r4_53 = *(u32 *)&(arg_sp5C);
                            arg_sp4C = var_f28;
                            temp_r4_54 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp48 = arg_sp144;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_54 + 4);
                            *(u32 *)temp_r4_54 = *(u32 *)&(arg_sp58);
                            arg_sp44 = arg_sp148;
                            temp_r4_55 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp40 = lbl_803894F0;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_55 + 4);
                            *(u32 *)temp_r4_55 = *(u32 *)&(arg_sp54);
                            arg_sp3C = var_f29;
                            temp_r4_56 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_56 + 4);
                            *(s32 *)temp_r4_56 = arg_sp128;
                            temp_r4_57 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_57 + 4);
                            *(u32 *)temp_r4_57 = *(u32 *)&(arg_sp50);
                            temp_r4_58 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_58 + 4);
                            *(u32 *)temp_r4_58 = *(u32 *)&(arg_sp4C);
                            temp_r4_59 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_59 + 4);
                            *(u32 *)temp_r4_59 = *(u32 *)&(arg_sp48);
                            temp_r4_60 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_60 + 4);
                            *(u32 *)temp_r4_60 = *(u32 *)&(arg_sp44);
                            temp_r4_61 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_61 + 4);
                            *(u32 *)temp_r4_61 = *(u32 *)&(arg_sp40);
                            temp_r4_62 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_62 + 4);
                            *(s32 *)temp_r4_62 = arg_sp128;
                            temp_r4_63 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_63 + 4);
                            *(u32 *)temp_r4_63 = *(u32 *)&(arg_sp3C);
                            temp_f2_7 = -arg_sp148;
                            arg_sp38 = var_f28;
                            temp_r4_64 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp34 = arg_sp144;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_64 + 4);
                            *(u32 *)temp_r4_64 = *(u32 *)&(arg_sp38);
                            arg_sp30 = temp_f2_7;
                            temp_r4_65 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp2C = lbl_803894F0;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_65 + 4);
                            *(u32 *)temp_r4_65 = *(u32 *)&(arg_sp34);
                            arg_sp28 = var_f29;
                            temp_r4_66 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp24 = var_f27;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_66 + 4);
                            *(u32 *)temp_r4_66 = *(u32 *)&(arg_sp30);
                            arg_sp20 = temp_f3_4;
                            temp_r4_67 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp1C = temp_f2_7;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_67 + 4);
                            *(u32 *)temp_r4_67 = *(u32 *)&(arg_sp2C);
                            arg_sp18 = lbl_803894F0;
                            temp_r4_68 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            arg_sp14 = var_f31_3;
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_68 + 4);
                            *(s32 *)temp_r4_68 = arg_sp128;
                            arg_sp10 = var_f27;
                            temp_r4_69 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_69 + 4);
                            *(u32 *)temp_r4_69 = *(u32 *)&(arg_sp28);
                            temp_r4_70 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_70 + 4);
                            *(u32 *)temp_r4_70 = *(u32 *)&(arg_sp24);
                            temp_r4_71 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_71 + 4);
                            *(u32 *)temp_r4_71 = *(u32 *)&(arg_sp20);
                            temp_r4_72 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_72 + 4);
                            *(u32 *)temp_r4_72 = *(u32 *)&(arg_sp1C);
                            temp_r4_73 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_73 + 4);
                            *(u32 *)temp_r4_73 = *(u32 *)&(arg_sp18);
                            temp_r4_74 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_74 + 4);
                            *(s32 *)temp_r4_74 = arg_sp128;
                            temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
                            *(u32 *)temp_r3_7 = *(u32 *)&(arg_sp14);
                            temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
                            *(u32 *)temp_r3_8 = *(u32 *)&(arg_sp10);
                            break;
                        }
                        lbl_803861D0 += 1;
                        if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 8) {
                            temp_f2_8 = -M2C_FIELD(lbl_802FA0B0, f32 *, 0x38);
                            fn_800D6B68(lbl_803861DC, temp_f2_8 + (f32) (s8) M2C_FIELD(lbl_803861E0, u8 *, 0xEF), temp_f2_8);
                        }
                    }
                }
            }
        }
    }
}

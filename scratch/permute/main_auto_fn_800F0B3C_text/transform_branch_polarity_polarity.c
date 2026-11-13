#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025B278;
__declspec(section ".data") extern M2C_UNK lbl_8025B2CC;
extern f32 lbl_803861C0;
extern f32 lbl_80386270;
extern void *lbl_80386AF0;
extern const s32 lbl_80389930;
extern f32 lbl_80389940;
extern const f32 lbl_8038998C;
extern f32 lbl_80389998;
extern f32 lbl_8038999C;
extern const f32 lbl_803899A0;
extern f32 lbl_8038B6D8;
extern f32 lbl_8038B6DC;
extern f32 lbl_8038B6E0;
extern f32 lbl_8038B6E4;

u32 fn_800F0B3C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp64;
    s32 sp60;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    u8 *unksp37;
    u8 *unksp3B;
    u8 *unksp3F;
    u8 *unksp3E;
    u8 *unksp3D;
    s32 sp3C;                                       /* compiler-managed */
    s32 sp38;
    s32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f28;
    f32 var_f8;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_r25;
    s32 var_r3;
    s8 *temp_r5;
    s8 *temp_r5_10;
    s8 *temp_r5_11;
    s8 *temp_r5_12;
    s8 *temp_r5_13;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r5_4;
    s8 *temp_r5_5;
    s8 *temp_r5_6;
    s8 *temp_r5_7;
    s8 *temp_r5_8;
    s8 *temp_r5_9;
    s8 *temp_r6;
    u32 temp_r3;
    u8 *var_r26;

    sp3C = lbl_80389930;
    if ((u32) (M2C_FIELD(arg0, s32 *, 8) + 0x10000) == 0xFFFF) {
        goto block_2;
    }
    sp3C = (s8) ((s32) ((sp3C & 0xFF) * (u8) M2C_FIELD(arg0, s32 *, 8)) >> 8);
    unksp3D = (unsigned char *) ((s8) ((s32) ((u32) unksp3D * M2C_FIELD(arg0, u8 *, 9)) >> 8));
    unksp3E = (unsigned char *) ((s8) ((s32) ((u32) unksp3E * M2C_FIELD(arg0, u8 *, 0xA)) >> 8));
    unksp3F = (unsigned char *) ((s8) ((s32) ((u32) unksp3F * M2C_FIELD(arg0, u8 *, 0xB)) >> 8));
block_2:
    var_f28 = -M2C_FIELD(arg0, f32 *, 0x18);
    sp48 = lbl_8038B6D8;
    sp4C = lbl_8038B6DC;
    temp_f29 = lbl_80386270;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x24) * fn_8015F068((s32) (lbl_80389998 * M2C_FIELD(arg0, f32 *, 0x30)));
    sp40 = lbl_8038B6E0;
    sp44 = lbl_8038B6E4;
    sp4C = temp_f29 * temp_f1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x24) * fn_8015EFD0((s32) (lbl_80389998 * M2C_FIELD(arg0, f32 *, 0x30)));
    sp8 = (s32) sp3C;
    var_r26 = (unsigned char *) (arg0 + 0x24);
    temp_f25 = lbl_8038998C;
    temp_f26 = lbl_8038999C;
    temp_f27 = lbl_803899A0;
    sp44 = temp_f29 * temp_f0;
    var_r25 = 0;
    temp_f31 = lbl_80389998;
    goto loop_10;
block_3:
    sp38 = (s32) sp3C;
    sp34 = (s32) sp3C;
    if (!(var_r25 != 0)) {
        return temp_r3;
    }
        goto block_5;
        }
        unksp3B = 0;
        block_5:
        if (var_r25 != (s32) (M2C_FIELD(arg0, u32 *, 0x14) - 2)) {
        goto block_7;
        }
        unksp37 = 0;
        block_7:
        sp64 = (s32) unksp37;
        sp60 = 0x43300000;
        sp48 = sp4C;
        sp40 = sp44;
        unksp3B = (unsigned char *) ((s8) ((f32)(u32) unksp3B * lbl_803861C0));
        unksp37 = (unsigned char *) ((s8) ((f32)(u32) unksp37 * lbl_803861C0));
        sp4C = temp_f29 * (M2C_FIELD(var_r26, f32 *, 0x14) * fn_8015F068((s32) (temp_f31 * M2C_FIELD(var_r26, f32 *, 0x20))));
        temp_r5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        temp_f0_2 = M2C_FIELD(var_r26, f32 *, 0x14) * fn_8015EFD0((s32) (temp_f31 * M2C_FIELD(var_r26, f32 *, 0x20)));
        var_f8 = lbl_80389940;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5 + 1);
        var_r3 = 0;
        *temp_r5 = 0x98;
        temp_f5 = temp_f29 * temp_f0_2;
        sp44 = temp_f5;
        temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 2);
        *temp_r6 = 0x2A;
        var_ctr = 0x15;
        loop_8:
        temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp2C = M2C_FIELD(var_r26, f32 *, 4);
        temp_f6 = M2C_FIELD(var_r26, f32 *, 0);
        sp24 = var_f8;
        sp20 = var_f28;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 4);
        temp_r4 = (var_r3 % 20) * 4;
        temp_f2 = *((u8 *)&temp_r4 + lbl_8025B278);
        temp_f4 = *((u8 *)&lbl_8025B2CC + temp_r4);
        sp30 = (temp_f6 * temp_f2) + sp48;
        sp28 = (temp_f6 * temp_f4) + sp40;
        *temp_r5_2 = sp30;
        temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 4);
        *temp_r5_3 = sp2C;
        temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 4);
        *temp_r5_4 = sp28;
        temp_r5_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_5 + 4);
        *temp_r5_5 = sp38;
        temp_r5_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_6 + 4);
        *temp_r5_6 = sp24;
        temp_r5_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_7 + 4);
        *temp_r5_7 = sp20;
        temp_f6_2 = M2C_FIELD(var_r26, f32 *, 0x14);
        temp_r5_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp18 = M2C_FIELD(var_r26, f32 *, 0x18);
        sp1C = (temp_f6_2 * temp_f2) + sp4C;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_8 + 4);
        sp14 = (temp_f6_2 * temp_f4) + temp_f5;
        *temp_r5_8 = sp1C;
        temp_r5_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_9 + 4);
        *temp_r5_9 = sp18;
        temp_r5_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_10 + 4);
        *temp_r5_10 = sp14;
        temp_f0_3 = var_f28 + temp_f25;
        *((s32 *) &sp10) = var_f8;
        var_f8 += temp_f26;
        temp_r5_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        var_f28 += temp_f27;
        *((s32 *) &spC) = temp_f0_3;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_11 + 4);
        var_r3 += 1;
        *temp_r5_11 = sp34;
        temp_r5_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_12 + 4);
        *temp_r5_12 = sp10;
        temp_r5_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_13 + 4);
        *temp_r5_13 = spC;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_8;
        }
        var_f28 -= temp_f27;
        var_r25 += 1;
        var_r26 += 0x14;
        loop_10:
        temp_r3 = M2C_FIELD(arg0, u32 *, 0x14);
        if (var_r25 < (s32) (temp_r3 - 1)) {
        goto block_3;
}

#include "types.h"

extern M2C_UNK fn_11_3E04C(); /* extern */
extern M2C_UNK fn_11_3E3D4();                              /* extern */
extern M2C_UNK fn_11_3E51C();                        /* extern */
extern M2C_UNK fn_11_3E554();                        /* extern */
extern M2C_UNK fn_80011C68();          /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EB0;
__declspec(section ".data") extern f32 lbl_11_rodata_EE4;
__declspec(section ".data") extern f32 lbl_11_rodata_EE8;
__declspec(section ".data") extern f32 lbl_11_rodata_EEC;
__declspec(section ".data") extern f32 lbl_11_rodata_EF0;
__declspec(section ".data") extern f32 lbl_11_rodata_EF4;
__declspec(section ".data") extern f32 lbl_11_rodata_EF8;
__declspec(section ".data") extern f32 lbl_11_rodata_EFC;

void fn_11_190BC(u8 *arg0) {
    u8 sp_frame[976] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x50))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x40))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x30))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f30_6;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_ret;
    f32 var_f31;
    f32 var_f31_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u32 temp_ret_2;
    u8 *temp_r3;
    u8 *temp_r3_2;

    if (lbl_11_rodata_E90 == M2C_FIELD(arg0, f32 *, 0x124)) {
        goto block_2;
    }
    fn_11_3E3D4();
block_2:
    if (!(M2C_FIELD(arg0, f32 *, 0x1A8) < lbl_11_rodata_E90)) {
        goto block_17;
    }
    fn_8015D214((s32) (arg0 + 0x40));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1A8);
    if (!(temp_f1 > lbl_11_rodata_E98)) {
        goto block_6;
    }
    if (!(temp_f1 <= lbl_11_rodata_E90)) {
        goto block_6;
    }
    temp_f29 = lbl_11_rodata_E90 - fn_8015F068((s32) (lbl_11_rodata_EEC * temp_f1));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_E98, (s32) &lbl_11_rodata_E90);
    temp_ret = fn_8015F068((s32) (lbl_11_rodata_EF4 * M2C_FIELD(arg0, f32 *, 0x1A8)));
    temp_f1_2 = -temp_ret;
    temp_ret_2 = fn_8015D2A4((u32) (s32) (lbl_11_rodata_EF0 * temp_f1_2), (u32) (*( u64 *)(void *)&(temp_ret)), temp_f1_2);
    fn_8015D8DC(temp_ret_2, (s32) (u32) (u64) temp_ret_2);
block_6:
    fn_8015D25C(&arg_sp10);
    fn_80011C68(&arg_sp50, &arg_sp10);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x1A8);
    if (!(temp_f1_3 > lbl_11_rodata_E98)) {
        goto block_12;
    }
    if (!(temp_f1_3 <= lbl_11_rodata_E90)) {
        goto block_12;
    }
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f31) {
        goto block_10;
    }
    fn_80162108();
    goto block_11;
block_10:
    fn_801621B0(0x635, (s32) temp_r4);
block_11:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    goto block_13;
block_12:
    fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), 0, 0, 0, 0);
block_13:
    fn_80093594((s32) &arg_sp80, (s32) (arg0 + 0x2B4), (s32) (arg0 + 0x1DC), M2C_FIELD(arg0, void **, 0x1AC));
    fn_11_3E554(arg0);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x124);
    if (lbl_11_rodata_E90 != temp_f1_4) {
        goto block_15;
    }
    fn_80093448((void *)0x633, &arg_sp50, (s32) M2C_FIELD(arg0, s16 *, 0x1B4), &arg_sp80, M2C_FIELD(arg0, void **, 0x1D4));
    goto block_16;
block_15:
    fn_8009338C(0x633U, (u32) &arg_sp50, (u32) M2C_FIELD(arg0, s16 *, 0x1B4), (u32) &arg_sp80, (u32) M2C_FIELD(arg0, void **, 0x1D4), temp_f1_4);
block_16:
    fn_11_3E51C(arg0);
block_17:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1A8);
    if (!(temp_f2 > lbl_11_rodata_E98)) {
        goto block_25;
    }
    if (!(temp_f2 <= lbl_11_rodata_EB0)) {
        goto block_20;
    }
    fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * temp_f2)));
    goto block_21;
block_20:
block_21:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D8DC();
    temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_2 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f31_2) {
        goto block_23;
    }
    fn_80162108();
    goto block_24;
block_23:
    fn_801621B0(0x63A, (s32) temp_r4_2);
block_24:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
block_25:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4));
    var_f31 = lbl_11_rodata_E98;
    if (var_f31 != M2C_FIELD(arg0, f32 *, 0x140)) {
        goto block_41;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x104) != 6U) {
        goto block_41;
    }
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x1A8);
    if (!(temp_f1_5 < lbl_11_rodata_EB0)) {
        goto block_29;
    }
    goto block_30;
block_29:
    var_f31 = fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * (temp_f1_5 - lbl_11_rodata_EB0))));
block_30:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_EF8);
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4));
    temp_f29_2 = (lbl_11_rodata_EFC * var_f31) + lbl_11_rodata_E90;
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) &lbl_11_rodata_EFC);
    temp_f30 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_3 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30) {
        goto block_32;
    }
    fn_80162108();
    goto block_33;
block_32:
    fn_801621B0(0x636, (s32) temp_r4_3);
block_33:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4);
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4)));
    temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_4 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30_2) {
        goto block_35;
    }
    fn_80162108();
    goto block_36;
block_35:
    fn_801621B0(0x637, (s32) temp_r4_4);
block_36:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    if (!(var_f31 < lbl_11_rodata_E90)) {
        goto block_60;
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4)));
    temp_f30_3 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_5 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30_3) {
        goto block_39;
    }
    fn_80162108();
    goto block_40;
block_39:
    fn_801621B0(0x638, (s32) temp_r4_5);
block_40:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    goto block_60;
block_41:
    temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x1A8);
    var_f31_2 = lbl_11_rodata_E98;
    if (!(temp_f1_6 > var_f31_2)) {
        goto block_56;
    }
    if (!(temp_f1_6 < lbl_11_rodata_EB0)) {
        goto block_44;
    }
    goto block_45;
block_44:
    var_f31_2 = fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * (temp_f1_6 - lbl_11_rodata_EB0))));
block_45:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_EF8);
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4));
    temp_f29_3 = (lbl_11_rodata_EFC * var_f31_2) + lbl_11_rodata_E90;
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) &lbl_11_rodata_EFC);
    temp_f30_4 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_6 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30_4) {
        goto block_47;
    }
    fn_80162108();
    goto block_48;
block_47:
    fn_801621B0(0x636, (s32) temp_r4_6);
block_48:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4);
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4)));
    temp_f30_5 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_7 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30_5) {
        goto block_50;
    }
    fn_80162108();
    goto block_51;
block_50:
    fn_801621B0(0x637, (s32) temp_r4_7);
block_51:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    if (!(var_f31_2 < lbl_11_rodata_E90)) {
        goto block_60;
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
    fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4)));
    temp_f30_6 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_8 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f30_6) {
        goto block_54;
    }
    fn_80162108();
    goto block_55;
block_54:
    fn_801621B0(0x638, (s32) temp_r4_8);
block_55:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
    goto block_60;
block_56:
    temp_f31_3 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_11_3E554(arg0);
    temp_r4_9 = (u32) (u64) fn_8001FD28(arg0);
    if (lbl_11_rodata_E90 != temp_f31_3) {
        goto block_58;
    }
    fn_80162108();
    goto block_59;
block_58:
    fn_801621B0(0x634, (s32) temp_r4_9);
block_59:
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
block_60:
    temp_r3 = M2C_FIELD(arg0, void **, 0x1A0);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x1A0);
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    return;
}
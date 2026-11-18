#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" s32 lbl_80385AF4;
extern "C" f32 lbl_80386364;
extern "C" f32 lbl_80389F60;
extern "C" f32 lbl_80389F64;
extern "C" f32 lbl_80389F68;
extern "C" f32 lbl_80389F6C;
extern "C" const f32 lbl_80389F70;

extern "C" M2C_UNK fn_8015E904(...);
extern "C" M2C_UNK fn_8015E8A8(...);
extern "C" M2C_UNK fn_800FA400(...);
extern "C" M2C_UNK fn_80106A28(...);
extern "C" M2C_UNK fn_801072C4(...);
extern "C" M2C_UNK fn_800F98F0(...);
    extern M2C_UNK fn_8010740C();
extern "C" u32 fn_80105804(u32 arg0, f32 farg0, f32 farg1) {
    f32 sp40;
    f32 sp3C;
    f32 temp_f31;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    s32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 sp38;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 var_f1;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_r29;
    s32 var_r31;
    u8 temp_r3;
    void *temp_r4;
    void *temp_r27;
    void *temp_r30;
    void *temp_r3_2;
    void *temp_r26;

    u32 sp14;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_f1 = farg0;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x20) = (f64) saved_reg_f30;
    temp_f30 = lbl_80389F68;
    temp_r4 = M2C_FIELD(arg0, void **, 0xE0);
    var_r29 = 0;
    var_r31 = 0;
    temp_f31 = lbl_80389F6C;
    M2C_FIELD(arg0, s32 *, 0xEC) = (s32) M2C_FIELD(temp_r4, s32 *, 4);
    temp_r30 = (void *) (M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(temp_r4, s32 *, 8) * 0x6C));
    M2C_FIELD(arg0, f32 *, 0x294) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x28);
    lbl_80386364 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x28);
loop_10:
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0xEC);
    if (var_r29 < temp_r4_2) {
        temp_r4_3 = M2C_FIELD(arg0, s32 *, 0xE4);
        temp_r27 = (void *) (temp_r4_3 + var_r31);
        temp_r26 = (void *) (temp_r4_3 + ((var_r29 + 1) * 0x6C));
        if (var_r29 < (s32) (temp_r4_2 - 1)) {
            temp_f1 = M2C_FIELD(temp_r27, f32 *, 0x18);
            sp2C = temp_f1;
            temp_f4 = M2C_FIELD(temp_r27, f32 *, 0x1C);
            sp30 = temp_f4;
            temp_f5 = M2C_FIELD(temp_r27, f32 *, 0x20);
            sp34 = temp_f5;
            temp_f0 = M2C_FIELD(temp_r26, f32 *, 0xC);
            sp20 = temp_f0;
            temp_f1_2 = M2C_FIELD(temp_r26, f32 *, 0x10);
            temp_f2 = (temp_f1 + temp_f0) * lbl_80389F60;
            sp24 = temp_f1_2;
            temp_f4_2 = M2C_FIELD(temp_r26, f32 *, 0x14);
            var_f1 = (temp_f4 + temp_f1_2) * lbl_80389F60;
            sp28 = temp_f4_2;
            sp38 = temp_f2;
            temp_f0_2 = (temp_f5 + temp_f4_2) * lbl_80389F60;
            sp3C = var_f1;
            sp40 = temp_f0_2;
            M2C_FIELD(temp_r27, f32 *, 0x24) = temp_f2;
            M2C_FIELD(temp_r27, f32 *, 0x28) = sp3C;
            if (M2C_FIELD(temp_r27, f32 *, 0x28)) M2C_FIELD(temp_r27, f32 *, 0x2C) = temp_f0_2;
            M2C_FIELD(temp_r26, f32 *, 0) = sp38;
            M2C_FIELD(temp_r26, f32 *, 4) = sp3C;
            M2C_FIELD(temp_r26, f32 *, 8) = temp_f0_2;
        }
        if (var_r29 == 0) {
            sp2C = M2C_FIELD(temp_r27, f32 *, 0);
            sp30 = M2C_FIELD(temp_r27, f32 *, 4);
            sp34 = M2C_FIELD(temp_r27, f32 *, 8);
            sp20 = M2C_FIELD(temp_r27, f32 *, 0xC);
            sp24 = M2C_FIELD(temp_r27, f32 *, 0x10);
            sp28 = M2C_FIELD(temp_r27, f32 *, 0x14);
            fn_8015E8A8(var_f1, ((s32)0), ((s32)0), ((s32)0));
            var_f1 = M2C_BITWISE(f32, fn_800F98F0((u32) &sp38, (u32) &sp10, M2C_BITWISE(f32, fn_8015E904(&sp38, &sp38))));
            M2C_FIELD(temp_r27, s16 *, 0x46) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x40) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x48) = (s16) sp14;
            M2C_FIELD(temp_r27, s16 *, 0x42) = (s16) sp14;
        }
        if (var_r29 < (s32) (M2C_FIELD(arg0, s32 *, 0xEC) - 1)) {
            sp2C = M2C_FIELD(temp_r27, f32 *, 0x18);
            sp30 = M2C_FIELD(temp_r27, f32 *, 0x1C);
            sp34 = M2C_FIELD(temp_r27, f32 *, 0x20);
            sp20 = M2C_FIELD(temp_r26, f32 *, 0xC);
            sp24 = M2C_FIELD(temp_r26, f32 *, 0x10);
            sp28 = M2C_FIELD(temp_r26, f32 *, 0x14);
            fn_8015E8A8(var_f1, ((s32)0), ((s32)0), ((s32)0));
            var_f1 = M2C_BITWISE(f32, fn_800F98F0((u32) &sp38, (u32) &sp10, M2C_BITWISE(f32, fn_8015E904(&sp38, &sp38))));
            M2C_FIELD(temp_r26, s16 *, 0x46) = (s16) sp10;
            M2C_FIELD(temp_r26, s16 *, 0x40) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x52) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x4C) = (s16) sp10;
            M2C_FIELD(temp_r26, s16 *, 0x48) = (s16) sp14;
            M2C_FIELD(temp_r26, s16 *, 0x42) = (s16) sp14;
            M2C_FIELD(temp_r27, s16 *, 0x54) = (s16) sp14;
            M2C_FIELD(temp_r27, s16 *, 0x4E) = (s16) sp14;
        }
        if (var_r29 == (s32) (M2C_FIELD(arg0, s32 *, 0xEC) - 1)) {
            sp2C = M2C_FIELD(temp_r27, f32 *, 0x18);
            sp30 = M2C_FIELD(temp_r27, f32 *, 0x1C);
            sp34 = M2C_FIELD(temp_r27, f32 *, 0x20);
            sp20 = M2C_FIELD(temp_r27, f32 *, 0x24);
            sp24 = M2C_FIELD(temp_r27, f32 *, 0x28);
            sp28 = M2C_FIELD(temp_r27, f32 *, 0x2C);
            fn_8015E8A8(var_f1, ((s32)0), ((s32)0), ((s32)0));
            fn_800F98F0((u32) &sp38, (u32) &sp10, M2C_BITWISE(f32, fn_8015E904(&sp38, &sp38)));
            M2C_FIELD(temp_r27, s16 *, 0x52) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x4C) = (s16) sp10;
            M2C_FIELD(temp_r27, s16 *, 0x54) = (s16) sp14;
            M2C_FIELD(temp_r27, s16 *, 0x4E) = (s16) sp14;
        }
        M2C_FIELD(arg0, s32 *, 0x1C0) = var_r29;
        fn_80106A28(arg0);
        var_f1 = M2C_BITWISE(f32, fn_800FA400(arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, lbl_80389F64, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        var_r31 += 0x6C;
        var_r29 += 1;
        M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xE4) + ((M2C_FIELD(arg0, s32 *, 0x1C0) * 0x6C) + 0x64), M2C_UNK *, 0) = var_f1;
        temp_r3_2 = (void *) (M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x1C0) * 0x6C));
        M2C_FIELD(temp_r3_2, s32 *, 0x68) = (s32) (temp_f30 + (M2C_FIELD(temp_r3_2, f32 *, 0x64) / temp_f31));
        goto loop_10;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 8);
    fn_80106A28(arg0);
    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_80389F70;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0xF0) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x1C0) * 0x6C)), s32 *, 0x68);
    M2C_FIELD(arg0, u8 *, 0x16C) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), u8 *, 0x12);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x30);
    M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x32);
    M2C_FIELD(arg0, s32 *, 0x188) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x34);
    M2C_FIELD(arg0, s32 *, 0x190) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x20) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x22) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x198) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x24) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) lbl_80389F70;
    M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) lbl_80389F70;
    temp_f0_3 = M2C_FIELD(temp_r30, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x14C) = temp_f0_3;
    M2C_FIELD(arg0, f32 *, 0x13C) = temp_f0_3;
    temp_f0_4 = M2C_FIELD(temp_r30, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0x150) = temp_f0_4;
    M2C_FIELD(arg0, f32 *, 0x140) = temp_f0_4;
    temp_f0_5 = M2C_FIELD(temp_r30, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x154) = temp_f0_5;
    M2C_FIELD(arg0, f32 *, 0x144) = temp_f0_5;
    temp_f0_6 = M2C_FIELD(temp_r30, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x158) = temp_f0_6;
    M2C_FIELD(arg0, f32 *, 0x148) = temp_f0_6;
    fn_80106A28(arg0);
    M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x30);
    M2C_FIELD(arg0, s32 *, 0x1B4) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x32);
    M2C_FIELD(arg0, s32 *, 0x1B8) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x34);
    M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x1C0) * 0x6C)), f32 *, 0x64);
    M2C_FIELD(arg0, u8 **, 0xE8) = (unsigned char *) (fn_801072C4(0));
    temp_r3 = fn_8010740C();
    M2C_FIELD(arg0, u8 *, 0x22D) = temp_r3;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x22D) != 0) {
        M2C_FIELD(arg0, s8 *, 0x22C) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 0x22C) = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x22E) = 0;
    M2C_FIELD(arg0, s32 *, 0x230) = 0;
    return (u32) temp_r3;
}

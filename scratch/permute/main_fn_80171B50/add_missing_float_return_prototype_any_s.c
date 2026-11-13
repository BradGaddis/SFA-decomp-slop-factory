#include "types.h"
extern u32 sp2F;
extern u32 sp2E;
extern u32 sp2D;

M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1B0;
__declspec(section ".data") extern M2C_UNK lbl_802FAA00;
__declspec(section ".data") extern M2C_UNK lbl_802FAAE0;
extern s32 lbl_80386988;
extern s32 lbl_8038698C;
extern void *__restrict lbl_803869E0;
extern void *__restrict lbl_80386AF0;
extern const f32 lbl_8038AD60;
extern f32 lbl_8038AD64;

u32 fn_80171B50(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    M2C_UNK *sp30;
    u8 sp2C;
    M2C_UNK sp28;
    M2C_UNK sp24;
    u32 sp20;
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    u32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f31;
    u32 temp_r0;
    u32 temp_r31;
    u32 var_r28;
    u32 var_r29;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 var_r5;

    sp38 = fn_8017528C();
    fn_801884DC((u32) &lbl_802FA1B0, 1U);
    temp_r0 = arg2 + 0x10000;
    if (temp_r0 == -0xFU) {
        fn_8017A97C(arg2);
        fn_8017AD2C((u32) &sp28, (u32) &sp24, (u32) &sp20, (u32) &sp1C, lbl_8038AD60, lbl_8038AD60, (f32) M2C_FIELD(lbl_803869E0, u16 *, 4), (f32) M2C_FIELD(lbl_803869E0, u16 *, 6));
        sp14 = 0;
        sp18 = 0;
    } else {
        if (temp_r0 == -0x10U) {
            fn_8017A97C(arg2);
        }
        fn_8017B5CC(arg2, (u32) &sp20, (u32) &sp1C, (u32) &sp18, (u32) &sp14);
    }
  temp_f30 = lbl_8038AD64 / (f32) sp20;
   temp_f29 = lbl_8038AD64 / (f32) sp1C;
    fn_8016F2BC(arg3);
    var_f31 = lbl_8038AD60;
    temp_r31 = fn_8017F550(0, (s32) arg2, sp18, sp14);
    fn_8017B684(arg2, 0U, 0U, (u32) &sp10);
    if ((s32) temp_r31 != 0xD) {
        fn_80172EF8(0U, arg3, 0U, sp10, 0U);
    } else {
        fn_80172EF8(2U, arg3, 0U, sp10, 0U);
    }
    fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    var_r5 = 0x98;
    if (arg3 & 0x8000) {
        var_r5 = 0xA0;
    }
    *((s32 *) &var_r29) = arg0;
    var_r28 = 0U;
    temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = var_r5;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 2);
    *temp_r3_2 = (s16) arg1;
loop_15:
    if (var_r28 < arg1) {
        var_f31 += M2C_BITWISE(f32, fn_80171F24(var_r29));
        if ((u32) (arg3 & 4) != 0) {
            fn_8016F308((u32) &sp2C, var_r29 + 0x10);
        }
        var_r28 += 1;
        temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
        *temp_r3_3 = sp2C;
        temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
        *temp_r3_4 = sp2D;
        temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
        *temp_r3_5 = sp2E;
        temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
        *temp_r3_6 = sp2F;
        temp_f0 = M2C_FIELD(var_r29, f32 *, 0x20) * temp_f30;
        temp_f1 = M2C_FIELD(var_r29, f32 *, 0x24);
        temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        var_r29 += 0x30;
        spC = temp_f0;
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 4);
        sp8 = temp_f1 * temp_f29;
        *temp_r3_7 = spC;
        temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 4);
        *temp_r3_8 = sp8;
        goto loop_15;
    }
    fn_801818A4();
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    sp3C = fn_8017528C() - sp38;
    temp_f31 = var_f31 / (f32) arg1;
    if ((s32) temp_r31 != 0xD) {
        sp30 = &lbl_802FAA00;
        sp34 = lbl_8038698C;
    } else {
        sp30 = &lbl_802FAAE0;
        sp34 = lbl_80386988;
    }
    if (arg3 & 0x20000) {
        return fn_80176734((u32) &sp30, 2U, 2U);
    }
    if (arg3 & 0x400) {
        return fn_80176990((u32) &sp30, 2U, 2U);
    }
    if (arg3 & 0x0F000000) {
        return fn_80176A14((u32) &sp30, 2U, 2U, temp_f31);
    }
    return fn_80176834((u32) &sp30, 2U, 2U, temp_f31);
}

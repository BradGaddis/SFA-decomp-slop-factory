#include "types.h"
extern u32 sp43;
extern u32 sp42;
extern u32 sp41;

M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA090;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA440;
__declspec(section ".data") extern M2C_UNK lbl_802FAC00;
__declspec(section ".data") extern M2C_UNK lbl_802FACE0;
extern s32 lbl_8038591C;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern f32 lbl_80386948;
extern f32 lbl_8038694C;
extern u32 lbl_80386950;
extern u32 lbl_80386954;
extern s32 lbl_80386990;
extern s32 lbl_80386994;
extern void *__restrict lbl_803869E0;
extern void *__restrict lbl_80386AF0;
extern const f32 lbl_8038AD88;
extern const f32 lbl_8038AD8C;
extern const f32 lbl_8038AD90;

u32 fn_801729DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    u32 temp_r0;
    u8 sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    u32 sp34;
    u32 sp30;
    s32 sp2C;
    s32 sp28;
    u32 sp24;
    u32 sp20;
    s32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    u32 var_r23;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    u32 var_r25;
    f32 var_f31;
    M2C_UNK *sp44;
    u32 temp_r0_2;
    u32 temp_r30;
    f32 temp_f0;
    u32 var_r24;
    f32 temp_f31;
    u32 var_r26;
    u32 var_r3;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 var_r5;
    u8 *var_r27;

    sp4C = fn_8017528C();
    if (arg3 & 0x10000) {
        var_r3 = 0;
        sp20 = lbl_80386954;
        if ((s32) M2C_FIELD(&lbl_802FA090, s32 *, 4) != 0) {
            var_r3 = lbl_80386950;
        }
        fn_80184CB0(var_r3, (u32) &sp20, lbl_80386954, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038694C, lbl_80386948, lbl_80386904, lbl_80386900, M2C_ERROR(/* Read from unset register $f5 */));
        fn_80189A30((u32) M2C_FIELD(&lbl_802FA440, u8 *, 0), (u32) M2C_FIELD(&lbl_802FA440, u16 *, 2));
    } else {
        sp1C = lbl_8038591C;
        fn_80184CB0(0U, (u32) &sp1C, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038AD88, lbl_8038AD8C, lbl_8038AD90, lbl_8038AD8C, M2C_ERROR(/* Read from unset register $f5 */));
    }
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AD88) {
        fn_801884DC((u32) &lbl_802FA1F0, 1U);
    } else {
        fn_801884DC((u32) &lbl_802FA1F0, 0U);
    }
    temp_r0 = arg2 + 0x10000;
    if (temp_r0 == -0xFU) {
        fn_8017A97C(arg2);
        fn_8017AD2C((u32) &sp3C, (u32) &sp38, (u32) &sp34, (u32) &sp30, lbl_8038AD88, lbl_8038AD88, (f32) M2C_FIELD(lbl_803869E0, u16 *, 4), (f32) M2C_FIELD(lbl_803869E0, u16 *, 6));
        sp28 = 0;
        sp2C = 0;
    } else {
        if (temp_r0 == -0x10U) {
            fn_8017A97C(arg2);
        }
        fn_8017B5CC(arg2, (u32) &sp34, (u32) &sp30, (u32) &sp2C, (u32) &sp28);
    }
    temp_f30 = lbl_8038AD8C / (f32) sp34;
    temp_f29 = lbl_8038AD8C / (f32) sp30;
    fn_8016F2BC(arg3);
  temp_r30 = fn_8017F550(0, (s32) arg2, sp2C, sp28);
     var_f31 = lbl_8038AD88;
    fn_8017B684(arg2, 0U, 0U, (u32) &sp24);
    if ((s32) temp_r30 != 0xD) {
        fn_80172EF8(0U, arg3, 0U, sp24, 0U);
    } else {
        fn_80172EF8(2U, arg3, 0U, sp24, 0U);
    }
    fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    var_r26 = arg0;
    var_r24 = 0U;
    var_r23 = 0;
loop_26:
    if (var_r24 < arg1) {
        var_r27 = M2C_FIELD(var_r26, void **, 4);
        var_r5 = 0x98;
        if ((u32) (arg3 & 0x8000) != 0) {
            var_r5 = 0xA0;
        }
        var_r25 = 0U;
        temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
        *temp_r3 = var_r5;
        temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 2);
        *temp_r3_2 = (u16) M2C_FIELD(var_r26, u32 *, 0);
loop_24:
        temp_r0_2 = M2C_FIELD(var_r26, u32 *, 0);
        if (var_r25 < temp_r0_2) {
            temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            sp10 = M2C_FIELD(var_r27, f32 *, 0);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 4);
            *temp_r3_3 = sp10;
            spC = M2C_FIELD(var_r27, f32 *, 4);
            temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            sp8 = M2C_FIELD(var_r27, f32 *, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 4);
            *temp_r3_4 = spC;
            temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 4);
            *temp_r3_5 = sp8;
            var_f31 += -(M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(var_r27, f32 *, 8)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(var_r27, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(var_r27, f32 *, 4)))));
            if ((u32) (arg3 & 4) != 0) {
                fn_8016F308((u32) &sp40, (u32) (var_r27 + 0x10));
            }
            var_r25 += 1;
            temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
            *temp_r3_6 = sp40;
            temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
            *temp_r3_7 = sp41;
            temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
            *temp_r3_8 = sp42;
            temp_r3_9 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
            *temp_r3_9 = sp43;
            temp_f0 = M2C_FIELD(var_r27, f32 *, 0x20) * temp_f30;
            temp_f1 = M2C_FIELD(var_r27, f32 *, 0x24);
            temp_r3_10 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            var_r27 += 0x30;
            sp18 = temp_f0;
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_10 + 4);
            sp14 = temp_f1 * temp_f29;
            *temp_r3_10 = sp18;
            temp_r3_11 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_11 + 4);
            *temp_r3_11 = sp14;
            goto loop_24;
        }
        var_r23 += temp_r0_2;
        var_r24 += 1;
        var_r26 += 8;
        goto loop_26;
    }
    fn_801818A4();
  temp_f31 = var_f31 / (f32) var_r23;
     /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
     sp50 = fn_8017528C() - sp4C;
    if ((s32) temp_r30 != 0xD) {
        sp44 = &lbl_802FAC00;
        sp48 = lbl_80386994;
    } else {
        sp44 = &lbl_802FACE0;
        sp48 = lbl_80386990;
    }
    if (arg3 & 0x400) {
        return fn_80176990((u32) &sp44, 2U, 2U);
    }
    if (arg3 & 0x0F000000) {
        return fn_80176A14((u32) &sp44, 2U, 2U, temp_f31);
    }
    return fn_80176834((u32) &sp44, 2U, 2U, temp_f31);
}

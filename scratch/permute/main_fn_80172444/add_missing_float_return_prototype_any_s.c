#include "types.h"
extern u32 sp37;
extern u32 sp36;
extern u32 sp35;
extern u32 saved_reg_r29;

f32 fn_801728B4(void *);                            /* extern */
M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA090;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA440;
__declspec(section ".data") extern M2C_UNK lbl_802FAC00;
__declspec(section ".data") extern M2C_UNK lbl_802FACE0;
extern s32 lbl_80385918;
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
extern volatile f32 lbl_8038AD88;
extern f32 lbl_8038AD8C;
extern f32 lbl_8038AD90;

u32 fn_80172444(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    M2C_UNK *sp38;
    u8 sp34;
    M2C_UNK sp30;
    M2C_UNK sp2C;
    u32 sp28;
    u32 sp24;
    s32 sp20;
    s32 sp1C;
    u32 sp18;
    u32 sp14;
    s32 sp10;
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
    u32 var_r3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 var_r5;

    var_r29 = arg0;
    sp40 = fn_8017528C();
    if (arg3 & 0x10000) {
        var_r3 = 0;
        sp14 = lbl_80386954;
        if ((s32) M2C_FIELD(&lbl_802FA090, s32 *, 4) != 0) {
            var_r3 = lbl_80386950;
        }
        fn_80184CB0(var_r3, (u32) &sp14, lbl_80386954, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038694C, lbl_80386948, lbl_80386904, lbl_80386900, M2C_ERROR(/* Read from unset register $f5 */));
        fn_80189A30((u32) M2C_FIELD(&lbl_802FA440, u8 *, 0), (u32) M2C_FIELD(&lbl_802FA440, u16 *, 2));
    } else {
        sp10 = lbl_80385918;
        fn_80184CB0(0U, (u32) &sp10, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038AD88, lbl_8038AD8C, lbl_8038AD90, lbl_8038AD8C, M2C_ERROR(/* Read from unset register $f5 */));
    }
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AD88) {
        fn_801884DC((u32) &lbl_802FA1F0, 1U);
    } else {
        fn_801884DC((u32) &lbl_802FA1F0, 0U);
    }
    temp_r0 = arg2 + 0x10000;
    if (temp_r0 == -0xFU) {
        fn_8017A97C(arg2);
        fn_8017AD2C((u32) &sp30, (u32) &sp2C, (u32) &sp28, (u32) &sp24, lbl_8038AD88, lbl_8038AD88, (f32) M2C_FIELD(lbl_803869E0, u16 *, 4), (f32) M2C_FIELD(lbl_803869E0, u16 *, 6));
        sp1C = 0;
        sp20 = 0;
    } else {
        if (temp_r0 == -0x10U) {
            fn_8017A97C(arg2);
        }
        fn_8017B5CC(arg2, (u32) &sp28, (u32) &sp24, (u32) &sp20, (u32) &sp1C);
    }
    temp_f30 = lbl_8038AD8C / (f32) sp28;
    temp_f29 = lbl_8038AD8C / (f32) sp24;
    fn_8016F2BC(arg3);
  /* add `extern f32 fn_8017F550(s32);` at file scope if retail shows a bare `bl` with no conversion */
  temp_r31 = fn_8017F550(0, (s32) arg2, sp20, sp1C);
     var_f31 = lbl_8038AD88;
    fn_8017B684(arg2, 0U, 0U, (u32) &sp18);
    if ((s32) temp_r31 != 0xD) {
        fn_80172EF8(0U, arg3, 0U, sp18, 0U);
    } else {
        fn_80172EF8(2U, arg3, 0U, sp18, 0U);
    }
    fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    var_r5 = 0x98;
    if (arg3 & 0x8000) {
        var_r5 = 0xA0;
    }
    var_r28 = 0U;
    temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = var_r5;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 2);
    *temp_r3_2 = (s16) arg1;
loop_23:
    if (var_r28 < arg1) {
        var_f31 += fn_801728B4((void *) var_r29);
        if ((u32) (arg3 & 4) != 0) {
            fn_8016F308((u32) &sp34, var_r29 + 0x10);
        }
        var_r28 += 1;
        temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
        *temp_r3_3 = sp34;
        temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
        *temp_r3_4 = sp35;
        temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
        *temp_r3_5 = sp36;
        temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
        *temp_r3_6 = sp37;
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
        goto loop_23;
    }
    fn_801818A4();
    sp44 = fn_8017528C() - sp40;
    temp_f31 = var_f31 / (f32) arg1;
    if ((s32) temp_r31 != 0xD) {
        sp38 = &lbl_802FAC00;
        sp3C = lbl_80386994;
    } else {
        sp38 = &lbl_802FACE0;
        sp3C = lbl_80386990;
    }
    if (arg3 & 0x20000) {
        return fn_80176734((u32) &sp38, 2U, 2U);
    }
    if (arg3 & 0x400) {
        return fn_80176990((u32) &sp38, 2U, 2U);
    }
    if (arg3 & 0x0F000000) {
        return fn_80176A14((u32) &sp38, 2U, 2U, temp_f31);
    }
    return fn_80176834((u32) &sp38, 2U, 2U, temp_f31);
}

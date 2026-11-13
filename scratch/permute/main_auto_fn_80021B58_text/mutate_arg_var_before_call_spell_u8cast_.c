#include "types.h"

s32 fn_800D13CC(s32 *, M2C_UNK, M2C_UNK, u32, s32 *, u32, f32); /* extern */
M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32, s32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A130;
__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 lbl_80385CC8;
extern M2C_UNK lbl_80385CCC;
extern s32 lbl_80385CD0;
extern s32 lbl_80386170;
extern s32 lbl_80386174;
extern const s32 lbl_80386FB4;
extern const s32 lbl_80386FB8;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FCC;
extern f32 lbl_80386FD0;
extern const f32 lbl_80386FD4;
extern const f32 lbl_80386FDC;
extern f32 lbl_80386FE4;
extern f32 lbl_80386FE8;
extern const f32 lbl_80386FF0;
extern f32 lbl_80386FF4;

extern M2C_UNK unksp13;
void fn_80021B58(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2) {
    s32 spC4;
    s32 spC0;
    s32 spBC;
    s32 spB8;
    s32 spB4;
    M2C_UNK spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    M2C_UNK sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    M2C_UNK sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    M2C_UNK sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    M2C_UNK sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    s32 temp_r7;
    u32 var_r24;
    u8 temp_r3;
    u8 temp_r9;
    u8 var_r25;
    void *temp_r31;
    u32 b0;

    temp_r31 = (u8 *)&lbl_80223B40 + (arg2 * 0xE);
    temp_r9 = M2C_FIELD(temp_r31, u8 *, 0);
    switch (temp_r9) {                              /* irregular */
    case 12:
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        fn_800D335C((u32) &spAC, (u32) &lbl_80386170, arg0, 0x2A1U, 0U, 0U, 0U, 1U, lbl_80386FCC);
        spA4 = lbl_80386170;
        spA8 = lbl_80386174;
        fn_800D2EF8(&spA4, (s32) arg1);
        sp9C = lbl_80386170;
        spA0 = lbl_80386174;
        fn_800D32DC(&sp9C, 1, lbl_80386170, M2C_ERROR(/* Read from unset register $r6 */));
        sp94 = lbl_80386170;
        sp98 = lbl_80386174;
        fn_800D1780((u32) &sp94, 0x32U, 0x4BU, 0xFFU, 0xFFU, -1U);
        break;
    case 27:
    case 17:
        spBC = M2C_FIELD(&lbl_8020A130, s32 *, 0);
        spC0 = M2C_FIELD(&lbl_8020A130, s32 *, 4);
        spC4 = M2C_FIELD(&lbl_8020A130, s32 *, 8);
        spB4 = lbl_80386FB4;
        spB8 = lbl_80386FB8;
        fn_800D335C((u32) &sp8C, (u32) &lbl_80386170, arg0, 0x18EU, (u32) &spBC, 0U, 0U, 1U, lbl_80386FD4);
        sp84 = lbl_80386170;
        sp88 = lbl_80386174;
        fn_800D2EF8(&sp84, (s32) arg1);
        temp_r7 = (&spB4)[(u32) ((0x1B - temp_r9) | (temp_r9 - 0x1B)) >> 0x1FU];
        spC = temp_r7;
        sp7C = lbl_80386170;
        sp80 = lbl_80386174;
        fn_800D1834(&sp7C, &spC, -1, lbl_80386170, temp_r7);
        if (arg3 != 0) {
            sp74 = lbl_80386170;
            sp78 = lbl_80386174;
            fn_800D32DC(&sp74, 0, lbl_80386170, M2C_ERROR(/* Read from unset register $r6 */));
        }
        sp6C = lbl_80386170;
        sp70 = lbl_80386174;
        fn_800D32DC(&sp6C, 1, lbl_80386170, M2C_ERROR(/* Read from unset register $r6 */));
        sp64 = lbl_80386170;
        sp68 = lbl_80386174;
        fn_800D245C(&sp64);
        break;
    case 22:
        fn_800D335C((u32) &sp5C, (u32) &lbl_80386170, arg0, 0x1ACU, 0U, 0U, 0U, 1U, lbl_80386FE4);
        sp54 = lbl_80386170;
        sp58 = lbl_80386174;
        fn_800D2EF8(&sp54, (s32) arg1);
        sp4C = lbl_80386170;
        sp50 = lbl_80386174;
        fn_800D32DC(&sp4C, 1, lbl_80386170, M2C_ERROR(/* Read from unset register $r6 */));
        break;
    default:
        if ((M2C_FIELD & 0xFF)(temp_r31, u8 *, 6) != 0) {
            sp10 = M2C_FIELD(temp_r31, s32 *, 7);
            unksp13 = (s8) ((f32) unksp13 * lbl_80386FE8);
            if ((s8) lbl_80385CC8 == 0) {
                M2C_FIELD(&lbl_80385CCC, s32 *, 0) = 0;
                M2C_FIELD(&lbl_80385CCC, s32 *, 4) = -1;
                lbl_80385CC8 = 1;
            }
            var_r24 = 1U;
loop_19:
            sp8 = sp10;
            sp34 = M2C_FIELD(&lbl_80385CCC, s32 *, 0);
            var_r25 = 0;
            sp38 = lbl_80385CD0;
            if ((fn_800D13CC(&sp34, 0, 0, arg1, &sp8, arg0, lbl_80386FC8) == -1) && (var_r24 != 0U)) {
                var_r25 = 1;
            }
            if (var_r25 != 0) {
                fn_800D335C((u32) &sp44, (u32) &lbl_80385CCC, 0U, 0x44U, 0U, 0U, 0U, 1U, lbl_80386FC8);
                sp3C = M2C_FIELD(&lbl_80385CCC, s32 *, 0);
                sp40 = lbl_80385CD0;
                if (fn_800D1468(&sp3C, 0x3800, M2C_FIELD(&lbl_80385CCC, s32 *, 0), M2C_ERROR(/* Read from unset register $r6 */)) == 0) {
                    fn_800C9B60(&lbl_80385CCC);
                }
                var_r24 = 0U;
                goto loop_19;
            }
        }
        break;
    }
    if ((arg4 != 0) && ((temp_r3 = M2C_FIELD(temp_r31, u8 *, 0), ((temp_r3 == 0x12) != 0)) || ((u8) (temp_r3 - 0x13) <= 3U) || (temp_r3 == 0x1A) || (temp_r3 == 0x11) || (temp_r3 == 0x1B))) {
        var_f1 = lbl_80386FF0;
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) && ((u8) M2C_FIELD(temp_r31, u8 *, 6) == 0)) {
            var_f1 *= lbl_80386FDC;
        }
        fn_800D335C((u32) &sp2C, arg4, arg0, 0x1ABU, 0U, 0U, 0U, 1U, var_f1);
        sp24 = M2C_FIELD(arg4, s32 *, 0);
        sp28 = M2C_FIELD(arg4, s32 *, 4);
        fn_800D2EF8(&sp24, (s32) arg5);
        sp1C = M2C_FIELD(arg4, s32 *, 0);
        sp20 = M2C_FIELD(arg4, s32 *, 4);
        fn_800D18C8((u32) &sp1C, 0x1FB7U, 0U);
        sp14 = M2C_FIELD(arg4, s32 *, 0);
        sp18 = M2C_FIELD(arg4, s32 *, 4);
        fn_800D255C(lbl_80386FD0, lbl_80386FF4, lbl_80386FD0, M2C_ERROR(/* Read from unset register $f4 */));
    }
}

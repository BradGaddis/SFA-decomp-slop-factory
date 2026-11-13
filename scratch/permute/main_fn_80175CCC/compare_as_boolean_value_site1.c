#include "types.h"

u32 fn_801415D4();                                  /* extern */
extern s32 lbl_80386920;
extern s32 lbl_803869A0;
extern u16 lbl_803869A8;
extern s32 lbl_803869B4;
extern u32 lbl_803869C4;
extern M2C_UNK lbl_803869C8;
extern void *lbl_803869E0;
extern s32 lbl_80386A28;
extern M2C_UNK (*lbl_80386A2C)();

void fn_80175CCC(void) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r31_2;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r3_3;
    u32 var_r3_4;

    fn_8015B99C(1U, 3U, 1U);
    if (((M2C_UNK (*)()) lbl_80386A2C) != NULL) {
        lbl_80386A2C();
    }
    fn_801954A4();
    if (((s32) M2C_FIELD(lbl_803869E0, s32 *, 0x14) == 0) || ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x19) == 0)) {
        if ((u16) lbl_803869A8 != 0) {
            lbl_803869A8 = 0;
        }
        fn_8015902C(lbl_803869C4, 1U);
        fn_80141704((void *) lbl_803869C4);
        fn_80140570(fn_801415D4());
        var_r3 = fn_801417EC() - lbl_80386A28;
        var_r31 = lbl_803869A0 - var_r3;
loop_8:
        if (var_r31 > 0) {
            var_r3 = fn_80140570(var_r3);
            var_r31 -= 1;
            goto loop_8;
        }
        temp_r3 = fn_801417EC();
        lbl_80386A28 = temp_r3;
        fn_8017597C(temp_r3);
        fn_801415D4();
        var_r3_2 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
        if ((u32) lbl_803869C4 == var_r3_2) {
            var_r3_2 = M2C_FIELD(&lbl_803869C8, u32 *, 4);
        }
        lbl_803869C4 = var_r3_2;
        if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
            fn_801772FC(fn_80141898());
        } else {
            fn_801772FC(1);
        }
        lbl_80386920 = lbl_80386920 == 0;
        fn_801752CC();
        fn_8017530C();
    } else {
        if ((u16) lbl_803869A8 != 0) {
            lbl_803869A8 = 0;
            fn_80175F90(1);
            GXSetScissor(0, 0, (s32) M2C_FIELD(lbl_803869E0, u16 *, 4), lbl_803869B4 + 2);
            fn_8015C0C0(0U, 0U);
            fn_8015902C(lbl_803869C4, 1U);
            GXSetScissor(0, lbl_803869B4 - 2, (s32) M2C_FIELD(lbl_803869E0, u16 *, 4), lbl_803869B4 + 2);
            fn_8015C0C0(0U, lbl_803869B4 - 2);
        }
        fn_80175F90(0);
        fn_80141704((void *) lbl_803869C4);
        fn_80140570(fn_801415D4());
        var_r3_3 = fn_801417EC() - lbl_80386A28;
        var_r31_2 = lbl_803869A0 - var_r3_3;
loop_19:
        if ((var_r31_2 > 0) != 0) {
            var_r3_3 = fn_80140570(var_r3_3);
            var_r31_2 -= 1;
            goto loop_19;
        }
        temp_r3_2 = fn_801417EC();
        lbl_80386A28 = temp_r3_2;
        fn_8017597C(temp_r3_2);
        var_r3_4 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
        if ((u32) lbl_803869C4 == var_r3_4) {
            var_r3_4 = M2C_FIELD(&lbl_803869C8, u32 *, 4);
        }
        lbl_803869C4 = var_r3_4;
        if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
            fn_801772FC(fn_80141898());
        } else {
            fn_801772FC(1);
        }
        GXSetScissor(0, 0, (s32) M2C_FIELD(lbl_803869E0, u16 *, 4), lbl_803869B4 + 2);
        fn_8015C0C0(0U, 0U);
        fn_801751BC();
        fn_80157F44(M2C_ERROR(/* Read from unset register $r3 */));
        fn_8015902C(lbl_803869C4, 1U);
        GXSetScissor(0, lbl_803869B4 - 2, (s32) M2C_FIELD(lbl_803869E0, u16 *, 4), lbl_803869B4 + 2);
        fn_8015C0C0(0U, lbl_803869B4 - 2);
        lbl_80386920 = lbl_80386920 == 0;
        fn_801752CC();
        fn_8017530C();
    }
    fn_80176690();
    fn_801811D0();
    fn_80169B54();
    fn_8015FEC0(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
}

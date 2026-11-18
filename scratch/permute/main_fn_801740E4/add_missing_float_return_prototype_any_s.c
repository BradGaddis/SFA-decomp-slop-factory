#include "types.h"

extern u32 fn_801415D4();                         /* extern */
extern M2C_UNK memcpy(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80295850;
__declspec(section ".data") extern M2C_UNK lbl_80295868;
__declspec(section ".data") extern M2C_UNK lbl_802FAFA0;
extern u32 lbl_80385790;
extern M2C_UNK lbl_80385920;
extern M2C_UNK lbl_80385928;
extern M2C_UNK lbl_80385930;
extern u32 lbl_803869A0;
extern s32 lbl_803869A4;
extern s16 lbl_803869A8;
extern volatile s32 lbl_803869AC;
extern u16 lbl_803869B0;
extern volatile s32 lbl_803869B4;
extern M2C_UNK lbl_803869BC;
extern volatile u32 lbl_803869C4;
extern M2C_UNK lbl_803869C8;
extern void *lbl_803869D8;
extern u32 lbl_803869DC;
extern M2C_UNK *lbl_803869E0;
extern const f32 lbl_8038ADA8;
extern const f32 lbl_8038ADAC;

void fn_801740E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK *var_r26;
    f32 var_f1;
    u8 var_r27;
    s32 var_r29;
    s8 var_r28;
    u16 temp_r3_7;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    s32 temp_r25;
    u32 temp_r3_8;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_ret_3;
    u32 var_r30;
    u32 var_r31;
    u32 temp_r3_6;
    void *temp_r3;
    void *temp_ret;
    void *temp_ret_2;

    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 saved_reg_r27;
    u32 saved_reg_r26;
    var_r26 = (int *) (saved_reg_r26);
    var_r27 = saved_reg_r27;
    var_r28 = saved_reg_r28;
    var_r29 = saved_reg_r29;
    var_r30 = saved_reg_r30;
    var_r31 = saved_reg_r31;
    temp_r3 = (void *) (fn_80156D64());
    temp_r25 = fn_80156AE8(temp_r3);
    /* add `extern f32 fn_80156AF0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_80156AF0(temp_r3);
    fn_80157F44(temp_r3_2);
    switch (arg2) {                                 /* switch 1 */
    case 0:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 1U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 1:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 0U;
        var_r29 = 0;
        var_r28 = 1;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 2:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 3:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 1U;
  var_r28 = 0;
         var_r29 = 0;
        var_r27 = 1;
        var_r26 = &lbl_80385920;
        break;
    case 4:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 0U;
        var_r29 = 0;
        var_r28 = 1;
        var_r27 = 1;
        var_r26 = &lbl_80385920;
        break;
    case 5:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 1;
        var_r26 = &lbl_80385930;
        break;
    case 6:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385928;
        break;
    case 7:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 2U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 8:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 2U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385928;
        break;
    case 9:                                         /* switch 1 */
        var_r31 = 0;
        var_r30 = 2U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 1;
        var_r26 = &lbl_80385930;
        break;
    case 10:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 1U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 11:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 0U;
        var_r29 = 0;
        var_r28 = 1;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 12:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385920;
        break;
    case 13:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 1U;
        var_r29 = 0;
        var_r28 = 0;
        var_r27 = 1;
        var_r26 = &lbl_80385920;
        break;
    case 14:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 0U;
        var_r29 = 0;
        var_r28 = 1;
        var_r27 = 1;
        var_r26 = &lbl_80385920;
        break;
    case 15:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 1;
        var_r26 = &lbl_80385930;
        break;
    case 16:                                        /* switch 1 */
        var_r31 = 1;
        var_r30 = 0U;
        var_r29 = 1;
        var_r28 = 0;
        var_r27 = 0;
        var_r26 = &lbl_80385928;
        break;
    }
    M2C_FIELD(&lbl_802FAFA0, s32 *, 0x14) = var_r29;
    M2C_FIELD(&lbl_802FAFA0, s32 *, 0) = (s32) ((var_r31 * 4) + var_r30);
    M2C_FIELD(&lbl_802FAFA0, s8 *, 0x18) = var_r28;
    M2C_FIELD(&lbl_802FAFA0, u8 *, 0x19) = var_r27;
    M2C_FIELD(&lbl_802FAFA0, u16 *, 4) = (u16) arg0;
    if (arg1 > 0x210U) {
        M2C_FIELD(&lbl_802FAFA0, u16 *, 6) = 0x210U;
    } else {
        M2C_FIELD(&lbl_802FAFA0, u16 *, 6) = (u16) arg1;
    }
    M2C_FIELD(&lbl_802FAFA0, u16 *, 8) = (u16) arg6;
    switch (arg2) {                                 /* switch 2; irregular */
    case 5:                                         /* switch 2 */
    case 9:                                         /* switch 2 */
        M2C_FIELD(&lbl_802FAFA0, u16 *, 6) = (u16) (((u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 6) >> 1U) + 2);
        break;
    case 15:                                        /* switch 2 */
        if (arg1 > 0x20CU) {
            M2C_FIELD(&lbl_802FAFA0, u16 *, 6) = 0x108U;
            M2C_FIELD(&lbl_802FAFA0, u16 *, 8) = 0x20CU;
        } else {
            M2C_FIELD(&lbl_802FAFA0, u16 *, 6) = (u16) (((u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 6) >> 1U) + 2);
        }
        break;
    }
    M2C_FIELD(&lbl_802FAFA0, u16 *, 0xE) = (u16) arg5;
    if ((var_r29 == 0) && (var_r30 != 2U)) {
        M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10) = (u16) ((M2C_FIELD(&lbl_802FAFA0, u16 *, 8) * 2) & 0xFFFE);
    } else {
        M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 8);
    }
    if (var_r31 == 0) {
        temp_r5 = 0x2D0 - M2C_FIELD(&lbl_802FAFA0, u16 *, 0xE);
        M2C_FIELD(&lbl_802FAFA0, s16 *, 0xA) = (s16) ((s32) ((temp_r5 >> 0x1FU) + temp_r5) >> 1);
        if (var_r30 == 1U) {
            temp_r3_3 = 0xF0 - ((u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10) >> 1U);
            M2C_FIELD(&lbl_802FAFA0, s16 *, 0xC) = (s16) ((s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1);
        } else {
            temp_r3_4 = 0x1E0 - M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10);
            M2C_FIELD(&lbl_802FAFA0, s16 *, 0xC) = (s16) ((s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1);
        }
    } else {
        temp_r5_2 = 0x2D0 - M2C_FIELD(&lbl_802FAFA0, u16 *, 0xE);
        M2C_FIELD(&lbl_802FAFA0, s16 *, 0xA) = (s16) ((s32) ((temp_r5_2 >> 0x1FU) + temp_r5_2) >> 1);
        if (var_r30 == 1U) {
            temp_r3_5 = 0x11F - ((u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10) >> 1U);
            M2C_FIELD(&lbl_802FAFA0, s16 *, 0xC) = (s16) ((s32) ((temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1);
        } else {
            temp_r3_6 = 0x23E - M2C_FIELD(&lbl_802FAFA0, u16 *, 0x10);
            M2C_FIELD(&lbl_802FAFA0, s16 *, 0xC) = (s16) ((s32) ((temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1);
        }
    }
    if (var_r27 != 0) {
        memcpy((u8 *)&lbl_802FAFA0 + 0x1A, &lbl_80295850, 0x18, &lbl_802FAFA0);
    } else {
        memcpy((u8 *)&lbl_802FAFA0 + 0x1A, &lbl_80295868, 0x18, &lbl_802FAFA0);
    }
    memcpy(&lbl_803869BC, var_r26, 7);
    memcpy((u8 *)&lbl_802FAFA0 + 0x32, var_r26, 7);
    lbl_803869E0 = &lbl_802FAFA0;
    lbl_803869B4 = (s32) (u16) ((u16) M2C_FIELD(&lbl_802FAFA0, u16 *, 8) >> 1U);
    temp_r3_7 = M2C_FIELD(&lbl_802FAFA0, u16 *, 6) - 2;
    lbl_803869B0 = temp_r3_7;
    lbl_803869A8 = 1;
    lbl_803869AC = ((M2C_FIELD(&lbl_802FAFA0, u16 *, 4) + 0xF) & 0xFFF0) * temp_r3_7 * 2;
    if ((s32) arg7 != 0) {
        if ((u32) lbl_803869DC != 0) {
            fn_8012E91C(lbl_80385790, lbl_803869DC, (u32) &lbl_802FAFA0, ((s32)0));
        }
        temp_r3_8 = fn_8012E820(lbl_80385790, 0x40000U);
        lbl_803869DC = temp_r3_8;
        temp_ret = (void *) (GXInit((void *) temp_r3_8, 0x40000));
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        lbl_803869D8 = temp_ret;
    } else {
        temp_ret_2 = (void *) (GXInit((void *) temp_r25, (s32) temp_r3_2));
        var_f1 = (*( f32 *)(void *)&(temp_ret_2));
        lbl_803869D8 = temp_ret_2;
    }
    fn_80174C50((u32) lbl_803869E0, 1U, ((s32)0), ((s32)0), ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_80174A28((s32) lbl_803869E0);
    lbl_803869A0 = arg4;
    fn_8015C0C0(0U, 0U);
    fn_801587BC(0U, 0U, (u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 6), ((s32)0));
    fn_801588B4((u32) M2C_FIELD(lbl_803869E0, u16 *, 4));
    temp_ret_3 = fn_80158A94((u32) (s32) (f32) M2C_FIELD(lbl_803869E0, u16 *, 6), (u32) (s32) (f32) M2C_FIELD(lbl_803869E0, u16 *, 8));
    fn_80158CCC(temp_ret_3, (u32) (u64) temp_ret_3, ((s32)0), ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_3)));
    fn_80158E10((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x19), (u32) (lbl_803869E0 + 0x1A), 1U);
    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x19) != 0) {
        lbl_803869A4 = 2;
    } else {
        lbl_803869A4 = arg3 & 1;
        fn_8017719C(lbl_8038ADA8, lbl_8038ADA8, (f32) M2C_FIELD(lbl_803869E0, u16 *, 4), (f32) M2C_FIELD(lbl_803869E0, u16 *, 8), lbl_8038ADA8, lbl_8038ADAC);
    }
    fn_8015BB78((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x18), (u32) (M2C_FIELD(lbl_803869E0, u16 *, 8) - M2C_FIELD(lbl_803869E0, u16 *, 0x10)) >> 0x1FU);
    fn_80189900(lbl_803869A4, 0);
    if ((s32) lbl_803869A4 == 1) {
        fn_80157FFC(2U);
        fn_8015B970(1);
    } else {
        fn_80157FFC(1U);
    }
    if ((s32) arg7 != 0) {
        fn_8015902C(lbl_803869C4, 1U);
        fn_80159018(0U);
        GXSetNumTevStages(1);
        fn_8015B8F0(1U, 4U, 5U, 7U, ((s32)0));
        fn_80141704(M2C_FIELD(&lbl_803869C8, void **, 0));
        lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 4);
        fn_80140570(fn_801415D4(&lbl_803869C8));
        if (M2C_FIELD(lbl_803869E0, s32 *, 0) & 1) {
            fn_80140570((u32) lbl_803869E0);
        }
        fn_80141770(0);
        fn_80196888();
        fn_80174868();
        fn_80176690();
        fn_8015F458();
        return;
    }
    fn_80141704(M2C_FIELD(&lbl_803869C8, void **, 0));
    lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 4);
    fn_80140570(fn_801415D4(&lbl_803869C8));
    if (M2C_FIELD(lbl_803869E0, s32 *, 0) & 1) {
        fn_80140570((u32) lbl_803869E0);
    }
}

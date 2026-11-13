#include "types.h"

extern M2C_UNK fn_80016744();                              /* extern */
extern M2C_UNK fn_800167FC();                              /* extern */
extern M2C_UNK fn_8001957C();                              /* extern */
extern s32 fn_8001A128();                                  /* extern */
extern M2C_UNK fn_800685DC();                              /* extern */
extern M2C_UNK fn_800A7208();                       /* extern */
extern s32 fn_80126188();                                  /* extern */
extern u32 fn_8013576C();                                  /* extern */
extern M2C_UNK fn_80135B44();             /* extern */
extern M2C_UNK fn_801415D4();                              /* extern */
extern M2C_UNK fn_80175CCC();                              /* extern */
extern M2C_UNK fn_801945A0();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021CF00;
__declspec(section ".data") extern M2C_UNK lbl_80298F40;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385120;
extern s32 lbl_80385AE0;
extern s32 lbl_80385AE4;
extern u32 lbl_80385AE8;
extern s32 lbl_80385AEC;
extern u32 lbl_80385AF0;
extern s32 lbl_80385AF4;
extern u32 lbl_80385B04;
extern f32 lbl_80385B08;
extern s32 lbl_80385B0C;
extern s32 lbl_80385B20;
extern s32 lbl_80385B24;
extern s32 lbl_80385B28;
extern M2C_UNK lbl_80385B2C;
extern s32 lbl_80385B30;
extern M2C_UNK lbl_80385B34;
extern s32 lbl_80385B38;
extern u32 lbl_80385B3C;
extern s32 lbl_80385B40;
extern s32 lbl_80385B44;
extern s32 lbl_80385B48;
extern s32 lbl_80385B4C;
extern f32 lbl_80385B50;
extern s32 lbl_80385B54;
extern f32 lbl_80385B68;
extern u8 lbl_80385B70;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern u8 lbl_80385B80;
extern u8 lbl_80385B81;
extern u8 lbl_80385B82;
extern s16 lbl_80385B84;
extern void *lbl_80385B88;
extern s32 lbl_80385B90;
extern s8 lbl_80386940;
extern const f32 lbl_80386C24;
extern const f32 lbl_80386C28;
extern const f32 lbl_80386C2C;
extern const f32 lbl_80386C30;
extern const M2C_UNK lbl_80386C34;
extern f32 lbl_80386C38;
extern f32 lbl_80386C3C;

    extern M2C_UNK jumptable_8021CF10;
    extern M2C_UNK fn_8000DE20;
    extern M2C_UNK fn_8000DDA0;
    extern M2C_UNK fn_8000DDC8;
void main(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r5;
    s32 temp_ret_10;
    s32 temp_ret_8;
    s32 temp_ret_9;
    s32 var_ctr;
    s32 var_r25;
    s32 var_r26;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_ret;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 var_r4;
    u8 var_r3;
    void *temp_r27;
    void *temp_r3;
    u8 *temp_r4;

    fn_800C939C();
    lbl_80386940 = 0;
    if (((OSGetResetCode() >> 0x1FU) != 0) || (OSGetResetCode() == 1)) {
        if ((fn_8013576C() != 0U) && (fn_80141A34() != 0U)) {
            fn_801357DC(1U);
            fn_80173C4C(0x508U, 0U, 0U, 0U);
            fn_80141770(1);
            fn_801415D4();
            fn_80174818(0x280, 0x1C0, 8, 0, 0);
        } else {
            fn_801357DC(0U);
            fn_80173C4C(0x534U, 0U, 0U, 0U);
            fn_80141770(1);
            fn_801415D4();
            fn_80174818(0x280, 0x1C0, 6, 1, 0);
        }
        lbl_80385B80 = 0;
    } else {
        fn_80173C4C(0x534U, 0U, 0U, 0U);
        fn_80141770(1);
        fn_801415D4();
        fn_80174818(0x280, 0x1C0, 6, 1, 0);
        lbl_80385B80 = 1;
    }
    fn_80141770(1);
    fn_801415D4();
    fn_8013F838(1);
    fn_8012D450(PPCMfhid0() | 0x200);
    fn_801776B8();
    if ((u32) ((s32)0) >= 0x01800000U) {
        lbl_80385B54 = 1;
    }
    fn_80016BD8();
    fn_801945A0();
    fn_80194650();
    fn_8001EBA0();
    fn_80174078(0x300000, 0x800, 0x800);
    fn_80160A38(-1, 0x800);
    fn_8017A648(0x500000, 0x400);
    fn_8017A6CC();
    fn_8015CCF8((s32) ((u8 *)&lbl_80298F40 + 0x270));
    fn_80018774(((s32)0));
    var_r26 = 0;
    temp_r27 = (u8 *)&lbl_80298F40 + 0x260;
    do {
        fn_8017703C(lbl_80386C24, lbl_80386C24, lbl_80386C28, lbl_80386C2C, lbl_80386C24, lbl_80386C30);
        temp_f2 = M2C_FIELD(temp_r27, f32 *, 4);
        temp_ret = fn_80176098(M2C_FIELD(&lbl_80298F40, f32 *, 0x260), temp_f2, temp_f2, lbl_80386C30);
        fn_801761A8(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
        fn_80176218(3U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_801759C0();
        var_r26 += 1;
    } while (var_r26 < 2);
    fn_80175910((s32) fn_8000DDC8, (s32) &lbl_80385B34);
    fn_801751B4((s32) fn_8000DDA0);
    fn_801751AC(0x2000);
    lbl_80385B90 = 0;
    fn_8003AF6C();
    fn_80135B44((u8 *)&lbl_80298F40 + 0x670, &lbl_80386C34);
    fn_80135B70((u32) ((u8 *)&lbl_80298F40 + 0x670));
    fn_800167FC();
    fn_80015E80();
    lbl_80385B7C = 0x634000;
    lbl_80385B74 = fn_8015FFD4(0x634000);
    lbl_80385B78 = 0;
    fn_80017EDC();
    fn_800685DC();
    fn_8001957C();
    lbl_80385B0C = 0;
    lbl_80385AE4 = 0;
    lbl_80385AE8 = 0;
    lbl_80385AE0 = 0;
    lbl_80385AEC = 0;
    lbl_80385AF4 = 0x1E;
    lbl_80385B04 = 0x888;
    lbl_80385AF0 = 1U;
    lbl_80385B44 = 0;
    lbl_80385B48 = 0;
    lbl_80385B4C = 0;
    lbl_80385B50 = lbl_80386C24;
    M2C_FIELD(&lbl_80298F40, f32 *, 0x260) = (f32) lbl_80386C24;
    M2C_FIELD(temp_r27, f32 *, 4) = (f32) lbl_80386C24;
    M2C_FIELD(((u8 *)&lbl_80298F40 + 0x260), f32 *, 8) = (f32) lbl_80386C24;
    fn_8013FDD0((s32) fn_8000DE20);
    fn_801415D4();
    lbl_80385B40 = 0;
    fn_80177900(1U);
    fn_800A7208(0);
    fn_801263F8();
    fn_8001D968();
    fn_8001CD30();
    fn_8009FD7C();
    lbl_80385B20 = 1;
    lbl_80385B24 = 0x10000;
    lbl_80385B68 = lbl_80386C30;
    lbl_80385B08 = lbl_80386C38;
    lbl_80385B28 = 0x300000;
    do {
        fn_801811D0();
        temp_r3 = (void *) (fn_801815DC(0));
        lbl_80385B88 = temp_r3;
    } while ((s32) M2C_FIELD(temp_r3, s32 *, 4) == -2);
    temp_f30 = lbl_80386C3C;
    temp_f31 = lbl_80386C24;
loop_15:
    M2C_FIELD(&lbl_802A2D0C, s8 *, 6) = 2;
    fn_801775E4();
    fn_8017703C(lbl_80386C24, lbl_80386C24, lbl_80386C28, lbl_80386C2C, lbl_80386C24, lbl_80386C30);
    temp_f2_2 = M2C_FIELD(temp_r27, f32 *, 4);
    temp_ret_2 = fn_80176098(M2C_FIELD(&lbl_80298F40, f32 *, 0x260), temp_f2_2, temp_f2_2, lbl_80386C30);
    fn_801761A8(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0));
    temp_ret_3 = fn_80176218(1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800168CC(temp_ret_3, (u32) (u64) temp_ret_3, ((s32)0), ((s32)0));
    switch ((s8) lbl_80385B81) {
    case 0:
        temp_r3_2 = lbl_80385B84 + 1;
        lbl_80385B84 = temp_r3_2;
        if (temp_r3_2 > 0xA) {
            lbl_80385B81 += 1;
        case 1:
            if ((s8) lbl_80385B80 != 0) {
                if ((fn_80141A34() != 0U) && ((fn_8013576C() != 0U) || (M2C_FIELD(&lbl_8029A8B0, s32 *, 8) & 0x200))) {
                    fn_800A7208(0);
                    lbl_80385B81 = 2;
                    lbl_80385B82 = 1;
                } else {
                    lbl_80385B81 = 5;
                }
                fn_801357DC(0U);
            } else {
                lbl_80385B81 = 5;
            }
            fn_80141770(0);
            fn_801415D4();
        }
        break;
    case 2:
        if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
            if ((s8) lbl_80385B82 != 0) {
                fn_801357DC(1U);
                temp_ret_4 = fn_80174818(0x280, 0x1C0, 8, 0, 0);
                var_f1 = (*( f32 *)(void *)&(temp_ret_4));
                var_r4 = (u32) (u64) temp_ret_4;
                lbl_80385B84 = 0x12C;
                lbl_80385B81 = 3;
            } else {
                temp_ret_5 = fn_801357DC(0U);
                var_f1 = (*( f32 *)(void *)&(temp_ret_5));
                var_r4 = (u32) (u64) temp_ret_5;
                lbl_80385B84 = 0x12C;
                lbl_80385B81 = 4;
            }
        } else {
            temp_ret_6 = fn_800A0984(0U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_f1 = (*( f32 *)(void *)&(temp_ret_6));
            var_r4 = (u32) (u64) temp_ret_6;
            if ((temp_ret_6 != 0) || (temp_ret_7 = fn_800A0984(0U, 2U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), var_f1 = (*( f32 *)(void *)&(temp_ret_7)), var_r4 = (u32) (u64) temp_ret_7, ((temp_ret_7 == 0) == 0))) {
                lbl_80385B82 = 1 - lbl_80385B82;
            }
        }
        fn_8009FDCC((u32) (s8) lbl_80385B82, var_r4, ((s32)0), var_f1);
        break;
    case 3:
        temp_r3_3 = lbl_80385B84 - 1;
        lbl_80385B84 = temp_r3_3;
        if ((temp_r3_3 == 0) || (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
            fn_800A7204();
            lbl_80385B81 = 5;
        } else {
            fn_800A012C(1);
        }
        break;
    case 4:
        temp_r3_4 = lbl_80385B84 - 1;
        lbl_80385B84 = temp_r3_4;
        if ((temp_r3_4 == 0) || (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
            fn_800A7204();
            lbl_80385B81 = 5;
        } else {
            fn_800A012C(0);
        }
        break;
    case 5:
        fn_800D373C();
        lbl_80385B81 += 1;
        break;
    case 6:
        fn_8001A24C((u32) &jumptable_8021CF10, (u32) lbl_80385B81, ((s32)0), ((s32)0), ((s32)0));
        temp_ret_8 = fn_8001A128();
        temp_r3_5 = temp_ret_8;
        if (temp_r3_5 <= 0) {
            fn_8001A24C((u32) temp_r3_5, (u32) (u64) temp_ret_8, ((s32)0), ((s32)0), ((s32)0));
            lbl_80385B81 += 1;
        }
        break;
    case 7:
        fn_80017958(0);
        lbl_80385B81 += 1;
        break;
    case 8:
        fn_8001A24C((u32) &jumptable_8021CF10, (u32) lbl_80385B81, ((s32)0), ((s32)0), ((s32)0));
        temp_ret_9 = fn_8001A128();
        temp_r3_6 = temp_ret_9;
        if (temp_r3_6 <= 0) {
            fn_8001A24C((u32) temp_r3_6, (u32) (u64) temp_ret_9, ((s32)0), ((s32)0), ((s32)0));
            fn_8000EB88();
            lbl_80385B81 += 1;
        }
        break;
    default:
        lbl_80385B3C = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80298F40 + 0x670), (u32) lbl_80385B81);
        lbl_80385B38 = 1;
        fn_800A2144();
        fn_80016744();
        temp_ret_10 = fn_80126188();
        temp_ret_11 = fn_80135BAC((u32) ((u8 *)&lbl_80298F40 + 0x670), (u32) (u64) fn_8003AEB0(temp_ret_10, (s32) (u32) (u64) temp_ret_10, ((s32)0), ((s32)0), ((s32)0)));
        lbl_80385B30 = (u32) (u64) temp_ret_11 - lbl_80385B3C;
        fn_80015E8C((*( f32 *)(void *)&(temp_ret_11)), ((s32)0), ((s32)0), ((s32)0));
        break;
    }
    fn_80177604();
    temp_r3_7 = fn_801752A4();
    if ((s32) lbl_80385120 > temp_r3_7) {
        lbl_80385120 = temp_r3_7;
    }
    fn_8018A450((s32) lbl_80385B50);
    lbl_80385B50 = temp_f31;
    fn_801775E4();
    fn_8000E72C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8009FA68();
    fn_800A0838();
    fn_80177604();
    if ((u32) lbl_80385AF0 != 0U) {
loop_56:
        if ((s32) lbl_80385B40 > 0) {
            fn_80140570(((s32)0));
            goto loop_56;
        }
        if ((u8) lbl_80385B70 != 0) {
            fn_80175CCC();
        } else {
            fn_801759C0();
        }
        lbl_80385B44 += 1;
    } else {
        if ((u8) lbl_80385B70 != 0) {
            fn_80175CCC();
        } else {
            fn_801759C0();
        }
        lbl_80385B44 += 1;
    }
    temp_r3_8 = lbl_80385AE8;
    temp_r5 = lbl_80385B40;
    lbl_80385AE8 = temp_r3_8 + 1;
    lbl_80385B40 = temp_r5 + lbl_80385B04;
    temp_r3_9 = fn_80134B8C(temp_r3_8, lbl_80385B04, (u32) temp_r5, ((s32)0), ((s32)0), ((s32)0));
    if ((u8) M2C_FIELD(&lbl_80385B2C, u8 *, 0) == 1) {
        if (((s32) temp_r3_9 == 0) && !(M2C_FIELD(&lbl_80385B2C, u8 *, 1) & 2)) {
            M2C_FIELD(&lbl_80385B2C, u8 *, 2) = 1U;
        }
    } else {
        M2C_FIELD(&lbl_80385B2C, u8 *, 0) = (u8) temp_r3_9;
    }
    var_r4_2 = &lbl_8029A8B0;
    var_r5 = &lbl_8021CF00;
    var_r3 = M2C_FIELD(&lbl_80385B2C, u8 *, 2);
    var_ctr = 2;
    do {
        if (var_r3 == 0) {
            if ((s32) (u16) M2C_FIELD(var_r4_2, s32 *, 8) == 0x1600) {
                M2C_FIELD(var_r5, f32 *, 0) = (f32) (M2C_FIELD(var_r5, f32 *, 0) + lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(var_r5, f32 *, 0) == temp_f30) {
                    var_r3 = 1;
                }
            } else {
                M2C_FIELD(var_r5, f32 *, 0) = temp_f31;
            }
        }
        temp_r4 = (unsigned char *) (var_r4_2 + 0x98);
        if (var_r3 == 0) {
            if ((s32) (u16) M2C_FIELD(temp_r4, s32 *, 8) == 0x1600) {
                M2C_FIELD(var_r5, f32 *, 4) = (f32) (M2C_FIELD(var_r5, f32 *, 4) + lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(var_r5, f32 *, 4) == temp_f30) {
                    var_r3 = 1;
                }
            } else {
                M2C_FIELD(var_r5, f32 *, 4) = temp_f31;
            }
        }
        var_r4_2 = (int *) (temp_r4 + 0x98);
        var_r5 = var_r5 + 4 + 4;
        var_ctr -= 1;
    } while (var_ctr != 0);
    M2C_FIELD(&lbl_80385B2C, u8 *, 2) = var_r3;
    if (var_r3 == 0) {
        goto loop_15;
    }
    if ((u8) M2C_FIELD(&lbl_80385B2C, u8 *, 1) != 0) {
        goto loop_15;
    }
    fn_80141770(1);
    fn_801415D4();
    var_r25 = 0;
    do {
        fn_8017703C(lbl_80386C24, lbl_80386C24, lbl_80386C28, lbl_80386C2C, lbl_80386C24, lbl_80386C30);
        temp_f2_3 = M2C_FIELD(temp_r27, f32 *, 4);
        temp_ret_12 = fn_80176098(M2C_FIELD(&lbl_80298F40, f32 *, 0x260), temp_f2_3, temp_f2_3, lbl_80386C30);
        fn_801761A8(temp_ret_12, (s32) (u32) (u64) temp_ret_12, ((s32)0));
        fn_80176218(3U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_801759C0();
        var_r25 += 1;
    } while (var_r25 < 0xA);
    OSResetSystem(0, 1, 0);
    goto loop_15;
}

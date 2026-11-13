#include "types.h"

extern M2C_UNK fn_8001475C();     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
__declspec(section ".data") extern M2C_UNK lbl_802BD0B0;
__declspec(section ".data") extern M2C_UNK lbl_802BD0D8;
extern u8 *lbl_80385190;
extern volatile u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;

void fn_8006B1EC(u32 arg0, u32 arg1) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x5C))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))

    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    s16 var_r23;
    s32 temp_r5;
    u8 *temp_r22;
    s32 var_r22;
    s32 var_r23_2;
    s32 var_r23_3;
    s32 var_r23_4;
    s32 var_r25;
    s32 var_r27;
    s32 var_r28;
    s32 var_r28_2;
    u32 temp_ret;
    s32 var_r0;
    u8 *temp_r5_2;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        if ((s32) arg1 != 2) {
            return;
        }
        arg_sp14 = 0;
        arg_sp40 = lbl_80387DEC;
        arg_sp44 = lbl_80387DEC;
        arg_sp48 = lbl_80387DEC;
        arg_sp10 = 0;
        arg_sp10 = 0;
        arg_sp14 = (s16) ((s32) -lbl_80385DE4 >> 3);
        fn_800139B8((s32) &arg_sp7C, (s32) &arg_sp10, 0, (s32) &arg_sp40);
        if ((s32 *) lbl_80385DD0 != NULL) {
            temp_r5 = *lbl_80385DD0;
            temp_r22 = (unsigned char *) (temp_r5 + (arg1 * 8));
            fn_8001475C(&arg_sp4C, &arg_sp7C, temp_r5);
            if (!(M2C_FIELD(temp_r22, s16 *, 6) & lbl_80385E2C)) {
                if ((s16) M2C_FIELD(temp_r22, s16 *, 4) != 1) {
                    arg_sp70 = M2C_FIELD(lbl_80385190, f32 *, 0);
                    arg_sp74 = lbl_80387DEC;
                    arg_sp78 = M2C_FIELD(lbl_80385190, f32 *, 8);
                } else {
                    arg_sp70 = M2C_FIELD(lbl_80385190, f32 *, 0);
                    arg_sp74 = M2C_FIELD(lbl_80385190, f32 *, 4);
                    arg_sp78 = M2C_FIELD(lbl_80385190, f32 *, 8);
                }
                var_r23 = M2C_FIELD(temp_r22, s16 *, 0);
loop_25:
                if (var_r23 <= (s16) M2C_FIELD(temp_r22, s16 *, 2)) {
                    /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_80160E14((u32) var_r23, -1U, (u32) &arg_sp24);
                    if (temp_ret != 0) {
                        fn_80013454((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        temp_r5_2 = lbl_80385190 + 0x2C;
                        arg_sp18 = arg_sp34 - M2C_FIELD(temp_r5_2, f32 *, 0x24);
                        arg_sp1C = arg_sp38 - M2C_FIELD(temp_r5_2, f32 *, 0x28);
                        arg_sp20 = arg_sp3C - M2C_FIELD(temp_r5_2, f32 *, 0x2C);
                        fn_80013160(&arg_sp18, &arg_sp18, temp_r5_2);
                        if (arg_sp20 > arg_sp30) {
                            var_r0 = 0;
                        } else {
                            temp_f1 = fabs(arg_sp20);
                            temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                            temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                            if (((f32) ((f64) temp_f3 * fabs(arg_sp18)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) arg_sp30)) || ((f32) ((f64) temp_f3 * fabs(arg_sp1C)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) arg_sp30))) {
                                var_r0 = 0;
                            } else {
                                var_r0 = 1;
                            }
                        }
                        if (var_r0 != 0) {
                            fn_8016106C((s32) var_r23, 3);
                            fn_80016D70((s32) var_r23, (s32) &arg_sp4C, ((s32)0));
                        }
                    }
                    if (!(M2C_FIELD(temp_r22, s16 *, 6) & 0x10)) {
                        fn_80177604();
                        fn_801775E4();
                    }
                    var_r23 += 1;
                    goto loop_25;
                }
                return;
            }
        }
    default:                                        /* switch 2 */
        return;
    case 2:                                         /* switch 1 */
        var_r23_2 = 0;
        arg_sp10 = 0;
        arg_sp40 = lbl_80387DEC;
        arg_sp44 = lbl_80387DEC;
        arg_sp48 = lbl_80387DEC;
        arg_sp10 = 0;
        arg_sp14 = 0;
        switch (arg1) {                             /* switch 2 */
        case 11:                                    /* switch 2 */
            var_r25 = -1;
            do {
                arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 0) + (M2C_FIELD(&lbl_8022A2D0, s16 *, 0x28C) * var_r25);
                arg_sp48 = (M2C_FIELD(&lbl_8022A2D0, f32 *, 0x26C) * (f32) var_r25) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 0) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x24C));
                fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                var_r25 += 1;
            } while (var_r25 < 3);
            return;
        case 12:                                    /* switch 2 */
  arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 4) * (f32) 0) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 0) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 4));
             arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 0) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 2) * 0);
            fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
            return;
        case 13:                                    /* switch 2 */
  arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 8) * (f32) 0) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 0) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 8));
             arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 0) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 4) * 0);
            fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
            return;
        case 3:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
        case 5:                                     /* switch 2 */
        case 6:                                     /* switch 2 */
            var_r23_3 = 0;
            arg_sp40 = lbl_80387DEC;
            arg_sp44 = lbl_80387DEC;
            arg_sp48 = lbl_80387DEC;
            arg_sp10 = 0;
            arg_sp10 = 0;
            arg_sp14 = 0;
            do {
                if ((s32) (var_r23_3 & 3) == (s32) (arg1 - 3)) {
                    arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 2) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 8) * var_r23_3);
                    arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 0x10) * (f32) var_r23_3) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 4) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 0x10));
                    fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                    fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                }
                var_r23_3 += 1;
            } while (var_r23_3 < 8);
            return;
        case 7:                                     /* switch 2 */
        case 8:                                     /* switch 2 */
        case 9:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
            var_r23_4 = 0;
            arg_sp40 = lbl_80387DEC;
            arg_sp44 = lbl_80387DEC;
            arg_sp48 = lbl_80387DEC;
            arg_sp10 = 0;
            arg_sp10 = 0;
            arg_sp14 = 0;
            do {
                if ((s32) (var_r23_4 & 3) == (s32) (arg1 - 7)) {
                    arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 2) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 8) * var_r23_4);
                    arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 0x10) * (f32) var_r23_4) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 4) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 0x10));
                    fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                    fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                }
                var_r23_4 += 1;
            } while (var_r23_4 < 8);
            return;
        case 1:                                     /* switch 2 */
        case 2:                                     /* switch 2 */
            var_r28 = 0;
            arg_sp40 = lbl_80387DEC;
            arg_sp44 = lbl_80387DEC;
            arg_sp48 = lbl_80387DEC;
            arg_sp10 = 0;
            arg_sp10 = 0;
            arg_sp14 = 0;
            do {
                arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 4) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 0xA) * var_r28);
                arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 0x14) * (f32) var_r28) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 8) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 0x14));
                fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                var_r28 += 1;
            } while (var_r28 < 2);
            return;
        case 0:                                     /* switch 2 */
            arg_sp40 = lbl_80387DEC;
            arg_sp44 = lbl_80387DEC;
            arg_sp48 = lbl_80387DEC;
            arg_sp10 = 0;
            arg_sp10 = 0;
            arg_sp14 = 0;
            do {
                arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 6) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 0xC) * var_r23_2);
                arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 0x18) * (f32) var_r23_2) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 0xC) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 0x18));
                fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                var_r23_2 += 1;
            } while (var_r23_2 < 2);
            return;
        case 14:                                    /* switch 2 */
            var_r27 = 0;
            do {
                var_r22 = 0;
                var_r28_2 = var_r27;
loop_52:
                if ((var_r22 < 8) && (var_r22 & 2)) {
                    arg_sp14 = M2C_FIELD(&lbl_802BD0D8, s16 *, 8) + (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x28C), s16 *, 0xE) * var_r28_2);
                    arg_sp48 = (M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x26C), f32 *, 0x1C) * (f32) var_r28_2) + (M2C_FIELD(&lbl_802BD0B0, f32 *, 0x10) + M2C_FIELD(((u8 *)&lbl_8022A2D0 + 0x24C), f32 *, 0x1C));
                    fn_80014E84((u32) &arg_spB0, (u32) &arg_sp10, 0U, (u32) &arg_sp40);
                    fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spB0, lbl_80387DE8);
                }
                var_r22 += 1;
                var_r28_2 += 1;
                if (var_r22 < 0x10) {
                    goto loop_52;
                }
                var_r23_2 += 1;
                var_r27 += 0x10;
            } while (var_r23_2 < 3);
            break;
        }
        break;
    }
}

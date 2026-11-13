#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern M2C_UNK fn_80029520();             /* extern */
extern s32 fn_8002982C();                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B338;
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_8022BDC8;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802C0310;
__declspec(section ".data") extern M2C_UNK lbl_802C031C;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern f32 lbl_80385EB8;
extern const s32 lbl_803882C8;
extern const u16 lbl_803882CC;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_803882D8;
extern const f64 lbl_803882E0;
extern const f64 lbl_803882E8;
extern const f32 lbl_803882F0;
extern const f32 lbl_803882F4;
extern f32 lbl_803882F8;
extern f32 lbl_803882FC;
extern f32 lbl_80388300;
extern const f32 lbl_80388304;
extern const f32 lbl_8038836C;
extern f32 lbl_80388374;
extern f64 lbl_80388378;
extern f64 lbl_80388380;
extern f32 lbl_80388388;
extern const f32 lbl_8038838C;
extern f32 lbl_80388390;
extern const f32 lbl_80388394;

u32 fn_80084DE4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[368] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(u32* *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(u32* *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(u32* *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(u32* *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(u16 *)(sp_frame + 0x1C))
#define arg_sp40 (*(u32* *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(M2C_UNK *)(sp_frame + 0x28))
#define arg_sp50 (*(u32* *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(u32* *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(u32* *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_sp74 (*(M2C_UNK *)(sp_frame + 0x54))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(M2C_UNK *)(sp_frame + 0x78))
#define arg_spC8 (*(M2C_UNK *)(sp_frame + 0xA8))
#define arg_spF8 (*(M2C_UNK *)(sp_frame + 0xD8))
#define arg_sp130 (*(M2C_UNK *)(sp_frame + 0x110))

    f32 (*temp_r12)(u32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_ret;
    s16 temp_r0;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s16 temp_r23_10;
    s16 temp_r23_11;
    s16 temp_r23_12;
    s16 temp_r23_13;
    s16 temp_r23_14;
    s16 temp_r23_2;
    s16 temp_r23_3;
    s16 temp_r23_4;
    s16 temp_r23_5;
    s16 temp_r23_6;
    s16 temp_r23_7;
    s16 temp_r23_8;
    s16 temp_r23_9;
    s16 temp_r24;
    s16 temp_r24_2;
    s16 temp_r24_3;
    s16 temp_r24_4;
    s16 temp_r24_5;
    s16 temp_r4_2;
    s16 temp_r4_30;
    s16 temp_r4_33;
    s16 temp_r4_34;
    s16 temp_r4_35;
    s16 temp_r4_36;
    s16 temp_r4_37;
    s16 temp_r4_38;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_ctr_5;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_14;
    s32 temp_r4_15;
    s32 temp_r4_16;
    s32 temp_r4_17;
    s32 temp_r4_18;
    s32 temp_r4_19;
    s32 temp_r4_20;
    s32 temp_r4_22;
    s32 temp_r4_23;
    s32 temp_r4_24;
    s32 temp_r4_25;
    s32 temp_r4_26;
    s32 temp_r4_27;
    s32 temp_r4_28;
    s32 temp_r4_29;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r5_10;
    s32 temp_r5_11;
    s32 temp_r5_12;
    s32 temp_r5_13;
    s32 temp_r5_14;
    s32 temp_r5_15;
    s32 temp_r5_16;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r5_7;
    s32 temp_r5_8;
    s32 temp_r5_9;
    s32 temp_ret_3;
    s8 temp_r25_10;
    s8 temp_r4_32;
    u32 *temp_r3_28;
    u32 *temp_r3_29;
    u32 *temp_r3_30;
    u32 *temp_r4_31;
    u32 *temp_r5_22;
    u32 temp_ret_2;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r23;
    u8 temp_r25_11;
    u8 temp_r25_12;
    u8 temp_r25_6;
    u8 temp_r25_7;
    u8 temp_r25_8;
    u8 temp_r25_9;
    u8 temp_r3_9;
    u8 temp_r4_21;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 *temp_r24_10;
    u8 *temp_r24_11;
    u8 *temp_r24_12;
    u8 *temp_r24_13;
    u8 *temp_r24_14;
    u8 *temp_r24_15;
    u8 *temp_r24_16;
    u8 *temp_r24_6;
    u8 *temp_r24_7;
    u8 *temp_r24_8;
    u8 *temp_r24_9;
    u8 *temp_r25;
    u8 *temp_r25_13;
    u8 *temp_r25_14;
    u8 *temp_r25_2;
    u8 *temp_r25_3;
    u8 *temp_r25_4;
    u8 *temp_r25_5;
    u8 *temp_r26;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_16;
    u8 *temp_r3_17;
    u8 *temp_r3_18;
    u8 *temp_r3_19;
    u8 *temp_r3_20;
    u8 *temp_r3_21;
    u8 *temp_r3_22;
    u8 *temp_r3_23;
    u8 *temp_r3_24;
    u8 *temp_r3_25;
    u8 *temp_r3_26;
    u8 *temp_r3_27;
    u8 *temp_r3_2;
    u8 *temp_r3_31;
    u8 *temp_r3_32;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r4;
    u8 *temp_r5_17;
    u8 *temp_r5_18;
    u8 *temp_r5_19;
    u8 *temp_r5_20;
    u8 *temp_r5_21;
    u8 *temp_r6_10;
    u8 *temp_r6_5;
    u8 *temp_r6_6;
    u8 *temp_r6_7;
    u8 *temp_r6_8;
    u8 *temp_r6_9;
    f64 phi_f0;
    s32 phi_r4;
    s32 phi_r4_2;
    s32 phi_r4_3;
    s32 phi_r4_4;
    s32 phi_r4_5;
    s32 phi_ctr;
    s32 phi_r5;
    u8 phi_r4_6;
    s32 phi_r4_7;
    s32 phi_r4_8;
    s32 phi_r4_9;
    s32 phi_r4_10;
    s32 phi_r4_11;
    s32 phi_ctr_2;
    s32 phi_r5_2;
    u8 phi_r4_12;
    s32 phi_r4_13;
    s32 phi_r4_14;
    s32 phi_r4_15;
    s32 phi_r4_16;
    s32 phi_r4_17;
    s32 phi_ctr_3;
    s32 phi_r5_3;
    u8 phi_r4_18;
    s32 phi_r6;
    f32 phi_f1;
    u32 phi_r4_19;
    s32 phi_r4_20;
    s32 phi_r4_21;
    s32 phi_r4_22;
    s32 phi_r4_23;
    s32 phi_r4_24;
    s32 phi_ctr_4;
    s32 phi_r5_4;
    u8 phi_r4_25;
    s32 phi_r0;
    f32 phi_f2;
    s16 phi_r0_2;
    f32 phi_f1_2;
    f32 phi_f2_2;
    u8 phi_r4_26;
    u8 phi_r4_27;
    u8 phi_r4_28;
    u32 phi_r0_3;
    u8 *phi_r5_5;
    s32 phi_ctr_5;
    s8 phi_r4_29;
    s16 phi_r4_30;
    s16 phi_r4_31;
    s16 phi_r4_32;
    s16 phi_r4_33;
    s16 phi_r4_34;
    s16 phi_r4_35;
    s32 phi_r5_6;
    s32 phi_r5_7;
    s32 phi_r5_8;
    s32 phi_r5_9;
    s8 phi_r4_36;

    temp_r4 = M2C_FIELD(arg0, void **, 0x104);
    __typeof__(fn_80094B80((s32) temp_r3_12, temp_r4_18, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */))) __m2c_bw1;
    __typeof__(fn_80094B80((s32) temp_r24_9, (s8) temp_r25_8 + 0x35, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */))) __m2c_bw2;
    __typeof__(fn_80094B80((s32) temp_r3_13, temp_r4_19, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */))) __m2c_bw3;
    __typeof__(fn_80094B80((s32) temp_r24_10, (s8) temp_r25_9 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */))) __m2c_bw4;
    __typeof__(fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (u32) temp_r4_30, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw5;
    __typeof__(fn_800295F4((s32) (M2C_FIELD(arg0, void **, 0x104) + 0x154), 0, arg0 + 0x378)) __m2c_bw6;
    f32 __m2c_bw7;
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, s8 *, 0x234) = -1;
    }
    temp_r30 = (u8 *)&lbl_8022C1E0 + 8;
    temp_r0 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
        if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0x21) != 0) {
            fn_80094D18(arg0 + 0x330, (s32) M2C_FIELD(temp_r3_2, s16 *, 6), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        }
        break;
    case 1:                                         /* switch 1 */
        if ((s8) M2C_FIELD(arg0, u8 *, 0x351) != 0) {
            fn_80094D18((s32) M2C_FIELD(arg0, void **, 0x32C), (s32) M2C_FIELD(arg0, s16 *, 0x336), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        }
        break;
    }
    if (((s32) M2C_FIELD(arg0, u8 *, 0x1FF) == 9) && ((s8) M2C_FIELD(arg0, u8 *, 0x216) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x216) = 0U;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
            M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_8038836C;
        }
    }
    temp_f4 = lbl_80385AF8 / lbl_803882D8;
    temp_r26 = (u8 *)&lbl_8022BDC8 + 8;
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x164) * temp_f4;
    temp_f8 = M2C_FIELD(arg0, f32 *, 0x160) * temp_f4;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x168) * temp_f4;
    temp_f5 = (temp_f6 * M2C_FIELD(arg0, f32 *, 0x2AC)) + ((temp_f8 * M2C_FIELD(arg0, f32 *, 0x2A4)) + (temp_f7 * M2C_FIELD(arg0, f32 *, 0x2A8)));
    M2C_FIELD(&lbl_802C0310, f32 *, 0) = temp_f5;
    temp_f4_2 = (temp_f6 * M2C_FIELD(arg0, f32 *, 0x2B8)) + ((temp_f8 * M2C_FIELD(arg0, f32 *, 0x2B0)) + (temp_f7 * M2C_FIELD(arg0, f32 *, 0x2B4)));
    M2C_FIELD(&lbl_802C0310, f32 *, 4) = temp_f4_2;
    temp_f1 = (temp_f6 * M2C_FIELD(arg0, f32 *, 0x2C4)) + ((temp_f8 * M2C_FIELD(arg0, f32 *, 0x2BC)) + (temp_f7 * M2C_FIELD(arg0, f32 *, 0x2C0)));
    M2C_FIELD(&lbl_802C0310, f32 *, 8) = temp_f1;
    temp_f6_2 = __fres(*(temp_r26 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)));
    temp_f0 = temp_f5 * temp_f6_2;
    temp_f5_2 = temp_f4_2 * temp_f6_2;
    temp_f4_3 = temp_f1 * temp_f6_2;
    M2C_FIELD(&lbl_802C0310, f32 *, 0) = temp_f0;
    M2C_FIELD(&lbl_802C0310, f32 *, 4) = temp_f5_2;
    M2C_FIELD(&lbl_802C0310, f32 *, 8) = temp_f4_3;
    temp_f1_2 = (temp_f4_3 * temp_f4_3) + ((temp_f0 * temp_f0) + (temp_f5_2 * temp_f5_2));
    if (lbl_803882D4 == temp_f1_2) {
        phi_f0 = lbl_803882E0;
    } else {
        phi_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
    }
    lbl_80385EB8 = (f32) phi_f0;
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(&lbl_802C031C, f32 *, 0) = (f32) ((f32) temp_r4_2 * temp_f6_2);
    M2C_FIELD(&lbl_802C031C, f32 *, 4) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0x15C) * temp_f6_2);
    M2C_FIELD(&lbl_802C031C, f32 *, 8) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0x15E) * temp_f6_2);
    temp_r12 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), f32 (**)(u32), 4);
    phi_f1 = (f32) lbl_803882E8;
    phi_r4_19 = temp_r4_2 ^ 0x80000000;
    if (temp_r12 != NULL) {
        temp_ret = temp_r12(arg0);
        phi_f1 = temp_ret;
        phi_r4_19 = (u32) (*( u64 *)(void *)&(temp_ret));
    }
    if (((u16) M2C_FIELD(arg0, u16 *, 0x24E) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x10C) == 0)) {
        M2C_FIELD(arg0, s8 *, 0x10F) = 1;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1FF);
    if ((u32) (s8) temp_r0_2 <= 9U) {
        switch ((s8) temp_r0_2) {                   /* switch 2 */
        case 1:                                     /* switch 2 */
            temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x1FE);
            if ((s8) temp_r0_3 == 3) {
                temp_r25 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_3 = arg0 + 0x330;
                temp_r24 = *(temp_r30 + ((s8) temp_r0_3 * 0xC));
                if ((temp_r24 != 0) && ((s16) M2C_FIELD(temp_r3_3, s16 *, 6) != 0x46)) {
                    fn_80094B80((s32) temp_r3_3, 0x46, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r24 == 1) {
                        fn_80094B80((s32) temp_r25, 0x46, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            } else {
                temp_r25_2 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_4 = arg0 + 0x330;
                temp_r24_2 = *(temp_r30 + ((s8) temp_r0_3 * 0xC));
                if ((temp_r24_2 != 0) && ((s16) M2C_FIELD(temp_r3_4, s16 *, 6) != 0x32)) {
                    fn_80094B80((s32) temp_r3_4, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r24_2 == 1) {
                        fn_80094B80((s32) temp_r25_2, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            }
            temp_r6 = M2C_FIELD(arg0, u8 *, 0x11C);
            if ((s8) temp_r6 != 0) {
                temp_r7 = M2C_FIELD(arg0, u8 *, 0x213);
                phi_r4 = (s32) (s8) temp_r7;
                phi_ctr = 4;
                phi_r5 = 0;
                phi_r5_6 = 0;
loop_36:
                temp_r4_3 = phi_r4 + (s8) temp_r6;
                phi_r4_2 = temp_r4_3;
                phi_r4_6 = (u8) temp_r4_3;
                if (temp_r4_3 < 0) {
                    phi_r4_2 = 0x10;
                    phi_r4_6 = 0x10U;
                } else if (temp_r4_3 >= 0x11) {
                    phi_r4_2 = 0;
                    phi_r4_6 = 0U;
                }
                if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_2 + 0x202)) * 2) + 0x21A)) == 0) {
                    temp_r4_4 = phi_r4_2 + (s8) temp_r6;
                    temp_r5 = phi_r5_6 + 1;
                    phi_r4_3 = temp_r4_4;
                    phi_r5 = temp_r5;
                    phi_r4_6 = (u8) temp_r4_4;
                    if (temp_r4_4 < 0) {
                        phi_r4_3 = 0x10;
                        phi_r4_6 = 0x10U;
                    } else if (temp_r4_4 >= 0x11) {
                        phi_r4_3 = 0;
                        phi_r4_6 = 0U;
                    }
                    if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_3 + 0x202)) * 2) + 0x21A)) == 0) {
                        temp_r4_5 = phi_r4_3 + (s8) temp_r6;
                        temp_r5_2 = temp_r5 + 1;
                        phi_r4_4 = temp_r4_5;
                        phi_r5 = temp_r5_2;
                        phi_r4_6 = (u8) temp_r4_5;
                        if (temp_r4_5 < 0) {
                            phi_r4_4 = 0x10;
                            phi_r4_6 = 0x10U;
                        } else if (temp_r4_5 >= 0x11) {
                            phi_r4_4 = 0;
                            phi_r4_6 = 0U;
                        }
                        if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_4 + 0x202)) * 2) + 0x21A)) == 0) {
                            temp_r4_6 = phi_r4_4 + (s8) temp_r6;
                            temp_r5_3 = temp_r5_2 + 1;
                            phi_r4 = temp_r4_6;
                            phi_r4_5 = temp_r4_6;
                            phi_r5 = temp_r5_3;
                            phi_r4_6 = (u8) temp_r4_6;
                            if (temp_r4_6 < 0) {
                                phi_r4 = 0x10;
                                phi_r4_5 = 0x10;
                                phi_r4_6 = 0x10U;
                            } else if (temp_r4_6 >= 0x11) {
                                phi_r4 = 0;
                                phi_r4_5 = 0;
                                phi_r4_6 = 0U;
                            }
                            if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_5 + 0x202)) * 2) + 0x21A)) == 0) {
                                temp_r5_4 = temp_r5_3 + 1;
                                temp_ctr = phi_ctr - 1;
                                phi_ctr = temp_ctr;
                                phi_r5 = temp_r5_4;
                                phi_r5 = temp_r5_4;
                                phi_r5_6 = temp_r5_4;
                                if (temp_ctr != 0) {
                                    goto loop_36;
                                }
                            }
                        }
                    }
                }
                if (phi_r5 < 0x10) {
                    M2C_FIELD(arg0, u8 *, 0x213) = phi_r4_6;
                    M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + phi_r4_6), u8 *, 0x202);
                } else {
                    M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + (s8) temp_r7), u8 *, 0x202);
                }
            }
            if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
                temp_r3_5 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 2U;
                temp_r25_3 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r24_3 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if ((temp_r24_3 != 0) && ((s16) M2C_FIELD(temp_r3_5, s16 *, 6) != 0x33)) {
                    fn_80094B80((s32) temp_r3_5, 0x33, M2C_ERROR(/* Read from unset register $r5 */), (s32) (s8) temp_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r24_3 == 1) {
                        fn_80094B80((s32) temp_r25_3, 0x33, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            } else if ((s8) M2C_FIELD(arg0, u8 *, 0x201) != (s8) M2C_FIELD(arg0, u8 *, 0x200)) {
                temp_r3_6 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 7U;
                temp_r25_4 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r24_4 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if ((temp_r24_4 != 0) && ((s16) M2C_FIELD(temp_r3_6, s16 *, 6) != 0x9F)) {
                    fn_80094B80((s32) temp_r3_6, 0x9F, M2C_ERROR(/* Read from unset register $r5 */), (s32) (s8) temp_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r24_4 == 1) {
                        fn_80094B80((s32) temp_r25_4, 0x9F, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            }
            break;
        case 2:                                     /* switch 2 */
            temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x1FE);
            if ((s8) temp_r0_4 == 3) {
                temp_r23 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r25_5 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_7 = arg0 + 0x330;
                temp_r24_5 = *(temp_r30 + ((s8) temp_r0_4 * 0xC));
                if (temp_r24_5 != 0) {
                    temp_r4_7 = (s8) temp_r23 + 0x35;
                    if ((s16) M2C_FIELD(temp_r3_7, s16 *, 6) != temp_r4_7) {
                        fn_80094B80((s32) temp_r3_7, temp_r4_7, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        if (temp_r24_5 == 1) {
                            fn_80094B80((s32) temp_r25_5, (s8) temp_r23 + 0x35, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        }
                    }
                }
            } else {
                temp_r25_6 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_6 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_8 = arg0 + 0x330;
                temp_r23_2 = *(temp_r30 + ((s8) temp_r0_4 * 0xC));
                if (temp_r23_2 != 0) {
                    temp_r4_8 = (s8) temp_r25_6 + 0x21;
                    if ((s16) M2C_FIELD(temp_r3_8, s16 *, 6) != temp_r4_8) {
                        fn_80094B80((s32) temp_r3_8, temp_r4_8, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        if (temp_r23_2 == 1) {
                            fn_80094B80((s32) temp_r24_6, (s8) temp_r25_6 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        }
                    }
                }
            }
            if ((s16) M2C_FIELD((arg0 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 2)), s16 *, 0x21A) == 0) {
                temp_r6_2 = M2C_FIELD(arg0, u8 *, 0x213);
                phi_r4_7 = (s32) (s8) temp_r6_2;
                phi_ctr_2 = 4;
                phi_r5_2 = 0;
                phi_r6 = (s32) temp_r6_2;
                phi_r5_7 = 0;
loop_81:
                temp_r4_9 = phi_r4_7 + 1;
                phi_r4_8 = temp_r4_9;
                phi_r4_12 = (u8) temp_r4_9;
                if (temp_r4_9 < 0) {
                    phi_r4_8 = 0x10;
                    phi_r4_12 = 0x10U;
                } else if (temp_r4_9 >= 0x11) {
                    phi_r4_8 = 0;
                    phi_r4_12 = 0U;
                }
                if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_8 + 0x202)) * 2) + 0x21A)) == 0) {
                    temp_r4_10 = phi_r4_8 + 1;
                    temp_r5_5 = phi_r5_7 + 1;
                    phi_r4_9 = temp_r4_10;
                    phi_r5_2 = temp_r5_5;
                    phi_r4_12 = (u8) temp_r4_10;
                    if (temp_r4_10 < 0) {
                        phi_r4_9 = 0x10;
                        phi_r4_12 = 0x10U;
                    } else if (temp_r4_10 >= 0x11) {
                        phi_r4_9 = 0;
                        phi_r4_12 = 0U;
                    }
                    if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_9 + 0x202)) * 2) + 0x21A)) == 0) {
                        temp_r4_11 = phi_r4_9 + 1;
                        temp_r5_6 = temp_r5_5 + 1;
                        phi_r4_10 = temp_r4_11;
                        phi_r5_2 = temp_r5_6;
                        phi_r4_12 = (u8) temp_r4_11;
                        if (temp_r4_11 < 0) {
                            phi_r4_10 = 0x10;
                            phi_r4_12 = 0x10U;
                        } else if (temp_r4_11 >= 0x11) {
                            phi_r4_10 = 0;
                            phi_r4_12 = 0U;
                        }
                        if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_10 + 0x202)) * 2) + 0x21A)) == 0) {
                            temp_r4_12 = phi_r4_10 + 1;
                            temp_r5_7 = temp_r5_6 + 1;
                            phi_r4_7 = temp_r4_12;
                            phi_r4_11 = temp_r4_12;
                            phi_r5_2 = temp_r5_7;
                            phi_r4_12 = (u8) temp_r4_12;
                            if (temp_r4_12 < 0) {
                                phi_r4_7 = 0x10;
                                phi_r4_11 = 0x10;
                                phi_r4_12 = 0x10U;
                            } else if (temp_r4_12 >= 0x11) {
                                phi_r4_7 = 0;
                                phi_r4_11 = 0;
                                phi_r4_12 = 0U;
                            }
                            if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_11 + 0x202)) * 2) + 0x21A)) == 0) {
                                temp_r5_8 = temp_r5_7 + 1;
                                temp_ctr_2 = phi_ctr_2 - 1;
                                phi_ctr_2 = temp_ctr_2;
                                phi_r5_2 = temp_r5_8;
                                phi_r5_2 = temp_r5_8;
                                phi_r5_7 = temp_r5_8;
                                if (temp_ctr_2 != 0) {
                                    goto loop_81;
                                }
                            }
                        }
                    }
                }
                if (phi_r5_2 < 0x10) {
                    M2C_FIELD(arg0, u8 *, 0x213) = phi_r4_12;
                    M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + phi_r4_12), u8 *, 0x202);
                } else {
                    M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + (s8) temp_r6_2), u8 *, 0x202);
                }
            } else {
                temp_r6_3 = M2C_FIELD(arg0, u8 *, 0x11C);
                phi_r6 = (s32) (s8) temp_r6_3;
                if ((s8) temp_r6_3 != 0) {
                    temp_r7_2 = M2C_FIELD(arg0, u8 *, 0x213);
                    phi_r4_13 = (s32) (s8) temp_r7_2;
                    phi_ctr_3 = 4;
                    phi_r5_3 = 0;
                    phi_r5_8 = 0;
loop_107:
                    temp_r4_13 = phi_r4_13 + (s8) temp_r6_3;
                    phi_r4_14 = temp_r4_13;
                    phi_r4_18 = (u8) temp_r4_13;
                    if (temp_r4_13 < 0) {
                        phi_r4_14 = 0x10;
                        phi_r4_18 = 0x10U;
                    } else if (temp_r4_13 >= 0x11) {
                        phi_r4_14 = 0;
                        phi_r4_18 = 0U;
                    }
                    if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_14 + 0x202)) * 2) + 0x21A)) == 0) {
                        temp_r4_14 = phi_r4_14 + (s8) temp_r6_3;
                        temp_r5_9 = phi_r5_8 + 1;
                        phi_r4_15 = temp_r4_14;
                        phi_r5_3 = temp_r5_9;
                        phi_r4_18 = (u8) temp_r4_14;
                        if (temp_r4_14 < 0) {
                            phi_r4_15 = 0x10;
                            phi_r4_18 = 0x10U;
                        } else if (temp_r4_14 >= 0x11) {
                            phi_r4_15 = 0;
                            phi_r4_18 = 0U;
                        }
                        if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_15 + 0x202)) * 2) + 0x21A)) == 0) {
                            temp_r4_15 = phi_r4_15 + (s8) temp_r6_3;
                            temp_r5_10 = temp_r5_9 + 1;
                            phi_r4_16 = temp_r4_15;
                            phi_r5_3 = temp_r5_10;
                            phi_r4_18 = (u8) temp_r4_15;
                            if (temp_r4_15 < 0) {
                                phi_r4_16 = 0x10;
                                phi_r4_18 = 0x10U;
                            } else if (temp_r4_15 >= 0x11) {
                                phi_r4_16 = 0;
                                phi_r4_18 = 0U;
                            }
                            if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_16 + 0x202)) * 2) + 0x21A)) == 0) {
                                temp_r4_16 = phi_r4_16 + (s8) temp_r6_3;
                                temp_r5_11 = temp_r5_10 + 1;
                                phi_r4_13 = temp_r4_16;
                                phi_r4_17 = temp_r4_16;
                                phi_r5_3 = temp_r5_11;
                                phi_r4_18 = (u8) temp_r4_16;
                                if (temp_r4_16 < 0) {
                                    phi_r4_13 = 0x10;
                                    phi_r4_17 = 0x10;
                                    phi_r4_18 = 0x10U;
                                } else if (temp_r4_16 >= 0x11) {
                                    phi_r4_13 = 0;
                                    phi_r4_17 = 0;
                                    phi_r4_18 = 0U;
                                }
                                if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_17 + 0x202)) * 2) + 0x21A)) == 0) {
                                    temp_r5_12 = temp_r5_11 + 1;
                                    temp_ctr_3 = phi_ctr_3 - 1;
                                    phi_ctr_3 = temp_ctr_3;
                                    phi_r5_3 = temp_r5_12;
                                    phi_r5_3 = temp_r5_12;
                                    phi_r5_8 = temp_r5_12;
                                    if (temp_ctr_3 != 0) {
                                        goto loop_107;
                                    }
                                }
                            }
                        }
                    }
                    if (phi_r5_3 < 0x10) {
                        M2C_FIELD(arg0, u8 *, 0x213) = phi_r4_18;
                        M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + phi_r4_18), u8 *, 0x202);
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + (s8) temp_r7_2), u8 *, 0x202);
                    }
                }
            }
            temp_r3_9 = M2C_FIELD(arg0, u8 *, 0x200);
            if (((s8) M2C_FIELD(arg0, u8 *, 0x201) != (s8) temp_r3_9) || ((s8) M2C_FIELD(arg0, u8 *, 0x215) != 0)) {
                temp_r3_10 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 7U;
                temp_r25_7 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_7 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23_3 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if (temp_r23_3 != 0) {
                    temp_r4_17 = (s8) temp_r25_7 + 0x8E;
                    if ((s16) M2C_FIELD(temp_r3_10, s16 *, 6) != temp_r4_17) {
                        fn_80094B80((s32) temp_r3_10, temp_r4_17, M2C_ERROR(/* Read from unset register $r5 */), phi_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        if (temp_r23_3 == 1) {
                            fn_80094B80((s32) temp_r24_7, (s8) temp_r25_7 + 0x8E, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        }
                    }
                }
            } else if ((M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) temp_r3_9 * 0x24)), s32 *, 0x20) & 0x10) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0)) {
                temp_r3_11 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 1U;
                temp_r24_8 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23_4 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if ((temp_r23_4 != 0) && ((s16) M2C_FIELD(temp_r3_11, s16 *, 6) != 0x34)) {
                    fn_80094B80((s32) temp_r3_11, 0x34, M2C_ERROR(/* Read from unset register $r5 */), phi_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r23_4 == 1) {
                        fn_80094B80((s32) temp_r24_8, 0x34, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            } else {
                fn_800815A4(arg0);
            }
            break;
        case 3:                                     /* switch 2 */
            temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x1FE);
            if ((s8) temp_r0_5 == 3) {
                temp_r25_8 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_9 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_12 = arg0 + 0x330;
                temp_r23_5 = *(temp_r30 + ((s8) temp_r0_5 * 0xC));
                if (temp_r23_5 != 0) {
                    temp_r4_18 = (s8) temp_r25_8 + 0x35;
                    if ((s16) M2C_FIELD(temp_r3_12, s16 *, 6) != temp_r4_18) {
                        __m2c_bw1 = (fn_80094B80((s32) temp_r3_12, temp_r4_18, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                        if (temp_r23_5 == 1) {
                            __m2c_bw2 = (fn_80094B80((s32) temp_r24_9, (s8) temp_r25_8 + 0x35, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)));
                            phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                        }
                    }
                }
            } else {
                temp_r25_9 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_10 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r3_13 = arg0 + 0x330;
                temp_r23_6 = *(temp_r30 + ((s8) temp_r0_5 * 0xC));
                if (temp_r23_6 != 0) {
                    temp_r4_19 = (s8) temp_r25_9 + 0x21;
                    if ((s16) M2C_FIELD(temp_r3_13, s16 *, 6) != temp_r4_19) {
                        __m2c_bw3 = (fn_80094B80((s32) temp_r3_13, temp_r4_19, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                        if (temp_r23_6 == 1) {
                            __m2c_bw4 = (fn_80094B80((s32) temp_r24_10, (s8) temp_r25_9 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)));
                            phi_f1 = (*( f32 *)(void *)&__m2c_bw4);
                        }
                    }
                }
            }
            if ((s8) M2C_FIELD(arg0, u8 *, 0x219) == 0) {
                temp_r3_14 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 7U;
                temp_r24_11 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23_7 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if ((temp_r23_7 != 0) && ((s16) M2C_FIELD(temp_r3_14, s16 *, 6) != 0x9F)) {
                    fn_80094B80((s32) temp_r3_14, 0x9F, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    if (temp_r23_7 == 1) {
                        fn_80094B80((s32) temp_r24_11, 0x9F, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    }
                }
            } else {
                if ((void *) M2C_FIELD(arg0, void **, 0x104) != NULL) {
                    fn_800134B4(phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_80011CCC(&arg_sp130, &arg_spF8);
                    fn_80029520(M2C_FIELD(arg0, void **, 0x104) + 0x154, &arg_sp130);
                }
                temp_r25_10 = (s8) M2C_FIELD(arg0, u8 *, 0x200);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x10C) == 0) {
                    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD5U, 0U, (u32) *((u8 *)&lbl_8022C1E0 + 0x184 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 4U;
                    if (!(M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 0xA) & 0x10)) {
                        M2C_FIELD(arg0, u8 *, 0x1FE) = 5U;
                    }
                    temp_r24_12 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r3_15 = arg0 + 0x330;
                    temp_r23_8 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if (temp_r23_8 != 0) {
                        temp_r4_20 = temp_r25_10 + 0x47;
                        if ((s16) M2C_FIELD(temp_r3_15, s16 *, 6) != temp_r4_20) {
                            if (lbl_803882D4 == M2C_FIELD(((u8 *)&lbl_8022BB20 + (temp_r25_10 * 0x24)), f32 *, 0x10)) {
                                fn_80094D18((s32) temp_r3_15, temp_r4_20, (s32) &lbl_8022BB20, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                                if (temp_r23_8 == 1) {
                                    fn_80094D18((s32) temp_r24_12, temp_r25_10 + 0x47, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                                }
                            } else {
                                fn_80094B80((s32) temp_r3_15, temp_r4_20, (s32) &lbl_8022BB20, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                                if (temp_r23_8 == 1) {
                                    fn_80094B80((s32) temp_r24_12, temp_r25_10 + 0x47, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 4:                                     /* switch 2 */
            fn_80081174(arg0, phi_r4_19, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            if ((s8) M2C_FIELD(arg0, u8 *, 0x352) != 0) {
                temp_r4_21 = M2C_FIELD(arg0, u8 *, 0x200);
                if (M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) temp_r4_21 * 0x24)), s32 *, 0x20) & 4) {
                    if ((s16) M2C_FIELD((arg0 + ((s8) temp_r4_21 * 2)), s16 *, 0x21A) == 0) {
                        temp_r6_4 = M2C_FIELD(arg0, u8 *, 0x213);
                        phi_r4_20 = (s32) (s8) temp_r6_4;
                        phi_ctr_4 = 4;
                        phi_r5_4 = 0;
                        phi_r5_9 = 0;
loop_174:
                        temp_r4_22 = phi_r4_20 + 1;
                        phi_r4_21 = temp_r4_22;
                        phi_r4_25 = (u8) temp_r4_22;
                        if (temp_r4_22 < 0) {
                            phi_r4_21 = 0x10;
                            phi_r4_25 = 0x10U;
                        } else if (temp_r4_22 >= 0x11) {
                            phi_r4_21 = 0;
                            phi_r4_25 = 0U;
                        }
                        if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_21 + 0x202)) * 2) + 0x21A)) == 0) {
                            temp_r4_23 = phi_r4_21 + 1;
                            temp_r5_13 = phi_r5_9 + 1;
                            phi_r4_22 = temp_r4_23;
                            phi_r5_4 = temp_r5_13;
                            phi_r4_25 = (u8) temp_r4_23;
                            if (temp_r4_23 < 0) {
                                phi_r4_22 = 0x10;
                                phi_r4_25 = 0x10U;
                            } else if (temp_r4_23 >= 0x11) {
                                phi_r4_22 = 0;
                                phi_r4_25 = 0U;
                            }
                            if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_22 + 0x202)) * 2) + 0x21A)) == 0) {
                                temp_r4_24 = phi_r4_22 + 1;
                                temp_r5_14 = temp_r5_13 + 1;
                                phi_r4_23 = temp_r4_24;
                                phi_r5_4 = temp_r5_14;
                                phi_r4_25 = (u8) temp_r4_24;
                                if (temp_r4_24 < 0) {
                                    phi_r4_23 = 0x10;
                                    phi_r4_25 = 0x10U;
                                } else if (temp_r4_24 >= 0x11) {
                                    phi_r4_23 = 0;
                                    phi_r4_25 = 0U;
                                }
                                if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_23 + 0x202)) * 2) + 0x21A)) == 0) {
                                    temp_r4_25 = phi_r4_23 + 1;
                                    temp_r5_15 = temp_r5_14 + 1;
                                    phi_r4_20 = temp_r4_25;
                                    phi_r4_24 = temp_r4_25;
                                    phi_r5_4 = temp_r5_15;
                                    phi_r4_25 = (u8) temp_r4_25;
                                    if (temp_r4_25 < 0) {
                                        phi_r4_20 = 0x10;
                                        phi_r4_24 = 0x10;
                                        phi_r4_25 = 0x10U;
                                    } else if (temp_r4_25 >= 0x11) {
                                        phi_r4_20 = 0;
                                        phi_r4_24 = 0;
                                        phi_r4_25 = 0U;
                                    }
                                    if ((s16) *(arg0 + (((s8) *(arg0 + (phi_r4_24 + 0x202)) * 2) + 0x21A)) == 0) {
                                        temp_r5_16 = temp_r5_15 + 1;
                                        temp_ctr_4 = phi_ctr_4 - 1;
                                        phi_ctr_4 = temp_ctr_4;
                                        phi_r5_4 = temp_r5_16;
                                        phi_r5_4 = temp_r5_16;
                                        phi_r5_9 = temp_r5_16;
                                        if (temp_ctr_4 != 0) {
                                            goto loop_174;
                                        }
                                    }
                                }
                            }
                        }
                        if (phi_r5_4 < 0x10) {
                            M2C_FIELD(arg0, u8 *, 0x213) = phi_r4_25;
                            M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + phi_r4_25), u8 *, 0x202);
                        } else {
                            M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + (s8) temp_r6_4), u8 *, 0x202);
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 6U;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 5U;
                }
            }
            break;
        case 5:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x351) != 0) {
                M2C_FIELD(arg0, u8 *, 0x1FF) = 2U;
            }
            fn_800815A4(arg0);
            break;
        case 6:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x351) != 0) {
                if ((s16) M2C_FIELD((arg0 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 2)), s16 *, 0x21A) == 0) {
                    M2C_FIELD(arg0, u8 *, 0x200) = (u8) M2C_FIELD(arg0, u8 *, 0x201);
                }
                temp_r3_16 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x1FF) = 8U;
                temp_r25_11 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_13 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23_9 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if (temp_r23_9 != 0) {
                    temp_r4_26 = (s8) temp_r25_11 + 0x7D;
                    if ((s16) M2C_FIELD(temp_r3_16, s16 *, 6) != temp_r4_26) {
                        fn_80094D18((s32) temp_r3_16, temp_r4_26, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r23_9 == 1) {
                            fn_80094D18((s32) temp_r24_13, (s8) temp_r25_11 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                }
            }
            break;
        case 7:                                     /* switch 2 */
            M2C_FIELD(arg0, s8 *, 0x135) = 0;
            if ((s8) M2C_FIELD(arg0, u8 *, 0x350) != 0) {
                temp_r3_17 = arg0 + 0x330;
                M2C_FIELD(arg0, u8 *, 0x200) = (u8) M2C_FIELD(arg0, u8 *, 0x201);
                M2C_FIELD(arg0, u8 *, 0x1FF) = 8U;
                temp_r25_12 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r24_14 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23_10 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if (temp_r23_10 != 0) {
                    temp_r4_27 = (s8) temp_r25_12 + 0x7D;
                    if ((s16) M2C_FIELD(temp_r3_17, s16 *, 6) != temp_r4_27) {
                        fn_80094D18((s32) temp_r3_17, temp_r4_27, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r23_10 == 1) {
                            fn_80094D18((s32) temp_r24_14, (s8) temp_r25_12 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                }
            }
            break;
        case 8:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x215) = 0U;
            temp_r3_18 = (u8 *)&lbl_8022BB20 + 0x20;
            if (*(temp_r3_18 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 8) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x10C) != 0) {
                    M2C_FIELD(arg0, s8 *, 0x135) = 1;
                }
            } else {
                M2C_FIELD(arg0, s8 *, 0x135) = 0;
            }
            if ((s8) M2C_FIELD(arg0, u8 *, 0x350) != 0) {
                temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x200);
                if (*(temp_r3_18 + ((s8) temp_r0_6 * 0x24)) & 0x10) {
                    temp_r3_19 = arg0 + 0x330;
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 1U;
                    temp_r24_15 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r23_11 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if ((temp_r23_11 != 0) && ((s16) M2C_FIELD(temp_r3_19, s16 *, 6) != 0x32)) {
                        fn_80094D18((s32) temp_r3_19, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r23_11 == 1) {
                            fn_80094D18((s32) temp_r24_15, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                } else {
                    temp_r3_20 = arg0 + 0x330;
                    temp_r25_13 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r23_12 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if (temp_r23_12 != 0) {
                        temp_r4_28 = (s8) temp_r0_6 + 0x21;
                        if ((s16) M2C_FIELD(temp_r3_20, s16 *, 6) != temp_r4_28) {
                            fn_80094D18((s32) temp_r3_20, temp_r4_28, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            if (temp_r23_12 == 1) {
                                fn_80094D18((s32) temp_r25_13, (s8) temp_r0_6 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            }
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 2U;
                }
            }
            break;
        case 9:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x10C) != 0) {
                fn_800815A4(arg0);
            }
            if (((s8) M2C_FIELD(arg0, u8 *, 0x351) != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x350) != 0)) {
                temp_r0_7 = M2C_FIELD(arg0, u8 *, 0x200);
                if (M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) temp_r0_7 * 0x24)), s32 *, 0x20) & 0x10) {
                    temp_r3_21 = arg0 + 0x330;
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 1U;
                    temp_r24_16 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r23_13 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if ((temp_r23_13 != 0) && ((s16) M2C_FIELD(temp_r3_21, s16 *, 6) != 0x32)) {
                        fn_80094D18((s32) temp_r3_21, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r23_13 == 1) {
                            fn_80094D18((s32) temp_r24_16, 0x32, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                } else {
                    temp_r3_22 = arg0 + 0x330;
                    temp_r25_14 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r23_14 = *(temp_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if (temp_r23_14 != 0) {
                        temp_r4_29 = (s8) temp_r0_7 + 0x21;
                        if ((s16) M2C_FIELD(temp_r3_22, s16 *, 6) != temp_r4_29) {
                            fn_80094D18((s32) temp_r3_22, temp_r4_29, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            if (temp_r23_14 == 1) {
                                fn_80094D18((s32) temp_r25_14, (s8) temp_r0_7 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            }
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 2U;
                }
            }
            break;
        }
    }
    temp_r0_8 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x32C), s16 *, 6);
    if (temp_r0_8 != 6) {
        if (temp_r0_8 < 6) {
            if (temp_r0_8 < 5) {
                if (temp_r0_8 < 3) {
                    goto block_257;
                }
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) fabs(M2C_FIELD(&lbl_802C031C, f32 *, 4) / lbl_8038838C);
                phi_r0 = 1;
            } else {
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8) / lbl_80388388);
                phi_r0 = 1;
            }
        } else if (temp_r0_8 != 9) {
            if (temp_r0_8 < 9) {
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) (((lbl_80388378 * fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8))) + fabs(M2C_FIELD(&lbl_802C0310, f32 *, 0))) / lbl_80388380);
                phi_r0 = 1;
            } else {
block_257:
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_803882D0;
                phi_r0 = 0;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x358) = (f32) fabs(-M2C_FIELD(&lbl_802C0310, f32 *, 8) / lbl_80388388);
            phi_r0 = 1;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x358) = (f32) fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8) / lbl_80388374);
        phi_r0 = 1;
    }
    if (phi_r0 != 0) {
        phi_f2 = lbl_80388390 * *(temp_r26 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC));
    } else {
        phi_f2 = lbl_803882D0;
    }
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x358);
    phi_f1_2 = temp_f1_3;
    if (temp_f1_3 < lbl_803882FC) {
        M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_803882FC;
    } else if (temp_f1_3 > phi_f2) {
        M2C_FIELD(arg0, f32 *, 0x358) = phi_f2;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x336) != 0x49) {
        M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_803882D0;
    } else {
        M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_803882F4;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) && (M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 0xA) & 0x40) && ((s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x32C), u8 *, 0x22) != 0)) {
        temp_r0_9 = M2C_FIELD(arg0, s16 *, 0x172);
        phi_r0_2 = temp_r0_9;
        if (temp_r0_9 != 5) {
            phi_r0_2 = M2C_FIELD(arg0, s16 *, 0x1A6);
        }
        temp_r4_30 = *((u8 *)&lbl_8022C1E0 + 0x138 + (phi_r0_2 * 2));
        if (temp_r4_30 > 0) {
            __m2c_bw5 = (fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (u32) temp_r4_30, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
        }
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x139) != 0) && ((s16) M2C_FIELD(arg0, s16 *, 0xDE) == 1)) {
        M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x113) != 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xE9) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0)) {
        temp_r0_10 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if (((s8) temp_r0_10 >= 1) && ((s8) temp_r0_10 <= 0xA)) {
            temp_r3_23 = M2C_FIELD(arg0, void **, 0x104);
            if (temp_r3_23 != NULL) {
                temp_ret_2 = fn_8003A388((s32) (temp_r3_23 + 0x98), (s32) arg0);
                phi_f1_2 = (*( f32 *)(void *)&(temp_ret_2));
                if (temp_ret_2 != 0) {
                    M2C_FIELD(arg0, u8 *, 0xE9) = (u8) (M2C_FIELD(arg0, u8 *, 0xE9) - 1);
                }
            }
        }
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x367) != 0) {
        M2C_FIELD(arg0, u8 *, 0x219) = 0U;
    }
    temp_r3_24 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r3_24 != NULL) {
        temp_ret_3 = fn_8002982C(temp_r3_24 + 0x154);
        phi_f1_2 = (*( f32 *)(void *)&(temp_ret_3));
        if (temp_ret_3 != 0) {
            temp_r0_11 = M2C_FIELD(arg0, u8 *, 0x1FF);
            if (((s8) temp_r0_11 != 3) && ((s8) temp_r0_11 != 4)) {
                __m2c_bw6 = (fn_800295F4((s32) (M2C_FIELD(arg0, void **, 0x104) + 0x154), 0, arg0 + 0x378));
                phi_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
            }
        }
    }
    fn_80080A34(arg0, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    fn_80080F00(arg0);
    if (((void *) M2C_FIELD(arg0, void **, 0x104) != NULL) && ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0)) {
        fn_800139B8((s32) &arg_spC8, arg0 + 0x154, 4, arg0 + 0x13C);
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80011CCC(M2C_FIELD(arg0, void **, 0x104) + 0x160, &arg_spC8);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
            phi_f2_2 = lbl_803882FC;
        } else {
            phi_f2_2 = lbl_80388300;
        }
        temp_r3_25 = M2C_FIELD(arg0, void **, 0x104);
        M2C_FIELD(temp_r3_25, f32 *, 0x1A8) = (f32) ((lbl_80385B08 * phi_f2_2) + M2C_FIELD(temp_r3_25, f32 *, 0x1A8));
        temp_r3_26 = M2C_FIELD(arg0, void **, 0x104);
        if (M2C_FIELD(temp_r3_26, f32 *, 0x1A8) < lbl_803882F8) {
            M2C_FIELD(temp_r3_26, f32 *, 0x1A8) = (f32) lbl_803882F8;
        }
        temp_r3_27 = M2C_FIELD(arg0, void **, 0x104);
        if (M2C_FIELD(temp_r3_27, f32 *, 0x1A8) > lbl_80388304) {
            M2C_FIELD(temp_r3_27, f32 *, 0x1A8) = (f32) lbl_80388304;
        }
        temp_r5_17 = M2C_FIELD(arg0, void **, 0x104);
        arg_sp40 = M2C_FIELD(temp_r5_17, u32 **, 0x1A0);
        arg_sp44 = M2C_FIELD(temp_r5_17, u32 *, 0x1A4);
        fn_800D27A8(&arg_sp40);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
            temp_r5_18 = M2C_FIELD(arg0, void **, 0x104);
            temp_r3_28 = M2C_FIELD(temp_r5_18, u32 **, 0x1A0);
            phi_r4_26 = 0U;
            if ((temp_r3_28 != NULL) && ((u32) *temp_r3_28 == (u32) M2C_FIELD(temp_r5_18, u32 *, 0x1A4))) {
                phi_r4_26 = 1U;
            }
            if (phi_r4_26 == 0) {
                arg_sp8C = M2C_FIELD(&lbl_8020B338, s32 *, 0);
                arg_sp90 = M2C_FIELD(&lbl_8020B338, s32 *, 4);
                arg_sp94 = M2C_FIELD(&lbl_8020B338, s32 *, 8);
                arg_sp38 = lbl_803882C8;
                arg_sp3C = lbl_803882CC;
                temp_r5_19 = M2C_FIELD(arg0, void **, 0x104);
                fn_800D335C((u32) &arg_sp48, (u32) (temp_r5_19 + 0x1A0), (u32) temp_r5_19, 0x2AU, (u32) &arg_sp8C, (u32) &arg_sp38, 4U, 1U, M2C_FIELD(temp_r5_19, f32 *, 0x1A8));
                temp_r6_5 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp50 = M2C_FIELD(temp_r6_5, u32 **, 0x1A0);
                arg_sp54 = M2C_FIELD(temp_r6_5, u32 *, 0x1A4);
                fn_800D2EF8(&arg_sp50, (s32) (temp_r6_5 + 0x160));
                temp_r5_20 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp58 = M2C_FIELD(temp_r5_20, u32 **, 0x1A0);
                arg_sp5C = M2C_FIELD(temp_r5_20, u32 *, 0x1A4);
                fn_800D245C(&arg_sp58);
                temp_r6_6 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp60 = M2C_FIELD(temp_r6_6, u32 **, 0x1A0);
                arg_sp64 = M2C_FIELD(temp_r6_6, u32 *, 0x1A4);
                fn_800D1D54((u32) &arg_sp60, 4U);
            }
        } else {
            fn_800D31D8(M2C_FIELD(arg0, void **, 0x104) + 0x1A0, 0, M2C_ERROR(/* Read from unset register $r5 */));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
            if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x136) < 0) {
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x136) = fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0xBCU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
        } else {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x136) = fn_80091020((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x136), lbl_803882D4);
        }
    }
    if ((void *) M2C_FIELD(arg0, void **, 0x104) != NULL) {
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x148);
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x14C);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x150);
        if (lbl_803882D4 == ((temp_f2 * temp_f2) + ((temp_f1_4 * temp_f1_4) + (temp_f0_2 * temp_f0_2)))) {

        }
        fn_800CC4C0(M2C_FIELD(arg0, void **, 0x104) + 0x21C, (void *) arg0, arg0 + 0x1B4, (void *) M2C_FIELD(arg0, s16 *, 0x1A6), (void *) (u8) ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0), (void *) (u8) (M2C_FIELD(arg0, s16 *, 0x172) == 5), NULL, M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        temp_r6_7 = M2C_FIELD(arg0, void **, 0x104);
        temp_r3_29 = M2C_FIELD(temp_r6_7, u32 **, 0x21C);
        phi_r4_27 = 0U;
        if ((temp_r3_29 != NULL) && ((u32) *temp_r3_29 == (u32) M2C_FIELD(temp_r6_7, u32 *, 0x220))) {
            phi_r4_27 = 1U;
        }
        if (phi_r4_27 != 0) {
            arg_sp30 = M2C_FIELD(temp_r6_7, u32 **, 0x21C);
            arg_sp34 = M2C_FIELD(temp_r6_7, u32 *, 0x220);
            fn_800D1D54((u32) &arg_sp30, 4U);
        }
    }
    __m2c_bw7 = (fn_80076554((u32) &arg_sp74, M2C_FIELD(arg0, f32 *, 0x13C), M2C_FIELD(arg0, f32 *, 0x144)));
    temp_f31 = (*( f32 *)(void *)&__m2c_bw7) - M2C_FIELD(arg0, f32 *, 0x140);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A6) == 0) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f31 == lbl_803882D4) {
            M2C_FIELD(arg0, u8 *, 0x3A6) = 1U;
            arg_sp80 = M2C_FIELD(arg0, f32 *, 0x13C);
            arg_sp84 = M2C_FIELD(arg0, f32 *, 0x140) + temp_f31;
            arg_sp88 = M2C_FIELD(arg0, f32 *, 0x144);
            fn_800CC16C((u32) &arg_sp80, 4U, 0U, 1U, M2C_ERROR(/* Read from unset register $r7 */), lbl_803882D0);
        }
    } else if (temp_f31 < lbl_803882F0) {
        M2C_FIELD(arg0, u8 *, 0x3A6) = 0U;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f31 == lbl_803882F4) {
        M2C_FIELD(arg0, f32 *, 0x3A8) = __fres((lbl_803882F8 * (temp_f31 * temp_f31)) + lbl_803882D0);
    } else {
        M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) lbl_803882D0;
    }
    temp_r5_21 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r5_21 != NULL) {
        temp_r6_8 = temp_r5_21 + 0x14C;
        temp_r3_30 = M2C_FIELD(temp_r5_21, u32 **, 0x14C);
        phi_r4_28 = 0U;
        if ((temp_r3_30 != NULL) && ((u32) *temp_r3_30 == (u32) M2C_FIELD(temp_r6_8, u32 *, 4))) {
            phi_r4_28 = 1U;
        }
        if ((s32) M2C_FIELD(arg0, u8 *, 0x200) == 3) {
            if (phi_r4_28 == 0) {
                fn_800D335C((u32) &arg_sp10, (u32) temp_r6_8, (u32) temp_r5_21, 0x5BU, 0U, 0U, 0U, 1U, lbl_803882D0);
                temp_r6_9 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp18 = M2C_FIELD(temp_r6_9, u32 **, 0x14C);
                arg_sp1C = M2C_FIELD(temp_r6_9, u32 *, 0x150);
                fn_800D2EF8(&arg_sp18, (s32) (temp_r6_9 + 0xA0));
                temp_r6_10 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp20 = M2C_FIELD(temp_r6_10, u32 **, 0x14C);
                arg_sp24 = M2C_FIELD(temp_r6_10, u32 *, 0x150);
                fn_800D1D54((u32) &arg_sp20, 4U);
            }
        } else if (phi_r4_28 != 0) {
            temp_r5_22 = M2C_FIELD(temp_r5_21, u32 **, 0x14C);
            arg_sp28 = temp_r5_22;
            arg_sp2C = M2C_FIELD(temp_r6_8, u32 *, 4);
            fn_800D32DC(&arg_sp28, 0, (s32) temp_r5_22, (s32) temp_r6_8);
            temp_r3_31 = M2C_FIELD(arg0, void **, 0x104);
            M2C_FIELD(temp_r3_31, u32 **, 0x14C) = NULL;
            temp_r4_31 = M2C_FIELD(temp_r3_31, u32 **, 0x14C);
            if (temp_r4_31 != NULL) {
                phi_r0_3 = *temp_r4_31;
            } else {
                phi_r0_3 = -1U;
            }
            M2C_FIELD(temp_r3_31, u32 *, 0x150) = phi_r0_3;
        }
        fn_80013454(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        fn_800139B8((s32) &arg_sp98, arg0 + 0x1E6, 4, (s32) &arg_sp68);
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80011CCC(M2C_FIELD(arg0, void **, 0x104) + 0xA0, &arg_sp98);
    }
    temp_f1_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x32C), f32 *, 0x18);
    if ((((s32) M2C_FIELD(arg0, u8 *, 0x1FE) == 0xA) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((temp_f1_5 == lbl_80388394) != 0)) && (temp_f1_5 < lbl_8038836C)) || (M2C_FIELD(arg0, f32 *, 0x268) > lbl_803882D4) || (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) > 0))) {
        M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) & 0x7FFF);
    } else {
        M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x8000);
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40)) {
        temp_r3_32 = M2C_FIELD(arg0, void **, 0x394);
        if ((temp_r3_32 != NULL) && ((s16) M2C_FIELD(temp_r3_32, s16 *, 0xDE) > 0)) {
            fn_80083C70(arg0, 0xAU, 0U, -1U);
        }
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, void **, 0x394) = NULL;
    temp_r3 = M2C_FIELD(arg0, void **, 0x104);
    phi_r4_29 = 0;
    phi_r4_36 = 0;
    if (temp_r3 != NULL) {
        phi_r5_5 = (void *) arg0;
        phi_ctr_5 = 0x11;
        do {
            if ((s16) M2C_FIELD(phi_r5_5, s16 *, 0x21A) != 0) {
                temp_r4_32 = phi_r4_36 + 1;
                phi_r4_29 = temp_r4_32;
                phi_r4_29 = temp_r4_32;
                phi_r4_36 = temp_r4_32;
            }
            temp_ctr_5 = phi_ctr_5 - 1;
            phi_r5_5 += 2;
            phi_ctr_5 = temp_ctr_5;
        } while (temp_ctr_5 != 0);
        M2C_FIELD(temp_r3, s8 *, 0x232) = phi_r4_29;
        temp_r4_33 = M2C_FIELD(temp_r3, s16 *, 0x228);
        phi_r4_30 = temp_r4_33;
        phi_r4_31 = temp_r4_33;
        if (temp_r4_33 > 0) {
            temp_r4_34 = temp_r4_33 - ((s32) lbl_80385AFC >> 4);
            phi_r4_30 = temp_r4_34;
            phi_r4_31 = temp_r4_34;
        }
        if (phi_r4_30 < 0) {
            phi_r4_31 = 0;
        }
        M2C_FIELD(temp_r3, s16 *, 0x228) = phi_r4_31;
        temp_r4_35 = M2C_FIELD(temp_r3, s16 *, 0x22A);
        phi_r4_32 = temp_r4_35;
        phi_r4_33 = temp_r4_35;
        if (temp_r4_35 > 0) {
            temp_r4_36 = temp_r4_35 - ((s32) lbl_80385AFC >> 4);
            phi_r4_32 = temp_r4_36;
            phi_r4_33 = temp_r4_36;
        }
        if (phi_r4_32 < 0) {
            phi_r4_33 = 0;
        }
        M2C_FIELD(temp_r3, s16 *, 0x22A) = phi_r4_33;
        temp_r4_37 = M2C_FIELD(temp_r3, s16 *, 0x22C);
        phi_r4_34 = temp_r4_37;
        phi_r4_35 = temp_r4_37;
        if (temp_r4_37 > 0) {
            temp_r4_38 = temp_r4_37 - ((s32) lbl_80385AFC >> 4);
            phi_r4_34 = temp_r4_38;
            phi_r4_35 = temp_r4_38;
        }
        if (phi_r4_34 < 0) {
            phi_r4_35 = 0;
        }
        M2C_FIELD(temp_r3, s16 *, 0x22C) = phi_r4_35;
    }
    return (u32) temp_r3;
}
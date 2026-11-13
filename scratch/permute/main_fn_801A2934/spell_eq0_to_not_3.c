#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217310;
__declspec(section ".data") extern u32 lbl_802971BC;
__declspec(section ".data") extern s32 lbl_8034AEB0;
__declspec(section ".data") extern M2C_UNK lbl_80350B18;

u32 fn_801A2934(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 temp_r5_3;
    s32 var_r25;
    s32 var_r29;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void **temp_r3_3;
    void **temp_r3_5;
    void *temp_r5;
    void *temp_r5_2;

    if ((arg0 == 0) || (arg1 == 0) || (arg2 == 0)) {
        return fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x634));
    }
    if ((s32) M2C_FIELD(&lbl_80350B18, s32 *, 0) == 0) {
        temp_r0 = M2C_FIELD(arg0, u8 *, 1);
        switch ((s8) temp_r0) {                     /* switch 1; irregular */
        case 3:                                     /* switch 1 */
        case 4:                                     /* switch 1 */
            fn_80198180(M2C_FIELD(arg0, void **, 4));
            M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((s32)0);
            temp_r26 = fn_801981FC(M2C_FIELD(arg0, void **, 4));
            if (!arg0) {
                fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x350));
                var_r29 = -1;
            } else {
                temp_r3_3 = M2C_FIELD(arg0, void ***, 0x18);
                if (temp_r3_3 != NULL) {
                    temp_r5 = *temp_r3_3;
                    temp_r3_4 = M2C_FIELD(temp_r5, u32 (**)(M2C_UNK, void *), 0x24)(1, temp_r5);
                    var_r29 = (s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1;
                } else {
                    var_r29 = 0;
                }
            }
            fn_801A55CC(M2C_FIELD(arg0, s32 *, 0xC));
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) + (temp_r26 - (((s32)0) + var_r29)));
            break;
        case 5:                                     /* switch 1 */
            fn_801980F0(M2C_FIELD(arg0, void **, 4));
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) ((s32)0);
            fn_80198180(M2C_FIELD(arg0, void **, 4));
            M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((s32)0);
            fn_80198138(M2C_FIELD(arg0, void **, 4));
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg1, M2C_UNK *, 0) * (0x10 / (s32) ((s32)0)));
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg1, M2C_UNK *, 0) + M2C_FIELD(arg0, s32 *, 0xA4));
            break;
        default:                                    /* switch 1 */
            M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
            M2C_FIELD(arg2, M2C_UNK *, 0) = 1;
            break;
        }
        temp_r3_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
        M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3_2 + M2C_FIELD(arg0, s32 *, 0x88));
        return (u32) temp_r3_2;
    }
    M2C_FIELD(&lbl_80350B18, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_80217310, f32 *, 0x294);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 1);
    switch ((s8) temp_r0_2) {                       /* switch 2; irregular */
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
        if ((s8) M2C_FIELD(arg0, u8 *, 0x72) == 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C) + ((lbl_8034AEB0 - M2C_FIELD(arg0, s32 *, 0xA0)) * 0x64));
        } else {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
        }
        temp_r0_3 = M2C_FIELD(arg0, u8 *, 1);
        switch ((s8) temp_r0_3) {                   /* switch 3; irregular */
        case 3:                                     /* switch 3 */
        case 4:                                     /* switch 3 */
            fn_80198180(M2C_FIELD(arg0, void **, 4));
            sp8 = ((s32)0);
            temp_r26_2 = fn_801981FC(M2C_FIELD(arg0, void **, 4));
            if (arg0 == 0) {
                fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x350));
                var_r25 = -1;
            } else {
                temp_r3_5 = M2C_FIELD(arg0, void ***, 0x18);
                if (temp_r3_5 != NULL) {
                    temp_r5_2 = *temp_r3_5;
                    temp_r3_6 = M2C_FIELD(temp_r5_2, u32 (**)(M2C_UNK, void *), 0x24)(1, temp_r5_2);
                    var_r25 = (s32) ((temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1;
                } else {
                    var_r25 = 0;
                }
            }
            fn_801A55CC(M2C_FIELD(arg0, s32 *, 0xC));
            spC = M2C_FIELD(arg0, s32 *, 0xA4) + (temp_r26_2 - (((s32)0) + var_r25));
            break;
        case 5:                                     /* switch 3 */
            fn_801980F0(M2C_FIELD(arg0, void **, 4));
            spC = ((s32)0);
            fn_80198180(M2C_FIELD(arg0, void **, 4));
            sp8 = ((s32)0);
            fn_80198138(M2C_FIELD(arg0, void **, 4));
            temp_r3_7 = spC * (0x10 / (s32) ((s32)0));
            spC = temp_r3_7;
            spC = temp_r3_7 + M2C_FIELD(arg0, s32 *, 0xA4);
            break;
        default:                                    /* switch 3 */
            spC = 0;
            sp8 = 1;
            break;
        }
        temp_r4 = spC + M2C_FIELD(arg0, s32 *, 0x88);
        spC = temp_r4;
        temp_f3 = (f32) temp_r4 / (f32) sp8;
        temp_f2 = (f32) M2C_FIELD(arg1, M2C_UNK *, 0);
        temp_f1 = M2C_FIELD(&lbl_80217310, f32 *, 0x65C) * (temp_f3 - (temp_f2 / (f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48)));
        M2C_FIELD(&lbl_80350B18, f32 *, 0x44) = temp_f1;
        if ((temp_f1 > M2C_FIELD(&lbl_80217310, f32 *, 0x660)) || (temp_f1 < M2C_FIELD(&lbl_80217310, f32 *, 0x664))) {
            if ((u32) lbl_802971BC == 1U) {
                temp_r25 = M2C_FIELD(&lbl_80350B18, s32 *, 0);
                M2C_FIELD(&lbl_80350B18, s32 *, 0) = 0;
                fn_801A2934(arg0, (u32) &spC, (u32) &sp8, temp_f1, temp_f2, temp_f3);
                M2C_FIELD(&lbl_80350B18, s32 *, 0) = temp_r25;
                M2C_FIELD(&lbl_80350B18, s32 *, 0x18) = (s32) (M2C_FIELD(&lbl_80350B18, s32 *, 0x18) + 1);
            }
            M2C_FIELD(arg0, s32 *, 0x9C) = fn_801EFB1C((f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48) * ((f32) spC / (f32) sp8), (f32) M2C_FIELD(&lbl_80217310, f64 *, 0x90));
            M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
        }
        break;
    case 5:                                         /* switch 2 */
        fn_801980F0(M2C_FIELD(arg0, void **, 4));
        spC = ((s32)0);
        fn_80198180(M2C_FIELD(arg0, void **, 4));
        sp8 = ((s32)0);
        fn_80198138(M2C_FIELD(arg0, void **, 4));
        temp_r5_3 = spC * (0x10 / (s32) ((s32)0));
        spC = temp_r5_3;
        M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) ((f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48) * ((f32) temp_r5_3 / (f32) sp8));
        M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C) + M2C_FIELD(arg1, M2C_UNK *, 0) + 1);
        break;
    default:                                        /* switch 2 */
        M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
        break;
    }
    temp_r3 = M2C_FIELD(arg1, M2C_UNK *, 0);
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3 + M2C_FIELD(arg0, s32 *, 0x88));
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48);
    return (u32) temp_r3;
}

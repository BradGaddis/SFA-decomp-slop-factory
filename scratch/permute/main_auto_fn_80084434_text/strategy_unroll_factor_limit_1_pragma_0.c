#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_80032404();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388320;

void fn_80084434(u32 arg0, u32 arg1) {
    s16 temp_r3_2;
    s16 temp_r4_10;
    s16 temp_r4_11;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s16 temp_r4_5;
    s16 temp_r4_6;
    s16 temp_r4_7;
    s16 temp_r4_8;
    s16 temp_r4_9;
    s32 var_ctr;
    s32 var_ctr_10;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_7;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    s32 var_r3;
    s32 var_r3_10;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r3_8;
    s32 var_r3_9;
    u32 var_r31;
    u8 temp_r3_3;
    void *temp_r3;
    void *temp_r4;

    var_r31 = -1U;
    if (arg1 >= 0) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x104);
        if (temp_r3 != NULL) {
            M2C_FIELD(temp_r3, s8 *, 0x233) = (s8) arg1;
            temp_r4 = M2C_FIELD(arg0, void **, 0x104);
            temp_r3_2 = M2C_FIELD(temp_r4, s16 *, 0x230);
            if (temp_r3_2 < 0x270F) {
                M2C_FIELD(temp_r4, s16 *, 0x230) = (s16) (temp_r3_2 + 1);
            }
        }
        switch (arg1) {
        case 14:
            fn_80032348(arg0, arg1);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x98U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 15:
            fn_80032348(arg0, arg1);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x93U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            var_r31 = arg1;
            break;
        case 16:
            fn_80032348(arg0, arg1);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x93U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            var_r31 = arg1;
            break;
        case 0:
            temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x21C);
            if (temp_r4_2 >= 0) {
                var_r0 = temp_r4_2 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x28);
                if (var_r0 < 0) {
                    var_r0 = 0;
                }
                if (var_r0 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x2C)) {
                    var_r0 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x2C);
                }
                M2C_FIELD(arg0, s16 *, 0x21C) = (s16) var_r0;
            }
            var_r3 = 0;
            var_ctr = 0x11;
loop_16:
            if ((s8) M2C_FIELD(arg0 + (var_r3 + 0x202), M2C_UNK *, 0) != 1) {
                var_r3 += 1;
                var_ctr -= 1;
                if (var_ctr != 0) {
                    goto loop_16;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 1:
            temp_r4_3 = M2C_FIELD(arg0, s16 *, 0x21E);
            if (temp_r4_3 >= 0) {
                var_r0_2 = temp_r4_3 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x4C);
                if (var_r0_2 < 0) {
                    var_r0_2 = 0;
                }
                if (var_r0_2 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x50)) {
                    var_r0_2 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x50);
                }
                M2C_FIELD(arg0, s16 *, 0x21E) = (s16) var_r0_2;
            }
            var_r3_2 = 0;
            var_ctr_2 = 0x11;
loop_26:
            if ((s8) M2C_FIELD(arg0 + (var_r3_2 + 0x202), M2C_UNK *, 0) != 2) {
                var_r3_2 += 1;
                var_ctr_2 -= 1;
                if (var_ctr_2 != 0) {
                    goto loop_26;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 2:
            temp_r4_4 = M2C_FIELD(arg0, s16 *, 0x222);
            if (temp_r4_4 >= 0) {
                var_r0_3 = temp_r4_4 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x94);
                if (var_r0_3 < 0) {
                    var_r0_3 = 0;
                }
                if (var_r0_3 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x98)) {
                    var_r0_3 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x98);
                }
                M2C_FIELD(arg0, s16 *, 0x222) = (s16) var_r0_3;
            }
            var_r3_3 = 0;
            var_ctr_3 = 0x11;
loop_36:
            if ((s8) M2C_FIELD(arg0 + (var_r3_3 + 0x202), M2C_UNK *, 0) != 4) {
                var_r3_3 += 1;
                var_ctr_3 -= 1;
                if (var_ctr_3 != 0) {
                    goto loop_36;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 3:
            temp_r4_5 = M2C_FIELD(arg0, s16 *, 0x224);
            if (temp_r4_5 >= 0) {
                var_r0_4 = temp_r4_5 + M2C_FIELD(&lbl_8022BB20, s16 *, 0xB8);
                if (var_r0_4 < 0) {
                    var_r0_4 = 0;
                }
                if (var_r0_4 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0xBC)) {
                    var_r0_4 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0xBC);
                }
                M2C_FIELD(arg0, s16 *, 0x224) = (s16) var_r0_4;
            }
            var_r3_4 = 0;
            var_ctr_4 = 0x11;
loop_46:
            if ((s8) M2C_FIELD(arg0 + (var_r3_4 + 0x202), M2C_UNK *, 0) != 5) {
                var_r3_4 += 1;
                var_ctr_4 -= 1;
                if (var_ctr_4 != 0) {
                    goto loop_46;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 8:
            temp_r4_6 = M2C_FIELD(arg0, s16 *, 0x234);
            if (temp_r4_6 >= 0) {
                var_r0_5 = temp_r4_6 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x1D8);
                if (var_r0_5 < 0) {
                    var_r0_5 = 0;
                }
                if (var_r0_5 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x1DC)) {
                    var_r0_5 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x1DC);
                }
                M2C_FIELD(arg0, s16 *, 0x234) = (s16) var_r0_5;
            }
            var_r3_5 = 0;
            var_ctr_5 = 0x11;
loop_56:
            if ((s8) M2C_FIELD(arg0 + (var_r3_5 + 0x202), M2C_UNK *, 0) != 0xD) {
                var_r3_5 += 1;
                var_ctr_5 -= 1;
                if (var_ctr_5 != 0) {
                    goto loop_56;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 4:
            temp_r4_7 = M2C_FIELD(arg0, s16 *, 0x226);
            if (temp_r4_7 >= 0) {
                var_r0_6 = temp_r4_7 + M2C_FIELD(&lbl_8022BB20, s16 *, 0xDC);
                if (var_r0_6 < 0) {
                    var_r0_6 = 0;
                }
                if (var_r0_6 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0xE0)) {
                    var_r0_6 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0xE0);
                }
                M2C_FIELD(arg0, s16 *, 0x226) = (s16) var_r0_6;
            }
            var_r3_6 = 0;
            var_ctr_6 = 0x11;
loop_66:
            if ((s8) M2C_FIELD(arg0 + (var_r3_6 + 0x202), M2C_UNK *, 0) != 6) {
                var_r3_6 += 1;
                var_ctr_6 -= 1;
                if (var_ctr_6 != 0) {
                    goto loop_66;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 7:
            temp_r4_8 = M2C_FIELD(arg0, s16 *, 0x236);
            if (temp_r4_8 >= 0) {
                var_r0_7 = temp_r4_8 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x1FC);
                if (var_r0_7 < 0) {
                    var_r0_7 = 0;
                }
                if (var_r0_7 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x200)) {
                    var_r0_7 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x200);
                }
                M2C_FIELD(arg0, s16 *, 0x236) = (s16) var_r0_7;
            }
            var_r3_7 = 0;
            var_ctr_7 = 0x11;
loop_76:
            if ((s8) M2C_FIELD(arg0 + (var_r3_7 + 0x202), M2C_UNK *, 0) != 0xE) {
                var_r3_7 += 1;
                var_ctr_7 -= 1;
                if (var_ctr_7 != 0) {
                    goto loop_76;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 6:
            temp_r4_9 = M2C_FIELD(arg0, s16 *, 0x22C);
            if (temp_r4_9 >= 0) {
                var_r0_8 = temp_r4_9 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x148);
                if (var_r0_8 < 0) {
                    var_r0_8 = 0;
                }
                if (var_r0_8 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x14C)) {
                    var_r0_8 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x14C);
                }
                M2C_FIELD(arg0, s16 *, 0x22C) = (s16) var_r0_8;
            }
            var_r3_8 = 0;
            var_ctr_8 = 0x11;
loop_86:
            if ((s8) M2C_FIELD(arg0 + (var_r3_8 + 0x202), M2C_UNK *, 0) != 9) {
                var_r3_8 += 1;
                var_ctr_8 -= 1;
                if (var_ctr_8 != 0) {
                    goto loop_86;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 5:
            temp_r4_10 = M2C_FIELD(arg0, s16 *, 0x22A);
            if (temp_r4_10 >= 0) {
                var_r0_9 = temp_r4_10 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x124);
                if (var_r0_9 < 0) {
                    var_r0_9 = 0;
                }
                if (var_r0_9 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x128)) {
                    var_r0_9 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x128);
                }
                M2C_FIELD(arg0, s16 *, 0x22A) = (s16) var_r0_9;
            }
            var_r3_9 = 0;
            var_ctr_9 = 0x11;
loop_96:
            if ((s8) M2C_FIELD(arg0 + (var_r3_9 + 0x202), M2C_UNK *, 0) != 8) {
                var_r3_9 += 1;
                var_ctr_9 -= 1;
                if (var_ctr_9 != 0) {
                    goto loop_96;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 9:
            temp_r4_11 = M2C_FIELD(arg0, s16 *, 0x228);
            if (temp_r4_11 >= 0) {
                var_r0_10 = temp_r4_11 + M2C_FIELD(&lbl_8022BB20, s16 *, 0x100);
                if (var_r0_10 < 0) {
                    var_r0_10 = 0;
                }
                if (var_r0_10 > (s16) M2C_FIELD(&lbl_8022BB20, s16 *, 0x104)) {
                    var_r0_10 = (s32) M2C_FIELD(&lbl_8022BB20, s16 *, 0x104);
                }
                M2C_FIELD(arg0, s16 *, 0x228) = (s16) var_r0_10;
            }
            var_r3_10 = 0;
            var_ctr_10 = 0x11;
loop_106:
            if ((s8) M2C_FIELD(arg0 + (var_r3_10 + 0x202), M2C_UNK *, 0) != 7) {
                var_r3_10 += 1;
                var_ctr_10 -= 1;
                if (var_ctr_10 != 0) {
                    goto loop_106;
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x92U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 13:
            M2C_FIELD(arg0, f32 *, 0x268) = (f32) lbl_80388320;
            var_r31 = arg1;
            M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x16) = 1;
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x99U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 12:
            M2C_FIELD(arg0, u8 *, 0xE9) = (u8) (M2C_FIELD(arg0, u8 *, 0xE9) + 1);
            if ((u8) M2C_FIELD(arg0, u8 *, 0xE9) > 3U) {
                M2C_FIELD(arg0, u8 *, 0xE9) = 3U;
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x99U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 18:
            M2C_FIELD(arg0, s8 *, 0xE8) = 0;
            M2C_FIELD(arg0, u8 *, 0xE7) = (u8) (M2C_FIELD(arg0, u8 *, 0xE7) + 1);
            if ((u8) M2C_FIELD(arg0, u8 *, 0xE7) >= 9U) {
                M2C_FIELD(arg0, u8 *, 0xE7) = 9U;
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x91U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 19:
            M2C_FIELD(arg0, s8 *, 0xE8) = 1;
            M2C_FIELD(arg0, u8 *, 0xE7) = (u8) (M2C_FIELD(arg0, u8 *, 0xE7) + 1);
            if ((u8) M2C_FIELD(arg0, u8 *, 0xE7) >= 9U) {
                M2C_FIELD(arg0, u8 *, 0xE7) = 9U;
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x91U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 11:
            M2C_FIELD(arg0, s8 *, 0x217) = 1;
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x99U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            var_r31 = arg1;
            break;
        case 25:
        case 26:
            fn_80032404(arg0);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x9AU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 23:
        case 24:
            M2C_FIELD(&lbl_802A2D20, s16 *, 0x18) = (s16) (M2C_FIELD(&lbl_802A2D20, s16 *, 0x18) + 1);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x9BU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        case 29:
            temp_r3_3 = M2C_FIELD(arg0, u8 *, 0x1FA);
            M2C_FIELD(&lbl_802A2E54, u8 *, 8) = temp_r3_3;
            fn_801048C0((s32) (s8) temp_r3_3);
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x9CU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        default:
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x90U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
            break;
        }
    }
    if ((s32) var_r31 >= 0) {
        fn_8001E2E8((s32) var_r31, (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA));
    }
}

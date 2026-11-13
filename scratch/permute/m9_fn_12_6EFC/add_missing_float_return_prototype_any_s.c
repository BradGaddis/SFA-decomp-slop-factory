#include "types.h"
extern u32 sp2C;
extern u32 fn_80123034();
extern u32 fn_801239BC();

extern void fn_12_7360();
extern void fn_12_7760();
extern void fn_12_7A80();
extern void fn_12_7D3C();
extern void fn_12_805C();
extern void fn_12_8520();
__declspec(section ".data") extern const f32 lbl_12_rodata_39C;
__declspec(section ".data") extern f32 lbl_12_rodata_3A0;
__declspec(section ".data") extern const f32 lbl_12_rodata_3A4;
__declspec(section ".data") extern const f32 lbl_12_rodata_3A8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3AC;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B0;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B4;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3BC;
__declspec(section ".data") extern const f32 lbl_12_rodata_3C0;
__declspec(section ".data") extern f32 lbl_12_rodata_3C4;
extern M2C_UNK lbl_802B2900;

u32 fn_12_6EFC(u32 arg0, u32 arg1) {
    s16 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    u8 var_r0;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r3_2;
    f32 var_f0;
    u8 var_r0_2;
    u8 temp_r3_4;
    u8 temp_r4;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x200U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32), 0xC4) = fn_801239BC;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_7360);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float))(fn_80123034);
        if (fn_80123238(temp_r3, arg1) != 0) {
            fn_8001F4C0((void *) temp_r3, 0x1F4);
            temp_r3_2 = M2C_FIELD(arg1, u8 *, 0x32);
            var_r0 = 2;
            if (temp_r3_2 != 0) {
                var_r0 = temp_r3_2;
            }
            M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) var_r0;
            temp_r4 = M2C_FIELD(arg1, u8 *, 0x33);
            if (temp_r4 != 0) {
                var_f0 = lbl_12_rodata_39C * (f32) temp_r4;
            } else {
                var_f0 = lbl_12_rodata_3A0;
            }
            M2C_FIELD(temp_r3, f32 *, 0x1F8) = var_f0;
            M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_12_rodata_3A4;
            M2C_FIELD(temp_r3, s8 *, 0x1FF) = (s8) (((u8) M2C_FIELD(arg1, u8 *, 0x31) >> 3U) & 1);
            temp_r0 = M2C_FIELD(arg1, u8 *, 0x31) & 7;
            switch (temp_r0) {                      /* switch 1; irregular */
            default:                                /* switch 1 */
            case 0:                                 /* switch 1 */
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16BF;
                M2C_FIELD(temp_r3, s16 *, 0x1C4) = 0x3A;
                M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_12_rodata_3A8;
                M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_12_rodata_3AC;
                M2C_FIELD(temp_r3, s8 *, 0x1C6) = 6;
                M2C_FIELD(temp_r3, s8 *, 0x1C7) = 6;
                break;
            case 1:                                 /* switch 1 */
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x587;
                M2C_FIELD(temp_r3, s16 *, 0x1C4) = 0x37;
                M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_12_rodata_3B0;
                M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_12_rodata_3B4;
                M2C_FIELD(temp_r3, s8 *, 0x1C6) = 3;
                M2C_FIELD(temp_r3, s8 *, 0x1C7) = 3;
                break;
            case 2:                                 /* switch 1 */
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x58A;
                M2C_FIELD(temp_r3, s16 *, 0x1C4) = 0x39;
                M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_12_rodata_3A8;
                M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_12_rodata_3AC;
                M2C_FIELD(temp_r3, s8 *, 0x1C6) = 6;
                M2C_FIELD(temp_r3, s8 *, 0x1C7) = 6;
                break;
            case 3:                                 /* switch 1 */
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16BF;
                M2C_FIELD(temp_r3, s16 *, 0x1C4) = 0x3A;
                M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_12_rodata_3A8;
                M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_12_rodata_3AC;
                M2C_FIELD(temp_r3, s8 *, 0x1C6) = 6;
                M2C_FIELD(temp_r3, s8 *, 0x1C7) = 6;
                break;
            }
            fn_80123B4C(temp_r3, temp_r3 + 0x80, (u32) &sp14, M2C_FIELD(temp_r3, f32 *, 0x84));
            if (sp14 >= 0) {
                M2C_FIELD(temp_r3, f32 *, 0x84) = sp2C;
            }
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x170U);
            temp_r3_3 = temp_ret_2;
            if (temp_r3_3 != 0) {
                fn_8002010C(temp_r3_3, 4U, M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */));
                M2C_FIELD(temp_r3_3, s16 *, 0xC8) = 0x100;
                M2C_FIELD(temp_r3_3, u32 (**)(u32, u32, u32), 0xC4) = fn_801239BC;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *)(&fn_12_7760);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *)(&fn_12_8520);
                M2C_FIELD(temp_r3_3, s8 *, 0x161) = (s8) (M2C_FIELD(arg1, u8 *, 0x31) & 7);
                M2C_FIELD(temp_r3_3, s16 *, 0x100) = 0x9002;
                M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
                fn_8001F4C0((void *) temp_r3_3, 0xC8);
                temp_r3_4 = M2C_FIELD(arg1, u8 *, 0x32);
                var_r0_2 = 1;
                if (temp_r3_4 != 0) {
                    var_r0_2 = temp_r3_4;
                }
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = (s16) var_r0_2;
                M2C_FIELD(temp_r3_3, f32 *, 0xF0) = (f32) lbl_12_rodata_3A4;
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) lbl_12_rodata_3B8;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) lbl_12_rodata_3BC;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) lbl_12_rodata_3C0;
                M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
                temp_r0_2 = M2C_FIELD(arg1, u8 *, 0x31) & 7;
                switch (temp_r0_2) {                /* switch 2; irregular */
                default:                            /* switch 2 */
                case 0:                             /* switch 2 */
                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x16C1;
                    break;
                case 1:                             /* switch 2 */
                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x588;
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *)(&fn_12_7A80);
                    break;
                case 2:                             /* switch 2 */
                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x58C;
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *)(&fn_12_7D3C);
                    break;
                case 3:                             /* switch 2 */
                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x16C1;
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *)(&fn_12_805C);
                    break;
                }
                M2C_FIELD(temp_r3_3, u8 *, 0xAC) = 2U;
                fn_80123974(temp_r3_3 + 0x120, temp_r3 + 0x90, (s32) M2C_FIELD(temp_r3_3, u8 *, 0xAC));
                temp_f0 = lbl_12_rodata_3C4;
                sp10 = temp_f0;
                sp8 = lbl_12_rodata_3B8;
                spC = lbl_12_rodata_3B8;
                fn_800131C4(lbl_12_rodata_3B8, M2C_ERROR(/* Read from unset register $f2 */));
                M2C_FIELD(temp_r3_3, f32 *, 0x110) = sp8;
                M2C_FIELD(temp_r3_3, f32 *, 0x114) = spC;
                M2C_FIELD(temp_r3_3, f32 *, 0x118) = temp_f0;
                M2C_FIELD(temp_r3_3, u32 *, 0x150) = temp_r3;
                M2C_FIELD(temp_r3_3, s32 *, 0x154) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
            }
        } else {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}

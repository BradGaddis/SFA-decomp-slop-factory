#include "types.h"

extern s16 fn_11_35280();                               /* extern */
extern u32 fn_11_35370();                               /* extern */
extern s32 fn_11_35460();                               /* extern */
extern u32 fn_11_35478();                               /* extern */
extern M2C_UNK fn_11_35E6C();                /* extern */
extern M2C_UNK fn_11_3C238();                   /* extern */
extern M2C_UNK fn_11_3C9B4();                 /* extern */
extern void fn_11_3FB1C();
extern void fn_11_3FC9C();
extern void fn_11_3FCA0();
extern void fn_11_3FD20();
__declspec(section ".data") extern f32 lbl_11_rodata_1658;
__declspec(section ".data") extern f32 lbl_11_rodata_165C;
__declspec(section ".data") extern f32 lbl_11_rodata_1660;
extern M2C_UNK lbl_80223460;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;

u32 fn_11_3F5FC(s32 arg0, void *arg1, void *arg2, s16 arg3) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;
    s16 temp_r0;
    s16 temp_r26;
    s16 temp_r4;
    s32 temp_r28;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r27;
    u8 *var_r30;
    u8 *var_r3;

    f32 __m2c_bw1;
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x1F0);
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        temp_r4 = M2C_FIELD(arg2, s16 *, 4);
        switch (temp_r4) {                          /* switch 1; irregular */
        default:                                    /* switch 1 */
            fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
            break;
        case 35:                                    /* switch 1 */
            fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
            break;
        case 42:                                    /* switch 1 */
            fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
            break;
        case 44:                                    /* switch 1 */
        case 45:                                    /* switch 1 */
            fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
            break;
        case 50:                                    /* switch 1 */
            fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
            break;
        case 0:                                     /* switch 1 */
            fn_80020288((s32) temp_r3, 0);
            break;
        }
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, void **, 0x104) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0x10E) = (s16) M2C_FIELD(arg2, s32 *, 0x1C);
        fn_11_35E6C(arg1, arg2);
        M2C_FIELD(temp_r3, s16 *, 0x100) = arg3;
        M2C_FIELD(arg1, s16 *, 0xA) = arg3;
        var_r3 = NULL;
        M2C_FIELD(temp_r3, s16 *, 0x102) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(arg1, s16 *, 8) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0xF4) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) ((M2C_FIELD(arg2, u8 *, 0x16) << 0xD) & 0xE000);
        M2C_FIELD(temp_r3, f32 *, 0x1D8) = (f32) lbl_11_rodata_1658;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_3FD20);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_11_3FC9C);
        if ((s16) M2C_FIELD(arg2, s16 *, 4) != 0) {
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_11_3FCA0);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            if ((s8) M2C_FIELD(arg2, u8 *, 0xD) == 0) {
                if ((s16) M2C_FIELD(temp_r3, s16 *, 0x10E) != 0) {
                    M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
                    M2C_FIELD(temp_r3, u8 **, 0x108) = (u8 *) (M2C_FIELD(temp_r3, u8 **, 0x104) + (M2C_FIELD(temp_r3, s16 *, 0x10E) << 5));
                    var_r3 = M2C_FIELD(temp_r3, void **, 0x108);
                } else {
                    M2C_FIELD(temp_r3, void **, 0x108) = NULL;
                }
                var_r30 = var_r3;
                if (var_r3 != NULL) {
                    temp_r0 = M2C_FIELD(var_r3, s16 *, 0);
                    switch (temp_r0) {              /* switch 2; irregular */
                    case 8:                         /* switch 2 */
                        arg_sp10 = M2C_FIELD(var_r3, f32 *, 4);
                        arg_sp14 = M2C_FIELD(var_r3, f32 *, 8);
                        arg_sp18 = M2C_FIELD(var_r3, f32 *, 0xC);
                        M2C_FIELD(arg1, s16 *, 0x14) = -1;
                        break;
                    case 9:                         /* switch 2 */
                        if ((s8) M2C_FIELD(arg1, u8 *, 0x13) == 0) {
                            __m2c_bw1 = (M2C_FIELD(var_r3, f32 *, 4));
                            M2C_FIELD(arg1, s16 *, 0x14) = (*( s16 *)(void *)&__m2c_bw1);
                        } else {
                            M2C_FIELD(arg1, s16 *, 0x14) = -1;
                        }
                        fn_11_3C9B4(arg1, &arg_sp10);
                        break;
                    }
                    M2C_FIELD(temp_r3, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x110) | 4);
                }
            } else {
                if ((s16) M2C_FIELD(temp_r3, s16 *, 0x10E) != 0) {
                    M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
                    M2C_FIELD(temp_r3, u8 **, 0x108) = (u8 *) (M2C_FIELD(temp_r3, u8 **, 0x104) + (M2C_FIELD(temp_r3, s16 *, 0x10E) << 5));
                    var_r3 = M2C_FIELD(temp_r3, void **, 0x108);
                } else {
                    M2C_FIELD(temp_r3, void **, 0x108) = NULL;
                }
                var_r30 = var_r3;
                M2C_FIELD(arg1, s16 *, 0x14) = -1;
                fn_11_3C9B4(arg1, &arg_sp10);
                M2C_FIELD(temp_r3, f32 *, 0x1D8) = (f32) lbl_11_rodata_165C;
                M2C_FIELD(temp_r3, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x110) & 0xFFFFFFFB);
            }
            M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
            M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_3FB1C);
            M2C_FIELD(temp_r3, f32 *, 0x80) = arg_sp10;
            M2C_FIELD(temp_r3, f32 *, 0x84) = arg_sp14;
            M2C_FIELD(temp_r3, f32 *, 0x88) = arg_sp18;
            M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
            M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
            fn_11_3C238(temp_r3, arg1);
            M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) lbl_11_rodata_1660;
            temp_r26 = M2C_FIELD(temp_r3, s16 *, 0x102);
            if (fn_11_35478(temp_r26) != 0) {
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x3F4);
                var_r27 = temp_r3_2;
                if (var_r27 != 0) {
                    fn_80020288((s32) temp_r3_2, 0);
                    temp_r28 = fn_11_35460(temp_r26);
                    /* add `extern f32 fn_11_35478(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r29 = fn_11_35478(temp_r26);
                    fn_800950A4(var_r27 + 0x40, fn_11_35370(temp_r26), temp_r29);
                    M2C_FIELD(var_r27, s16 *, 0x3C) = fn_11_35280(temp_r26);
                    fn_80094D18(var_r27 + 0x40, 0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
                    var_r27 = 0;
                }
            } else {
                var_r27 = 0;
            }
            M2C_FIELD(temp_r3, u32 *, 0x114) = var_r27;
            M2C_FIELD(temp_r3, s32 *, 0x1DC) = 0;
        } else {
            if ((s16) M2C_FIELD(temp_r3, s16 *, 0x10E) != 0) {
                M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
                M2C_FIELD(temp_r3, u8 **, 0x108) = (u8 *) (M2C_FIELD(temp_r3, u8 **, 0x104) + (M2C_FIELD(temp_r3, s16 *, 0x10E) << 5));
                var_r3 = M2C_FIELD(temp_r3, void **, 0x108);
            } else {
                M2C_FIELD(temp_r3, void **, 0x108) = NULL;
            }
            var_r30 = var_r3;
        }
        M2C_FIELD(temp_r3, void **, 0x108) = var_r30;
        M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x110) = 0;
    }
    return temp_r3;
}

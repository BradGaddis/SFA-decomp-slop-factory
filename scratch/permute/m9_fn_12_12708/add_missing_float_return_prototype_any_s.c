#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_12_12B94();
extern void fn_12_12E5C();
extern void fn_12_130C0();
__declspec(section ".data") extern const f32 lbl_12_rodata_860;
__declspec(section ".data") extern const f32 lbl_12_rodata_864;
__declspec(section ".data") extern f32 lbl_12_rodata_868;
__declspec(section ".data") extern f32 lbl_12_rodata_86C;
__declspec(section ".data") extern f32 lbl_12_rodata_870;
__declspec(section ".data") extern f32 lbl_12_rodata_874;
__declspec(section ".data") extern f32 lbl_12_rodata_878;
__declspec(section ".data") extern f32 lbl_12_rodata_87C;
__declspec(section ".data") extern f32 lbl_12_rodata_880;
__declspec(section ".data") extern const f32 lbl_12_rodata_884;
__declspec(section ".data") extern f32 lbl_12_rodata_888;
__declspec(section ".data") extern f32 lbl_12_rodata_88C;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_12708(s32 arg0, void *arg1) {
    u8 sp_frame[164] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))

    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    u32 temp_r3;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f28;
    f32 var_f29;
    s32 temp_r30;
    s32 temp_r7;
    s32 var_r0;
    s32 var_r27;
    s32 var_r3;
    f32 temp_f28;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r29;
    u8 temp_r4;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x170);
    temp_r3 = temp_ret;
    if (temp_r3) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_12B94);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        M2C_FIELD(temp_r3, s16 *, 0x150) = (s16) M2C_FIELD(arg1, s16 *, 0x2C);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x193D;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_12_rodata_860;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_12_rodata_860;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_12_rodata_860;
        temp_r4 = M2C_FIELD(arg1, u8 *, 0x33);
        if (temp_r4 != 0) {
            var_f29 = lbl_12_rodata_864 * (f32) temp_r4;
        } else {
            var_f29 = lbl_12_rodata_868;
        }
        temp_r4_2 = M2C_FIELD(arg1, u8 *, 0x31) & 0xF;
        if (temp_r4_2) {
            var_f28 = (f32) temp_r4_2;
        } else {
            var_f28 = lbl_12_rodata_86C;
        }
        fn_80106DE0((s32) &arg_sp50, (s32) M2C_FIELD(temp_r3, s16 *, 0x150), (s32) &lbl_12_rodata_870);
        temp_r7 = arg_sp78 + M2C_FIELD(temp_r3, s32 *, 0x94);
        *((s32 *) &arg_sp78) = temp_r7;
        arg_sp10 = (s16) arg_sp70;
        arg_sp10 = (s16) arg_sp74;
        arg_sp14 = (s16) temp_r7;
        fn_8001295C((s32) &arg_sp24, (s32) &arg_sp10, 4);
        temp_f28 = ((var_f28 * var_f29) / lbl_12_rodata_874) + M2C_FIELD(&lbl_80223CE8, f32 *, 0x11B8);
        temp_f31 = lbl_12_rodata_870;
        temp_f29 = lbl_12_rodata_878 * var_f29;
        var_r29 = temp_r3;
        var_r27 = 0;
        temp_f30 = -temp_f28;
        do {
            temp_r30 = var_r27 & 1;
            arg_sp18 = temp_f31;
            if (temp_r30) {
                var_f0 = temp_f30;
            } else {
                var_f0 = temp_f28;
            }
            arg_sp1C = var_f0;
            arg_sp20 = temp_f31;
            fn_800131C4(&arg_sp18, &arg_sp18, &arg_sp24);
            temp_f27 = arg_sp18 + M2C_FIELD(temp_r3, f32 *, 0x80);
            temp_f26 = arg_sp1C + M2C_FIELD(temp_r3, f32 *, 0x84);
  temp_f25 = arg_sp20 + M2C_FIELD(temp_r3, f32 *, 0x88);
             arg_sp18 = temp_f31;
            if (temp_r30 != 0) {
                var_f0_2 = lbl_12_rodata_87C;
            } else {
                var_f0_2 = lbl_12_rodata_880;
            }
            arg_sp1C = var_f0_2;
            arg_sp20 = temp_f31;
            fn_800131C4(&arg_sp18, &arg_sp18, &arg_sp24);
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x150);
            temp_r3_2 = temp_ret_2;
            if (temp_r3_2 != 0) {
                fn_8002010C(temp_r3_2, 2U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
                M2C_FIELD(temp_r3_2, s16 *, 0xC8) = 0x100;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_12_12E5C);
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_12_130C0);
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x3CE;
                M2C_FIELD(temp_r3_2, f32 *, 0x80) = temp_f27;
                M2C_FIELD(temp_r3_2, f32 *, 0x84) = temp_f26;
                M2C_FIELD(temp_r3_2, f32 *, 0x88) = temp_f25;
                M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 2;
                M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x90) + fn_80015AB8(2));
                M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x94) + fn_80015AB8(2));
                M2C_FIELD(temp_r3_2, f32 *, 0xE0) = arg_sp18;
                M2C_FIELD(temp_r3_2, f32 *, 0xE4) = arg_sp1C;
                M2C_FIELD(temp_r3_2, f32 *, 0xE8) = arg_sp20;
                M2C_FIELD(temp_r3_2, f32 *, 0xF0) = (f32) ((temp_f29 * lbl_80385B08) / lbl_12_rodata_884);
                var_r3 = ((fn_80015AB8(2) & 0x7FFF) % 5) - 3;
                if (0 <= var_r3) {
                    var_r3 += 1;
                }
                M2C_FIELD(temp_r3_2, s32 *, 0xF4) = (s32) (lbl_12_rodata_888 * (lbl_12_rodata_88C * (f32) var_r3));
                M2C_FIELD(temp_r3_2, u32 *, 0xFC) = temp_r3;
                M2C_FIELD(temp_r3_2, s32 *, 0x100) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
                temp_ret_3 = fn_80067D2C(0x4DU, temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1801U);
                M2C_FIELD(temp_r3_2, u32 *, 0x34) = temp_ret_3;
                temp_r3_3 = M2C_FIELD(temp_r3_2, u32 *, 0x34);
                if ((s32) temp_r3_3 >= 0) {
                    fn_80067A14(temp_r3_3, (u32) (u64) temp_ret_3, ((s32)0));
                }
            }
            M2C_FIELD(var_r29, u32 *, 0x154) = temp_r3_2;
            temp_r3_4 = M2C_FIELD(var_r29, u32 *, 0x154);
            if (temp_r3_4 != 0) {
                var_r0 = M2C_FIELD(temp_r3_4, M2C_UNK *, 0);
            } else {
                var_r0 = -1;
            }
            var_r27 += 1;
            M2C_FIELD(var_r29, s32 *, 0x15C) = var_r0;
            var_r29 += 4;
        } while (var_r27 < 2);
    }
}

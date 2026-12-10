#include "types.h"

extern void fn_13_32B8(void);
extern u32 fn_8003D1D4(s32, s32, s32, s32);
extern void fn_8002010C(u32, s32, s32);
extern void fn_8001F4C0(u32, u32);
extern void fn_8003CFD0(s32, u32);
extern void fn_8015E8A8(s32, u32, u32);
extern void fn_8015E904(u32, u32);
extern void fn_80027AD4(u32, u32, s32, u32, s32, s32);
extern s32 fn_800203E4(s32);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern void fn_800D335C(s32, s32, u32, s32, s32, s32, s32, s32, f32);
extern void fn_800D2EF8(s32, u32);
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern s16 lbl_13_data_7C;
__declspec(section ".data") extern M2C_UNK lbl_13_data_88;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_1F8;
__declspec(section ".data") extern const f32 lbl_13_rodata_208;
__declspec(section ".data") extern f32 lbl_13_rodata_21C;
__declspec(section ".data") extern f32 lbl_13_rodata_220;
__declspec(section ".data") extern f32 lbl_13_rodata_224;
__declspec(section ".data") extern f32 lbl_13_rodata_228;
__declspec(section ".data") extern f32 lbl_13_rodata_230;
__declspec(section ".data") extern f32 lbl_13_rodata_234;
__declspec(section ".data") extern f32 lbl_13_rodata_238;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;

u32 fn_13_36C0(s32 arg0, void *arg1) {
    u8 sp_frame[52] __attribute__((aligned(16)));
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x30))

    u8 *var_r28;
    f32 temp_f30;
    f32 temp_f31;
    s16 temp_r4;
    s32 temp_r29;
    s32 var_r27;
    u32 *var_r5;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4, 0x9B);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x613;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_13_32B8);
        fn_8001F4C0(temp_r3, (u16) lbl_13_data_7C);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        var_r5 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
        if (var_r5 != NULL) {
            if ((u32) *var_r5 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
                var_r5 = NULL;
            }
        } else {
            var_r5 = NULL;
        }
        if (var_r5 == NULL) {
            fn_8003CFD0((s32) &lbl_802B2900, temp_r3);
            return 0U;
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
        fn_8015E8A8((u32) &arg_sp40, (u32) ((u8 *) var_r5 + 0x80), (u32) (temp_r3 + 0x80));
        fn_8015E904((u32) &arg_sp40, (u32) &arg_sp40);
        fn_80027AD4(temp_r3 + 0x130, temp_r3, 5, temp_r3 + 0x80, (u32) &arg_sp40, 0x6C);
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x18);
        if (temp_r4 >= 0) {
            M2C_FIELD(temp_r3, f32 *, 0x14C) = (f32) ((f32) temp_r4 / lbl_13_rodata_230);
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x14C) = (f32) lbl_13_rodata_234;
        }
        M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) lbl_13_rodata_238;
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802A3050, f32 *, 0x10E8);
        M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) lbl_13_rodata_208;
        temp_f30 = M2C_FIELD(temp_r3, f32 *, 0x1B0);
        temp_r29 = fn_800203E4(0xFFF) * 0x10;
        temp_f31 = (lbl_13_rodata_21C * temp_f30 * (f32) fn_800203E4(0x3E8)) / lbl_13_rodata_220;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) (temp_f31 * fn_8015EFD0(temp_r29));
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) (lbl_13_rodata_224 * (temp_f31 * fn_8015F068(temp_r29)));
        M2C_FIELD(temp_r3, f32 *, 0x108) = temp_f30;
        var_r28 = (u8 *) &lbl_13_data_88;
        var_r27 = 0;
        do {
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
            temp_r3_2 = temp_ret_2;
            if (temp_r3_2 != 0) {
                fn_8002010C(temp_r3_2, 1, 0);
                M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | (1 << 7));
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(var_r28, s16 *, 0);
                M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(var_r28, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(var_r28, f32 *, 8);
                M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(var_r28, f32 *, 0xC);
            }
            var_r27 += 1;
            var_r28 += 0x10;
        } while (var_r27 < 3);
        arg_sp20 = 0;
        arg_sp28 = M2C_FIELD(&lbl_13_rodata_1F8, s32 *, 0);
        arg_sp2C = M2C_FIELD(&lbl_13_rodata_1F8, s32 *, 4);
        arg_sp30 = M2C_FIELD(&lbl_13_rodata_1F8, s32 *, 8);
        arg_sp24 = -1;
        fn_800D335C((s32) &arg_sp18, (s32) &arg_sp20, temp_r3, 0xA9, (s32) &arg_sp28, 0, 0, 1, lbl_13_rodata_228);
        arg_sp10 = arg_sp20;
        arg_sp14 = arg_sp24;
        fn_800D2EF8((s32) &arg_sp10, (u32) (temp_r3 + 0x40));
        goto block_18;
    }
block_18:
    return temp_r3;
}

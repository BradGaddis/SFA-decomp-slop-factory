#include "types.h"

extern void fn_13_5300();
extern void fn_13_6AC4();
extern void fn_13_6C70();
__declspec(section ".data") extern M2C_UNK lbl_13_data_1A0;
__declspec(section ".data") extern M2C_UNK lbl_13_data_1B4;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_408;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_474;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_580;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;

extern void *memcpy(...);
void fn_13_6D34(s32 arg0, s32 arg1) {
    u8 sp_frame[484] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp38 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp9C (*(M2C_UNK *)(sp_frame + 0x7C))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spA4 (*(M2C_UNK *)(sp_frame + 0x84))
#define arg_spA8 (*(M2C_UNK *)(sp_frame + 0x88))
#define arg_sp10C (*(M2C_UNK *)(sp_frame + 0xEC))
#define arg_sp110 (*(M2C_UNK *)(sp_frame + 0xF0))
#define arg_sp114 (*(M2C_UNK *)(sp_frame + 0xF4))
#define arg_sp118 (*(M2C_UNK *)(sp_frame + 0xF8))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0x100))
#define arg_sp124 (*(M2C_UNK *)(sp_frame + 0x104))
#define arg_sp128 (*(M2C_UNK *)(sp_frame + 0x108))

    s32 temp_r3_2;
    s32 temp_r10;
    s32 temp_r11;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r4;
    u8 *temp_r4_2;

    temp_r4 = (unsigned char *) (&lbl_13_rodata_408 - 4);
    M2C_STRUCT_COPY((s32) &arg_sp9C + 4, (s32) temp_r4 + 4, 0x68);
    M2C_FIELD((&arg_sp9C + 0x68), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x68), s32 *, 4);
    temp_r4_2 = (unsigned char *) (&lbl_13_rodata_474 - 4);
    M2C_STRUCT_COPY((s32) &arg_sp2C + 4, (s32) temp_r4_2 + 4, 0x68);
    M2C_FIELD((&arg_sp2C + 0x68), s32 *, 4) = (s32) M2C_FIELD((temp_r4_2 + 0x68), s32 *, 4);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 2U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_13_6C70);
        temp_r11 = arg1 * 0xC;
        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x100);
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x1E;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) *(&arg_spA0 + temp_r11);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) *(&arg_spA4 + temp_r11);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) *(&arg_spA8 + temp_r11);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) *(&arg_sp30 + temp_r11);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) *(&arg_sp34 + temp_r11);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) *(&arg_sp38 + temp_r11);
        M2C_FIELD(temp_r3, s32 *, 0xE8) = (s32) (s8) *((u8 *)&lbl_13_data_1B4 + arg1);
        M2C_FIELD(temp_r3, s32 *, 0xEC) = arg1;
        M2C_FIELD(temp_r3, s32 *, 0xE0) = arg0;
        if ((u32) arg0 != 0U) {
            M2C_FIELD(temp_r3, u8 ***, 0xE4) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
        }
        temp_r3_2 = *((u8 *)&lbl_13_data_1A0 + (arg1 * 2));
        if (temp_r3_2 >= 0) {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_2, temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
        } else {
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
        }
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_13_6AC4);
        M2C_STRUCT_COPY((s32) &arg_sp10C + 4, (s32) (&lbl_13_rodata_580 - 4) + 4, 0x120);
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
        temp_r3_3 = temp_ret_2;
        if (temp_r3_3 != 0) {
            fn_8002010C(temp_r3_3, 1U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
            temp_r10 = arg1 << 5;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_13_5300);
            M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
            M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
            M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) *(&arg_sp110 + temp_r10);
            M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) *(&arg_sp114 + temp_r10);
            M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) *(&arg_sp118 + temp_r10);
            M2C_FIELD(temp_r3_3, s32 *, 0x90) = (s32) *(&arg_sp120 + temp_r10);
            M2C_FIELD(temp_r3_3, s32 *, 0x94) = (s32) *(&arg_sp124 + temp_r10);
            M2C_FIELD(temp_r3_3, s32 *, 0x98) = (s32) *(&arg_sp128 + temp_r10);
            if (arg1 < 4) {
                fn_800D335C((u32) &arg_sp10, temp_r3_3 + 0xC0, temp_r3_3, 0x257U, 0U, 0U, 0U, 1U, lbl_13_rodata_6BC);
                arg_sp18 = M2C_FIELD(temp_r3_3, s32 *, 0xC0);
                arg_sp1C = M2C_FIELD(temp_r3_3, s32 *, 0xC4);
                fn_800D2EF8(&arg_sp18, temp_r3_3 + 0x40);
            }
            fn_800D335C((u32) &arg_sp20, temp_r3_3 + 0xC8, temp_r3_3, 0x18AU, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_13_rodata_6BC);
            arg_sp28 = M2C_FIELD(temp_r3_3, s32 *, 0xC8);
            arg_sp2C = M2C_FIELD(temp_r3_3, s32 *, 0xCC);
            fn_800D2EF8(&arg_sp28, temp_r3_3 + 0x40);
        }
    }
}

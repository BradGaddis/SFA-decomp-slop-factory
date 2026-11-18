#include "types.h"

extern u64 memset();              /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_16D4;
__declspec(section ".data") extern f32 lbl_11_rodata_16E0;
__declspec(section ".data") extern f64 lbl_11_rodata_16E8;
__declspec(section ".data") extern f32 lbl_11_rodata_16F0;
__declspec(section ".data") extern f32 lbl_11_rodata_16F4;
__declspec(section ".data") extern f32 lbl_11_rodata_16F8;
__declspec(section ".data") extern f32 lbl_11_rodata_16FC;
__declspec(section ".data") extern f32 lbl_11_rodata_1700;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;

void fn_11_42350(u8 *arg0, u32 arg1) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(s16 *)(sp_frame - 0x20))
#define arg_sp14 (*(u16 *)(sp_frame - 0x1C))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(void* *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp5C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x30))
#define arg_sp70 (*(u8 *)(sp_frame + 0x40))
#define arg_sp74 (*(s32 *)(sp_frame + 0x44))
#define arg_sp78 (*(u16 *)(sp_frame + 0x48))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x4C))
#define arg_sp84 (*(M2C_UNK *)(sp_frame + 0x54))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x60))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    u16 temp_r30;
    u32 temp_r31;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret;
    u8 *temp_r28;
    u8 *temp_r3;
    u8 *temp_r3_2;

    temp_r31 = fn_8001F194((u32) M2C_FIELD(arg0, u16 *, 0x108), arg1);
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) > 0) {
        temp_r3 = arg0 + 0x80;
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - (lbl_11_rodata_16E0 * lbl_80385B08 * lbl_80385B08));
        fn_8015E874(temp_r3, temp_r3, arg0 + 0x110);
        __m2c_bw1 = (fn_8015ECE4());
        temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + temp_f1);
        fn_80066520((u32) (arg0 + 0x80), (u32) &arg_sp7C, 0U, 0x20U, temp_f1);
        arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
        arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
        arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
        __m2c_bw2 = (fn_8008DFAC(0x2CE, (s32) &arg_sp90, (s32) &arg_sp84, (s32) &arg_sp10, 0));
        fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) (arg0 + 0x110), (*( f32 *)(void *)&__m2c_bw2));
        temp_r28 = arg0 + 0x40;
        fn_8015D1C4();
        temp_ret = fn_8015D484(M2C_FIELD(temp_r28, u32 *, 0x54));
        __m2c_bw3 = (fn_8015D2A4(M2C_FIELD(temp_r28, u32 *, 0x50), (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret))));
        temp_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
        temp_r5 = M2C_FIELD(temp_r28, u32 *, 0x58);
        M2C_FIELD(temp_r28, u32 *, 0x58) = (u32) (temp_r5 + (0x20000 / (s32) lbl_80385AF4));
        fn_8015D660(M2C_FIELD(temp_r28, u32 *, 0x58), 0x20000U, temp_r5, temp_f1_2);
        fn_8015D25C(temp_r28);
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        __m2c_bw5 = (fn_80020510());
        __m2c_bw4 = (fn_80061F84((u32) &arg_sp40, (u32) &arg_sp30, (u32) &arg_sp7C, (u32) arg0, 0x30U, lbl_11_rodata_16F0, lbl_11_rodata_16F4 + (*( f32 *)(void *)&__m2c_bw5)));
        temp_f1_3 = (*( f32 *)(void *)&__m2c_bw4);
        if ((temp_f1_3 > lbl_11_rodata_16D0) || ((s32) M2C_FIELD(arg0, s32 *, 0x10C) <= 0) || (M2C_FIELD(arg0, f32 *, 0x11C) >= (f32) M2C_FIELD(temp_r31, s16 *, 2))) {
            fn_8015E8DC(&arg_sp20, &arg_sp84);
            temp_r3_2 = arg0 + 0x80;
            fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp20);
            temp_r30 = M2C_FIELD(arg0, u16 *, 0x108);
            temp_r4 = (u32) memset(&arg_sp50, 0, 0x2C);
            arg_sp78 = temp_r30;
            temp_r3_3 = fn_8001F194((u32) temp_r30, temp_r4);
            arg_sp50 = arg0;
            arg_sp74 = 0x670;
            arg_sp70 = 1;
            arg_sp54 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp58 = M2C_FIELD(arg0, f32 *, 0x84);
            arg_sp5C = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp78 = 4;
            temp_f2 = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
            arg_sp60 = temp_f2 / lbl_11_rodata_16D4;
            fn_800CDEF4(0U, (u32) temp_r30, 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8, temp_f2, (f32) lbl_11_rodata_16E8);
            __m2c_bw6 = (fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_16FC, lbl_11_rodata_16D0));
            fn_80025264((u32) &arg_sp50, (*( f32 *)(void *)&__m2c_bw6));
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        if (fn_80025264((u32) (arg0 + 0xE0), temp_f1_3) != 0) {
            fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_16FC, lbl_11_rodata_16D0);
            fn_800CDEF4(0U, (u32) M2C_FIELD(arg0, u16 *, 0x108), 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        if (M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1700) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
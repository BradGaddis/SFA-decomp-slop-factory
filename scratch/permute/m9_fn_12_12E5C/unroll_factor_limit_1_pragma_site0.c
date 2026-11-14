#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct S_fn_12_12E5C_0 {
    u8 pad_000[0x10];
    s32 f_010;
    u8 pad_014[0x20];
    s32 f_034;
    u8 pad_038[0x48];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x8];
    s32 f_094;
    u8 pad_098[0x30];
    u16 f_0C8;
    u8 pad_0CA[0x16];
    f32 f_0E0;
    f32 f_0E4;
    f32 f_0E8;
    f32 f_0EC;
    f32 f_0F0;
    s32 f_0F4;
    u8 f_0F8;
    u8 f_0F9;
    u8 pad_0FA[0x2];
    s32 f_0FC;
    s32 f_100;
} S_fn_12_12E5C_0;
typedef struct S_fn_12_12E5C_1 {
    s32 f_000;
} S_fn_12_12E5C_1;
typedef struct S_fn_12_12E5C_2 {
    u8 pad_000[0x11B8];
    f32 f_11B8;
} S_fn_12_12E5C_2;
extern f32 fn_8015ECE4();
extern void fn_8001DA20();
extern void fn_80124060();
extern const f32 lbl_12_rodata_870;
extern const f32 lbl_12_rodata_8A4;
extern const f64 lbl_12_rodata_898;
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

s32 fn_12_12E5C(S_fn_12_12E5C_0 *arg0, S_fn_12_12E5C_1 *arg1, S_fn_12_12E5C_2 *arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f4;
    f32 temp_ret;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 *temp_r4;
    u32 temp_r4_2;

    temp_r4 = (int *)(arg0->f_010);
    if (((u32) arg0->f_0FC != (u32) temp_r4) || ((u32) arg0->f_100 != (u32) *temp_r4)) {
        return fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    }
    arg0->f_094 = (s32) ((*lbl_80385B08 * (f32) ((arg0->f_0F4 << 0x10) / 360)) + (f32) arg0->f_094);
    if ((s32) M2C_FIELD(arg0->f_010, s32 *, 0x34) != 0) {
        if ((s8) arg0->f_0F9 == 0) {
            arg0->f_0EC = arg0->f_0F0;
        } else {
            arg0->f_0EC = -((arg0->f_0F0 * *lbl_80385B08) - arg0->f_0EC);
            if (arg0->f_0EC <= lbl_12_rodata_870) {
                arg0->f_0EC = lbl_12_rodata_870;
            }
        }
        temp_f4 = arg0->f_0EC;
        if (temp_f4 > lbl_12_rodata_870) {
            arg0->f_080 += arg0->f_0E0 * temp_f4;
            arg0->f_084 += arg0->f_0E4 * temp_f4;
            arg0->f_088 += arg0->f_0E8 * temp_f4;
        }
        fn_8001DA20(0U, (u32) &arg_sp10);
        arg_sp10 -= arg0->f_080;
        arg_sp14 -= arg0->f_084;
        arg_sp18 -= arg0->f_088;
        temp_ret = fn_8015ECE4(&arg_sp10);
        temp_r4_2 = (u32) (*( u64 *)(void *)&(temp_ret));
        if ((temp_ret > lbl_12_rodata_8A4) && ((s8) arg0->f_0F8 == 0)) {
            temp_r3 = arg0->f_034;
            if (temp_r3 >= 0) {
                fn_80067A14((u32) temp_r3, temp_r4_2);
                arg0->f_0C8 &= 0xFFFFDFFF;
            }
            fn_80124060((u32) arg0, (u32) &arg0->f_080, 0x41U, M2C_FIELD(lbl_80223CE8, f32 *, 0x11B8));
        } else {
            temp_r3_2 = arg0->f_034;
            if (temp_r3_2 >= 0) {
                fn_800679D4((u32) temp_r3_2, temp_r4_2);
                arg0->f_0C8 |= 0x2000;
            }
        }
    }
    return fn_8008C92C((u32) &arg0->f_080, (u32) (arg0 + 0x120), (u32) (arg0 + 0x138), (u32) (arg0 + 0x110), 0U, 6U, 0U);
}

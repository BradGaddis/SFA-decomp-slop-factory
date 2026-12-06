#pragma opt_common_subs off
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_5648();                /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_238;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern const f32 lbl_12_rodata_2CC;
__declspec(section ".data") extern f32 lbl_12_rodata_2D8;
__declspec(section ".data") extern const f32 lbl_12_rodata_2DC;
__declspec(section ".data") extern f32 lbl_12_rodata_2E4;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;
extern f64 lbl_12_rodata_298;
__declspec(section ".data") extern f32 lbl_12_rodata_25C;
__declspec(section ".data") extern f32 lbl_12_rodata_23C;
extern void fn_8015E8DC(void *, void *, f32);

void fn_12_45A8(u8 *arg0, u32 arg1, u32 arg2) {
    u8 sp_frame[140] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x10))
#define arg_sp10 (*(s16 *)((u8 *)sp_frame + 0x0))
#define arg_sp12 (*(u16 *)(sp_frame + 0x2))
#define arg_sp14 (*(u16 *)(sp_frame + 0x4))
#define arg_sp18 (*(s16 *)(sp_frame + 0x8))
#define arg_sp1A (*(u16 *)(sp_frame + 0xA))
#define arg_sp1C (*(u16 *)(sp_frame + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp2C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp74 (*(M2C_UNK *)(sp_frame + 0x64))

    s32 temp_r3;
    s32 temp_r3_2;
    u32 *temp_r4;
    u32 temp_r0;
    u8 temp_r4_2;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x368);
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) temp_r0 != (u32)(temp_r4)) || ((u32) M2C_FIELD(arg0, u32 *, 0x36C) != (u32) *temp_r4)) {
        if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB1) >> 2U) & 1) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x378);
            if ((s8) temp_r4_2 != (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
                fn_800679D4((u32) temp_r3, (u32) (s8) temp_r4_2, arg2);
            }
        }
    } else {
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3_2 >= 0) {
            fn_80067A14((u32) temp_r3_2, (u32) temp_r4, arg2);
        }
    }
    fn_12_5648(arg0, 4);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x378) == (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        arg_sp40 = lbl_12_rodata_234;
        arg_sp48 = lbl_12_rodata_234;
        arg_sp44 = lbl_12_rodata_240;
        arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
        arg_sp1A = (s16) M2C_FIELD(arg0, s32 *, 0x94);
        arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
        fn_8001295C((s32) &arg_sp74, (s32) &arg_sp18, 4);
        arg_sp2C = arg_sp40;
        arg_sp30 = arg_sp44;
        arg_sp34 = arg_sp48;
        fn_800131C4(&arg_sp2C, &arg_sp2C, (void *)((u8 *)sp_frame + 0x64));
        arg_sp40 = arg_sp2C;
        arg_sp44 = arg_sp30;
        arg_sp48 = arg_sp34;
        fn_8015E8DC(&arg_sp40, &arg_sp40, lbl_12_rodata_25C * lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp40);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) -((lbl_12_rodata_2DC * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x90));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) -((lbl_12_rodata_2D8 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x94));
        arg_sp40 = lbl_12_rodata_238;
        arg_sp44 = lbl_12_rodata_240;
        arg_sp48 = lbl_12_rodata_234;
        arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x150);
        arg_sp12 = (s16) M2C_FIELD(arg0, s32 *, 0x154);
        arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x158);
        fn_8001295C((s32) &arg_sp50, (s32) &arg_sp10, 4);
        arg_sp20 = arg_sp40;
        arg_sp24 = arg_sp44;
        arg_sp28 = arg_sp48;
        fn_800131C4(&arg_sp20, &arg_sp20, (void *)((u8 *)sp_frame + 0x40));
        arg_sp40 = arg_sp20;
        arg_sp44 = arg_sp24;
        arg_sp48 = arg_sp28;
        fn_8015E8DC(&arg_sp40, &arg_sp40, lbl_12_rodata_23C * lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + arg_sp40);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + arg_sp44);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + arg_sp48);
        M2C_FIELD(arg0, s32 *, 0x150) = (s32) ((lbl_80385B08 * lbl_12_rodata_2E4) + (f32) M2C_FIELD(arg0, s32 *, 0x150));
        M2C_FIELD(arg0, s32 *, 0x154) = (s32) ((lbl_12_rodata_2CC * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x154));
    }
}

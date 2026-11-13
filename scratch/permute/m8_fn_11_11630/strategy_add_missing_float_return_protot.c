#include "types.h"

extern M2C_UNK fn_11_3C238();         /* extern */
extern s32 fn_11_3C64C();      /* extern */
extern s32 fn_11_3D880();                      /* extern */
extern s16 fn_11_3D8E0();                               /* extern */
extern void fn_11_118BC();
extern void fn_11_13070();
extern void fn_11_3BF48();
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_B98;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_BA0;
__declspec(section ".data") extern f32 lbl_11_rodata_BAC;
__declspec(section ".data") extern const f32 lbl_11_rodata_BB0;
__declspec(section ".data") extern f32 lbl_11_rodata_BB4;
__declspec(section ".data") extern f32 lbl_11_rodata_BB8;
__declspec(section ".data") extern f32 lbl_11_rodata_BC0;

void fn_11_11630(u8 *arg0, void const *arg1) {
    u8 sp_frame[8] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(u16 *)(sp_frame + 0x14))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    s16 temp_r0;
    s16 temp_ret;

    /* add `extern f32 fn_11_3D8E0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_11_3D8E0(M2C_FIELD(arg0, s32 *, 0x100));
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    M2C_FIELD(arg0, s16 *, 0xF4) = temp_ret;
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xF4);
    if (temp_r0 != 8) {
        if (temp_r0 < 8) {
            if (temp_r0 != 6) {
                if (temp_r0 < 6) {
                    goto block_6;
                }
                fn_8002010C((u32) arg0, 4U, temp_f1, ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_BB4;
            } else {
                goto block_6;
            }
        } else if (temp_r0 != 0x104) {
block_6:
            fn_8002010C((u32) arg0, 4U, temp_f1, ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_BAC;
        } else {
            fn_8002010C((u32) arg0, 4U, temp_f1, ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_BB0;
        }
    } else {
        fn_8002010C((u32) arg0, 4U, temp_f1, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_BB0;
    }
    M2C_FIELD(arg0, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(arg0, s32 *, 0x100), 1);
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_11_118BC);
    temp_f2 = M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = (int *) (&fn_11_13070);
    temp_f1_2 = M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0xC000);
    M2C_FIELD(arg0, M2C_UNK **, 0xC4) = (int *) (&fn_11_3BF48);
    M2C_FIELD(arg0, f32 *, 0x80) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1_2;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    fn_11_3C238(arg0, M2C_FIELD(arg0, s32 *, 0x100), temp_f1_2, temp_f2);
    M2C_FIELD(arg0, s32 *, 0x11C) = fn_11_3C64C(arg0, M2C_FIELD(arg0, s32 *, 0x100), arg0 + 0x110, 0);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xF4) == 6) {
        arg_sp30 = M2C_FIELD(&lbl_11_rodata_B98, s32 *, 0);
        arg_sp34 = M2C_FIELD(&lbl_11_rodata_B98, u16 *, 4);
        arg_sp40 = M2C_FIELD(&lbl_11_rodata_BA0, s32 *, 0);
        arg_sp44 = M2C_FIELD(&lbl_11_rodata_BA0, s32 *, 4);
        arg_sp48 = M2C_FIELD(&lbl_11_rodata_BA0, s32 *, 8);
        fn_800D335C((u32) &arg_sp28, 0U, (u32) arg0, 0xD9U, (u32) &arg_sp40, (u32) &arg_sp30, 2U, 1U, lbl_11_rodata_BB8);
        M2C_FIELD(arg0, s32 *, 0x1F0) = arg_sp28;
        M2C_FIELD(arg0, s32 *, 0x1F4) = arg_sp2C;
        arg_sp20 = M2C_FIELD(arg0, s32 *, 0x1F0);
        arg_sp24 = M2C_FIELD(arg0, s32 *, 0x1F4);
        fn_800D2EF8(&arg_sp20, (s32) (arg0 + 0x40));
        arg_sp18 = M2C_FIELD(arg0, s32 *, 0x1F0);
        arg_sp1C = M2C_FIELD(arg0, s32 *, 0x1F4);
        fn_800D27A8(&arg_sp18);
        M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) lbl_11_rodata_BB8;
        arg_sp10 = M2C_FIELD(arg0, s32 *, 0x1F0);
        arg_sp14 = M2C_FIELD(arg0, s32 *, 0x1F4);
        fn_800D1780((u32) &arg_sp10, 0xFFU, 0xFFU, 0xFFU, (u32) (s32) (lbl_11_rodata_BC0 * M2C_FIELD(arg0, f32 *, 0x1F8)), -1U);
    }
}

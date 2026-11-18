#include "types.h"

extern u32 fn_8011497C();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern f32 lbl_8038A830;
extern f32 lbl_8038A834;

u32 fn_80122848(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f30;
    s32 temp_r29;
    u32 temp_r3;
    u8 temp_r0;

    fn_8001DA20(0U, (u32) &arg_sp20);
    arg_sp30 = arg_sp20 - M2C_FIELD(arg0, f32 *, 0x70);
    arg_sp34 = arg_sp24 - M2C_FIELD(arg0, f32 *, 0x74);
    arg_sp38 = arg_sp28 - M2C_FIELD(arg0, f32 *, 0x78);
    __m2c_bw1 = (fn_8015ECE4(arg_sp28, arg_sp24));
    temp_f30 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(&arg_sp30, &arg_sp30);
    if ((fn_8015ECBC(arg0 + 0x110, &arg_sp30) > M2C_FIELD(arg0, f32 *, 0x1CC)) && ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0x1C4) * 0x28)), s16 *, 2) >= temp_f30) && (temp_f30 > M2C_FIELD(arg0, f32 *, 0x1D0))) {
        temp_r29 = arg0 + 0x40;
        fn_8015D214(temp_r29);
        fn_8015EAE8(&arg_sp10, (void *) arg1);
        arg_sp10 += M2C_FIELD(temp_r29, f32 *, 0x30);
        arg_sp14 += M2C_FIELD(temp_r29, f32 *, 0x34);
        arg_sp18 += M2C_FIELD(temp_r29, f32 *, 0x38);
        if (M2C_FIELD(arg0, u16 *, 0x100) & 2) {
            /* add `extern f32 fn_8011497C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_8011497C();
            if (temp_r3 != 0) {
                fn_80030E34((u32) &arg_sp30, (u32) &arg_sp10, temp_r3, (u32) &arg_sp20, (f32) *((u8 *)&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0x1C4) * 0x28)) / lbl_8038A830);
            } else {
                arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
                arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
                arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
            }
        } else {
            arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
            arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
            arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x1C6);
        if ((s8) temp_r0 > 1) {
            fn_80115770((u32) &arg_sp30, (u32) &arg_sp30, lbl_8038A834 * (f32) (s8) temp_r0);
        }
        __m2c_bw2 = (fn_800284DC(arg0, (u32) &arg_sp10, (u32) &arg_sp30, (u32) M2C_FIELD(arg0, s16 *, 0x1C4)));
        M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw2);
        fn_800CF3D0(arg0, (u32) M2C_FIELD(arg0, s16 *, 0x1C4), arg0 + 0x40, arg1, 1U, lbl_8038A7F4);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1C6) > 1) {
            M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C7) - 1);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1C7) > 0) {
                M2C_FIELD(arg0, f32 *, 0x1C8) = farg0;
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A80C;
            } else {
                M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) M2C_FIELD(arg0, u8 *, 0x1C6);
            }
        }
        return 1U;
    }
    return 0U;
}

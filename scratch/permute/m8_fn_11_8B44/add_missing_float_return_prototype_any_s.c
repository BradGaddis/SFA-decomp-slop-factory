#include "types.h"

extern f32 fn_11_3C9B4();                     /* extern */
extern void fn_11_8CDC();
__declspec(section ".data") extern const f32 lbl_11_rodata_858;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;

u32 fn_11_8B44(s32 arg0, void *arg1) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    f32 temp_f1;
    u32 temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r4;
    s8 phi_r5;
    s8 phi_r0;
    s8 phi_r0_2;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x130);
    if (temp_r3) {
        /* add `extern f32 fn_11_3C9B4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_11_3C9B4(arg1, &arg_sp20);
        M2C_FIELD(temp_r3, void **, 0x100) = arg1;
        fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_8CDC);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xF4) = 0x6F;
        M2C_FIELD(temp_r3, f32 *, 0x80) = arg_sp20;
        M2C_FIELD(temp_r3, f32 *, 0x84) = arg_sp24;
        M2C_FIELD(temp_r3, f32 *, 0x88) = arg_sp28;
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x100);
        phi_r5 = 0;
        if (temp_r3_2 == NULL) {

        } else {
            phi_r5 = (s8) M2C_FIELD(temp_r3_2, u8 *, 0x12);
        }
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (phi_r5 << 0xD);
        arg_sp10 = M2C_FIELD(temp_r3, s32 *, 0x90);
        arg_sp10 = (s16) M2C_FIELD(temp_r3, s32 *, 0x94);
        arg_sp14 = (s16) M2C_FIELD(temp_r3, s32 *, 0x98);
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r4 == NULL) {
            phi_r0_2 = 0;
        } else {
            phi_r0_2 = (s8) M2C_FIELD(temp_r4, u8 *, 4);
        }
        if (temp_r4 == NULL) {
            phi_r0 = 0;
        } else {
            phi_r0 = (s8) M2C_FIELD(temp_r4, u8 *, 5);
        }
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) (lbl_11_rodata_858 * (f32) phi_r0);
        M2C_FIELD(temp_r3, u32 *, 0x124) = fn_800976D0(temp_r3, temp_r3 + 0x80, (u32) &arg_sp10, phi_r0_2 & 1);
    }
    return temp_r3;
}

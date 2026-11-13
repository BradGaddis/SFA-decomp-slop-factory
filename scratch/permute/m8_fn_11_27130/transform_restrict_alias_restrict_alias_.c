#include "types.h"

extern M2C_UNK fn_11_3C504(); /* extern */
extern M2C_UNK fn_11_41ADC();   /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_11AC;
__declspec(section ".data") extern f32 lbl_11_rodata_11B0;
__declspec(section ".data") extern f32 lbl_11_rodata_11B4;
__declspec(section ".data") extern f32 lbl_11_rodata_11BC;

void fn_11_27130(u8 * __restrict arg0, u32 arg1, u8 const * __restrict arg2) {
    u8 *self = arg0;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f3;
    s16 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;

    M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | 0x200);
    temp_ret = fn_8001EEC0(arg1, arg1);
    temp_r3 = temp_ret;
    temp_r3_2 = fn_8001F194((u32) M2C_FIELD(arg1, u16 *, 0x28), (u32) (u64) temp_ret);
    M2C_FIELD(self, f32 *, 0x1D0) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(self, f32 *, 0x1D4) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
    M2C_FIELD(self, f32 *, 0x1D8) = (f32) M2C_FIELD(arg2, f32 *, 0x10);
    if (((s16) M2C_FIELD(temp_r3_2, s16 *, 6) > 0) && ((u16) M2C_FIELD(arg1, u16 *, 0x28) != 0x26) && ((M2C_FIELD(self, s16 *, 0xDE) - temp_r3) <= 0)) {
        fn_11_41ADC(self + 0x40, self + 0x1A0, self + 0x1B0, arg1);
        M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | 0x40);
    }
    temp_r0 = M2C_FIELD(self, s16 *, 0xDE);
    if ((temp_r0 > 0) && ((s32) temp_r3 > 0)) {
        M2C_FIELD(self, s16 *, 0xDE) = (s16) (temp_r0 - temp_r3);
        M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_11_rodata_11B4;
        fn_800EB088((u32) (arg2 + 8), (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
        if ((s16) M2C_FIELD(self, s16 *, 0xDE) <= 0) {
            M2C_FIELD(self, s16 *, 0xDE) = 0;
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
            fn_80020FD4((u32) self);
            return;
        }
        fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_11B4, lbl_11_rodata_11B0);
        goto block_9;
    }
block_9:
    arg_sp10 = M2C_FIELD(self, f32 *, 0x80) - M2C_FIELD(arg2, f32 *, 8);
    arg_sp14 = M2C_FIELD(self, f32 *, 0x84) - M2C_FIELD(arg2, f32 *, 0xC);
    temp_f3 = M2C_FIELD(self, f32 *, 0x88);
    arg_sp18 = temp_f3 - M2C_FIELD(arg2, f32 *, 0x10);
    fn_11_3C504(self + 0x160, &arg_sp10, 0, &lbl_11_rodata_11BC, lbl_11_rodata_11BC, lbl_11_rodata_11AC, temp_f3);
}

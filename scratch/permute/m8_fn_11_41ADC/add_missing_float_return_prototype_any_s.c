#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1680;
__declspec(section ".data") extern f32 lbl_11_rodata_1698;
__declspec(section ".data") extern f32 lbl_11_rodata_169C;
__declspec(section ".data") extern f32 lbl_11_rodata_16A0;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

    extern M2C_UNK __m2c_bw1;
void fn_11_41ADC(u8 * __restrict arg0, u32 arg1, void * __restrict arg2, void * __restrict arg3) {
    f32 __m2c_bw1;
    u8 *self = arg0;
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f31;
    u32 temp_r28;
    u32 temp_r3;
    u8 temp_r0;

  temp_r28 = fn_8001F194((u32) M2C_FIELD(arg3, u16 *, 0x28), arg1);
     temp_r0 = M2C_FIELD(arg3, u8 *, 0x20);
    if ((s32) temp_r0 == 2) {
        goto block_9;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_5;
    }
    if ((s32) temp_r0 == 0) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_8;
    }
    goto block_11;
block_5:
    if ((s32) temp_r0 >= 4) {
        goto block_11;
    }
    goto block_10;
block_7:
    arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
    arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
    arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
    goto block_11;
block_8:
    arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
    arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
    arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
    goto block_11;
block_9:
    arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
    arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
    arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
    goto block_11;
block_10:
    arg_sp10 = M2C_FIELD(self, f32 *, 0x40);
    arg_sp14 = M2C_FIELD(self, f32 *, 0x44);
    arg_sp18 = M2C_FIELD(self, f32 *, 0x48);
block_11:
    fn_8015E8A8(&arg_sp10, self + 0x40, &arg_sp10);
    __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
    *((s32 *) &arg_sp14) = lbl_11_rodata_1680;
    fn_8015E904(&arg_sp10, &arg_sp10);
    arg_sp14 = (f32) M2C_FIELD(temp_r28, s16 *, 6);
    if ((u16) M2C_FIELD(arg3, u16 *, 0x28) != 0x45) {
        goto block_13;
    }
    arg_sp14 = lbl_11_rodata_1698;
block_13:
    arg_sp14 = (lbl_11_rodata_1698 + (arg_sp14 / lbl_11_rodata_169C)) - (temp_f31 / arg_sp14);
    if ((u16) M2C_FIELD(arg3, u16 *, 0x28) != 0x26) {
        goto block_17;
    }
    /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 == 0) {
        goto block_17;
    }
    if ((u8) M2C_FIELD(temp_r3, u8 *, 4) != 7) {
        goto block_17;
    }
    arg_sp10 += M2C_FIELD(temp_r3, f32 *, 0x20C) / lbl_11_rodata_169C;
    arg_sp18 += M2C_FIELD(temp_r3, f32 *, 0x214) / lbl_11_rodata_169C;
block_17:
    fn_8015E8DC((void *) arg1, &arg_sp10, (s32) &lbl_11_rodata_16A0);
    fn_8015E8DC((void *) arg1, (void *) arg1, (s32) &lbl_80385B08);
    M2C_FIELD(arg2, s32 *, 0) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
    M2C_FIELD(arg2, s32 *, 4) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
    M2C_FIELD(arg2, s32 *, 8) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
    return;
}

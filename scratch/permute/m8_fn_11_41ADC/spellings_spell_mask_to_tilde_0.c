#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1680;
__declspec(section ".data") extern f32 lbl_11_rodata_1698;
__declspec(section ".data") extern f32 lbl_11_rodata_169C;
__declspec(section ".data") extern f32 lbl_11_rodata_16A0;
extern volatile s32 lbl_80385AFC;
extern volatile f32 lbl_80385B08;

void fn_11_41ADC(u8 const * __restrict arg0, u32 arg1, void const * __restrict arg2, void const * __restrict arg3, void const * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18) {
    u8 const *self = arg0;
    u16 s0;
    f32 temp_f31;
    u32 temp_r28;
    u32 temp_r3;
    u8 temp_r0;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    M2C_FIELD(sp + (-0x60 - ((s32) sp & ~0xFFFFFFF0)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r0 = M2C_FIELD(arg3, u8 *, 0x20);
    temp_r28 = fn_8001F194((u32) M2C_FIELD(arg3, u16 *, 0x28), arg1);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
        arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
        arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
        break;
    case 1:
        arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
        arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
        arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
        break;
    case 2:
        arg_sp10 = M2C_FIELD(arg3, f32 *, 4);
        arg_sp14 = M2C_FIELD(arg3, f32 *, 8);
        arg_sp18 = M2C_FIELD(arg3, f32 *, 0xC);
        break;
    case 3:
        arg_sp10 = M2C_FIELD(self, f32 *, 0x40);
        arg_sp14 = M2C_FIELD(self, f32 *, 0x44);
        arg_sp18 = M2C_FIELD(self, f32 *, 0x48);
        break;
    }
    fn_8015E8A8(&arg_sp10, self + 0x40, &arg_sp10);
    temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    arg_sp14 = lbl_11_rodata_1680;
    fn_8015E904(&arg_sp10, &arg_sp10);
    arg_sp14 = (f32) M2C_FIELD(temp_r28, s16 *, 6);
    if ((u16) M2C_FIELD(arg3, u16 *, 0x28) == 0x45) {
        arg_sp14 = lbl_11_rodata_1698;
    }
    arg_sp14 = (lbl_11_rodata_1698 + (arg_sp14 / lbl_11_rodata_169C)) - (temp_f31 / arg_sp14);
    if ((u16) M2C_FIELD(arg3, u16 *, 0x28) == 0x26) {
        temp_r3 = fn_8001DB04(0U);
        if ((temp_r3 != 0) && ((u8) M2C_FIELD(temp_r3, u8 *, 4) == 7)) {
            arg_sp10 += M2C_FIELD(temp_r3, f32 *, 0x20C) / lbl_11_rodata_169C;
            arg_sp18 += M2C_FIELD(temp_r3, f32 *, 0x214) / lbl_11_rodata_169C;
        }
    }
    fn_8015E8DC((void *) arg1, &arg_sp10, (s32) &lbl_11_rodata_16A0);
    fn_8015E8DC((void *) arg1, (void *) arg1, (s32) &lbl_80385B08);
    M2C_FIELD(arg2, s32 *, 0) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
    M2C_FIELD(arg2, s32 *, 4) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
    M2C_FIELD(arg2, s32 *, 8) = (s32) ((s32) (lbl_80385AFC * ((fn_801F9500() & 0x7FF) - 0x400)) / 256);
}

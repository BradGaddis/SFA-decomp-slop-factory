#include "types.h"

M2C_UNK fn_11_3A150(u32 *, s32);                    /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_8C8;
__declspec(section ".data") extern f32 lbl_11_rodata_8F4;
__declspec(section ".data") extern f32 lbl_11_rodata_904;
__declspec(section ".data") extern f32 lbl_11_rodata_908;
__declspec(section ".data") extern f32 lbl_11_rodata_90C;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp18;
void fn_11_A1C0(u8 arg0[0], void *arg_sp0, f32 arg_sp10, u32 arg_sp1C, u32 arg_sp20, s32 arg_sp24, M2C_UNK arg_sp30, M2C_UNK arg_sp40) {
    u16 s0;
    f32 temp_f1;
    s32 temp_r29;
    u32 temp_ret;
    u8 *temp_r31;
    void *temp_r3;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x70 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    fn_11_3A150(&arg_sp1C, (int) temp_r31 + (int) 0x70);
    temp_r29 = (s32) ((lbl_11_rodata_904 * (lbl_11_rodata_908 * (f32) M2C_FIELD(arg0, s32 *, 0x100))) / lbl_11_rodata_90C);
    arg_sp10 = M2C_FIELD(temp_r31, f32 *, 0xBC) * fn_8015F068(temp_r29);
    temp_f1 = M2C_FIELD(temp_r31, f32 *, 0xBC) * fn_8015EFD0(temp_r29);
    arg_sp18 = lbl_11_rodata_8C8;
    arg_sp14 = temp_f1;
    fn_8015D1C4();
    temp_ret = fn_8015D484(arg_sp20, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D2A4(arg_sp1C, (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp10, &arg_sp10);
    fn_8015E874(arg0 + 0x80, temp_r31 + 0x60, &arg_sp10);
    if ((arg0 + 0x90) != NULL) {
        M2C_FIELD(arg0, u32 *, 0x90) = arg_sp1C;
        M2C_FIELD(arg0, u32 *, 0x94) = arg_sp20;
        M2C_FIELD(arg0, s32 *, 0x98) = arg_sp24;
    }
    temp_r3 = arg0 + 0x80;
    fn_8015E874(temp_r3, temp_r3, arg0 + 0x120);
    temp_r3_2 = arg0 + 0x120;
    fn_8015E874(temp_r3_2, temp_r3_2, arg0 + 0x130);
    if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 4) {
        fn_801269FC(NULL, &arg_sp30);
        fn_8015E8A8(&arg_sp40, &arg_sp30, arg0 + 0x80);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_11_rodata_8F4) {
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xC4) == 0) {
                fn_8001F548((u32) arg0, 0U);
                M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) (M2C_FIELD(temp_r31, s32 *, 0xC4) | (1 << M2C_FIELD(arg0, s32 *, 0x100)));
            }
        } else {
            M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) (M2C_FIELD(temp_r31, s32 *, 0xC4) & ~(1 << M2C_FIELD(arg0, s32 *, 0x100)));
        }
    }
}

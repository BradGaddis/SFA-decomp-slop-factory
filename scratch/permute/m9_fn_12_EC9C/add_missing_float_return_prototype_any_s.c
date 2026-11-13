#include "types.h"

extern void fn_12_EF94();
__declspec(section ".data") extern f32 lbl_12_bss_28;
__declspec(section ".data") extern u8 lbl_12_bss_2C;
__declspec(section ".data") extern M2C_UNK lbl_12_data_3D8;
__declspec(section ".data") extern f32 lbl_12_rodata_6EC;
__declspec(section ".data") extern const f32 lbl_12_rodata_6F0;
__declspec(section ".data") extern f32 lbl_12_rodata_6F4;
__declspec(section ".data") extern const f32 lbl_12_rodata_700;
__declspec(section ".data") extern f32 lbl_12_rodata_704;
__declspec(section ".data") extern f32 lbl_12_rodata_708;
__declspec(section ".data") extern const f32 lbl_12_rodata_70C;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_80123034;
    extern M2C_UNK fn_801239BC;
u32 fn_12_EC9C(s32 arg0, s8 arg1, s8 arg2) {
    u8 sp_frame[152] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))

    f32 var_f0;
    u8 temp_r0;
    u32 temp_r3;
    u32 temp_ret;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x220);
    temp_r3 = temp_ret;
    if (!temp_r3) {
        goto block_16;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x9100;
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_EF94);
    M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float)) (fn_80123034);
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    fn_80106FBC(&arg_sp50);
    if (arg1 >= 2) {
        goto block_3;
    }
    arg_sp20 = arg_sp5C;
    goto block_6;
block_3:
    if (3 >= arg1) {
        goto block_5;
    }
    arg_sp20 = arg_sp60;
    goto block_6;
block_5:
    arg_sp20 = lbl_12_rodata_6F0;
block_6:
    if (!(arg1 & 1)) {
        goto block_8;
    }
    var_f0 = arg_sp68;
    goto block_9;
block_8:
    var_f0 = arg_sp64;
block_9:
    arg_sp24 = var_f0;
    temp_r0 = (arg1 + (6 * arg2)) * 2;
  arg_sp30 = 0;
     arg_sp28 = lbl_12_rodata_6F4;
    arg_sp34 = 0;
    arg_sp38 = 0;
    arg_sp1C = 0;
    arg_sp1C = 0;
    arg_sp40 = 0;
    if ((s8) lbl_12_bss_2C != 0) {
        goto block_11;
    }
    lbl_12_bss_2C = 1;
    lbl_12_bss_28 = lbl_12_rodata_700;
block_11:
    M2C_FIELD(temp_r3, f32 *, 0x200) = (f32) (lbl_12_rodata_704 * (f32) (s8) *((u8 *)&lbl_12_data_3D8 + temp_r0) * lbl_12_bss_28);
    M2C_FIELD(temp_r3, f32 *, 0x204) = (f32) (lbl_12_rodata_704 * (f32) (s8) M2C_FIELD(((u8 *)&lbl_12_data_3D8 + temp_r0), u8 *, 1) * lbl_12_bss_28);
    M2C_FIELD(temp_r3, f32 *, 0x208) = (f32) lbl_12_rodata_6F0;
    if (arg2 != 2) {
        goto block_13;
    }
    arg_sp20 = arg_sp5C;
    arg_sp24 = arg_sp68;
    arg_sp28 = -((lbl_12_rodata_708 * (f32) arg1) + lbl_12_rodata_6EC);
block_13:
    if (fn_80123238(temp_r3, (u32) &arg_sp10) == 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3, u16 *, 0x100) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x100) | 0x80);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x87E;
    fn_8001F4C0((void *) temp_r3, 0x3C);
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
    M2C_FIELD(temp_r3, s8 *, 0x211) = arg2;
    M2C_FIELD(temp_r3, s8 *, 0x212) = arg1;
    M2C_FIELD(temp_r3, f32 *, 0x20C) = (f32) lbl_12_rodata_70C;
    M2C_FIELD(temp_r3, f32 *, 0x1F0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x110);
    M2C_FIELD(temp_r3, f32 *, 0x1F4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x114);
    M2C_FIELD(temp_r3, f32 *, 0x1F8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x118);
    M2C_FIELD(temp_r3, s32 *, 0x214) = arg0;
    M2C_FIELD(temp_r3, u8 ***, 0x218) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
    goto block_16;
block_15:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
block_16:
    return temp_r3;
}

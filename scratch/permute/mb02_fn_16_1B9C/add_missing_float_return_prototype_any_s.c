#include "types.h"

__declspec(section ".data") extern s32 lbl_16_bss_2B8;
__declspec(section ".data") extern u8 lbl_16_bss_2BC;
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_210;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_21C;
__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_244;
__declspec(section ".data") extern f32 lbl_16_rodata_2A0;
__declspec(section ".data") extern f32 lbl_16_rodata_2A4;
extern f32 lbl_80385B08;

void fn_16_1B9C(void *arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(f32 *)(sp_frame - 0x20))
#define arg_sp14 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x18))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))

    f32 temp_f1;
    s32 temp_r5;
    u32 *var_r4;
    u32 temp_r3;

    var_r4 = M2C_FIELD(arg0, u32 **, 0x38);
    if (var_r4 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x3C)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r4 = NULL;
block_4:
    if (var_r4 == NULL) {
        goto block_19;
    }
    if ((s32) M2C_FIELD(var_r4, s32 *, 0x34) != 2) {
        goto block_19;
    }
    if ((s8) M2C_FIELD(var_r4, u8 *, 0x33C) != 0) {
        goto block_19;
    }
    if (M2C_FIELD(var_r4, f32 *, 0x39C) >= M2C_FIELD(&lbl_16_data_0, f32 *, 0x234)) {
        goto block_19;
    }
    if ((s8) M2C_FIELD(var_r4, u8 *, 0x33E) == 0) {
        goto block_19;
    }
    if (M2C_FIELD(var_r4, s16 *, 0xDE) <= 0) {
        goto block_19;
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x40) <= lbl_16_rodata_23C)) {
        goto block_19;
    }
    /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 == 0) {
        goto block_15;
    }
    if ((s8) lbl_16_bss_2BC != 0) {
        goto block_14;
    }
    lbl_16_bss_2BC = 1;
    lbl_16_bss_2B8 = 0;
block_14:
    arg_sp30 = lbl_16_rodata_23C;
    arg_sp34 = lbl_16_rodata_2A0;
    arg_sp38 = lbl_16_rodata_23C;
    arg_sp10 = M2C_FIELD(&lbl_16_rodata_21C, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_16_rodata_21C, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_16_rodata_21C, f32 *, 8);
    temp_f1 = M2C_FIELD(&lbl_16_rodata_210, f32 *, 0) * fn_8015EFD0(lbl_16_bss_2B8);
    arg_sp14 = M2C_FIELD(&lbl_16_rodata_210, f32 *, 4);
    arg_sp10 = temp_f1;
    arg_sp18 = M2C_FIELD(&lbl_16_rodata_210, f32 *, 0) * -fn_8015F068(lbl_16_bss_2B8);
    fn_800CF3D0((u32) var_r4, 0x65U, (u32) (var_r4 + 0x40), (u32) &arg_sp10, 1U, lbl_16_rodata_244);
    fn_8015D214((s32) (var_r4 + 0x40));
    fn_8015D484((u32) lbl_16_bss_2B8);
    temp_r5 = lbl_16_bss_2B8 + 0x10000;
    lbl_16_bss_2B8 = (s32) (u16) (lbl_16_bss_2B8 + 0xA000);
    fn_8015EA1C(&arg_sp20, &lbl_16_rodata_210, temp_r5, (s32) &lbl_16_bss_2B8, M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8015EAE8(&arg_sp30, &arg_sp30);
    fn_80026DFC((s32) arg0, (s32) &arg_sp20, (s32) &arg_sp30, 0x65, (s32) temp_r3);
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (M2C_FIELD(arg0, s32 *, 0x48) - 1);
    goto block_16;
block_15:
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
block_16:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) <= 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x230);
    return;
block_18:
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (lbl_16_rodata_244 + (M2C_FIELD(var_r4, f32 *, 0x39C) / lbl_16_rodata_2A4));
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) ((f32) M2C_FIELD(&lbl_16_data_0, s16 *, 0x228) - (M2C_FIELD(var_r4, f32 *, 0x39C) / M2C_FIELD(&lbl_16_data_0, f32 *, 0x22C)));
block_19:
    return;
}

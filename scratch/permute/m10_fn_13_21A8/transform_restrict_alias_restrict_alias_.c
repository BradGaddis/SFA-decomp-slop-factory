#include "types.h"

extern void fn_13_1A60();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_190;
__declspec(section ".data") extern M2C_UNK lbl_13_data_10;
__declspec(section ".data") extern f32 lbl_13_rodata_18C;
__declspec(section ".data") extern const f32 lbl_13_rodata_1A4;
__declspec(section ".data") extern f32 lbl_13_rodata_1AC;
extern f32 lbl_80385B08;

void fn_13_21A8(u8 const * __restrict arg0, s32 arg3) {
    u8 const *self = arg0;
    u8 sp_frame[24] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f1;
    f32 temp_f6;
    f32 temp_f5;
    u32 *var_r29;
    u32 *var_r5;
    u8 *temp_r3;
    u8 *temp_r4;

    fn_80040C8C(self + 0x110, (u8 *)&lbl_13_data_10 + 0x4C, 1, arg3);
    M2C_FIELD(self, M2C_UNK **, 0x20) = (int *) (&fn_13_1A60);
    M2C_FIELD(self, s32 *, 0x24) = 0;
    var_r29 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2C0);
    if (!var_r29) {
        goto block_3;
    }
    if ((u32) *var_r29 != (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r29 = NULL;
block_4:
    if (var_r29 == NULL) {
        goto block_15;
    }
    temp_f1 = (lbl_13_rodata_18C * lbl_80385B08) + M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4);
    M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) = temp_f1;
    if (!(temp_f1 > lbl_13_rodata_1A4)) {
        goto block_7;
    }
    M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) = (f32) lbl_13_rodata_1A4;
block_7:
    temp_r4 = (u8 *)&lbl_13_data_10 + 0x30;
    temp_r3 = (u8 *)&lbl_13_data_10 + 0x40;
    temp_f5 = M2C_FIELD(temp_r4, f32 *, 4);
    temp_f6 = M2C_FIELD(temp_r4, f32 *, 8);
    arg_sp10 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(&lbl_13_data_10, f32 *, 0x40) - M2C_FIELD(&lbl_13_data_10, f32 *, 0x30))) + M2C_FIELD(&lbl_13_data_10, f32 *, 0x30);
    arg_sp14 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(temp_r3, f32 *, 4) - temp_f5)) + temp_f5;
    arg_sp18 = (M2C_FIELD(&lbl_13_bss_190, f32 *, 0x2B4) * (M2C_FIELD(temp_r3, f32 *, 8) - temp_f6)) + temp_f6;
    fn_8015D1C4();
    fn_80020318(var_r29 + 0x80);
    fn_8015D484(M2C_FIELD(var_r29, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(self + 0x40, &arg_sp10, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r5 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2B8);
    if (var_r5 == NULL) {
        goto block_10;
    }
    if ((u32) var_r5[0] != (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2B8), u32 *, 4)) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_r5 = NULL;
block_11:
    if (var_r5 == NULL) {
        goto block_13;
    }
    arg_sp30 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x80) + M2C_FIELD(var_r29, f32 *, 0x80));
    arg_sp34 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x84) + M2C_FIELD(var_r29, f32 *, 0x84));
    arg_sp38 = lbl_13_rodata_18C * (M2C_FIELD(var_r5, f32 *, 0x88) + M2C_FIELD(var_r29, f32 *, 0x88));
    goto block_14;
block_13:
    arg_sp30 = M2C_FIELD(var_r29, f32 *, 0x80);
    arg_sp34 = M2C_FIELD(var_r29, f32 *, 0x84);
    arg_sp38 = M2C_FIELD(var_r29, f32 *, 0x88);
block_14:
    fn_8015E8A8(&arg_sp1C, self + 0x40, &arg_sp30);
    fn_800319F0((u32) (self + 0x50), (u32) (self + 0x54), (u32) &arg_sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_15:
    M2C_FIELD(self, s32 *, 0x58) = -0x11C7;
    M2C_FIELD(self, f32 *, 0x1C0) = (f32) M2C_FIELD(self, f32 *, 0x40);
    M2C_FIELD(self, f32 *, 0x1C4) = (f32) M2C_FIELD(self, f32 *, 0x44);
    M2C_FIELD(self, f32 *, 0x1C8) = (f32) M2C_FIELD(self, f32 *, 0x48);
    M2C_FIELD(self, s32 *, 0x1D0) = (s32) M2C_FIELD(self, s32 *, 0x50);
    M2C_FIELD(self, s32 *, 0x1D4) = (s32) M2C_FIELD(self, s32 *, 0x54);
    M2C_FIELD(self, s32 *, 0x1D8) = (s32) M2C_FIELD(self, s32 *, 0x58);
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_13_rodata_1AC;
    M2C_FIELD(self, f32 *, 0x5C) = (f32) lbl_13_rodata_1AC;
    M2C_FIELD(self, f32 *, 0x12C) = (f32) lbl_13_rodata_1A4;
    M2C_FIELD(self, f32 *, 0x60) = (f32) lbl_13_rodata_1A4;
    fn_8003E828(1U);
    fn_8003E878(1);
    return;
}

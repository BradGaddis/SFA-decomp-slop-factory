#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_86C;
__declspec(section ".data") extern f32 lbl_12_rodata_870;
__declspec(section ".data") extern f32 lbl_12_rodata_880;
__declspec(section ".data") extern const f32 lbl_12_rodata_8A0;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_12B94(void * __restrict arg0) {
    void *self = arg0;
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(s16 *)(sp_frame + 0x20))
#define arg_sp34 (*(u16 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_spBC (*(s32 *)(sp_frame + 0xAC))

    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    s32 temp_r3;
    s32 var_r27;
    u8 *temp_r11;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *var_r28;

    if ((s32) M2C_FIELD(self, u8 *, 0xFE) != 1) {
        goto block_16;
    }
    temp_r3 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r3 != 0) {
        goto block_3;
    }
    M2C_FIELD(self, s32 *, 0x34) = (s32) (temp_r3 + 1);
    return;
block_3:
    if (temp_r3 != 1) {
        goto block_11;
    }
    temp_r5 = M2C_FIELD(self, void **, 0x154);
    temp_r6 = M2C_FIELD(self, void **, 0x158);
    temp_f4 = M2C_FIELD(temp_r5, f32 *, 0x84) - M2C_FIELD(temp_r6, f32 *, 0x84);
    temp_f3 = M2C_FIELD(temp_r5, f32 *, 0x80) - M2C_FIELD(temp_r6, f32 *, 0x80);
    temp_f2 = lbl_12_rodata_86C * M2C_FIELD(&lbl_80223CE8, f32 *, 0x11B8);
    temp_f4_2 = M2C_FIELD(temp_r5, f32 *, 0x88) - M2C_FIELD(temp_r6, f32 *, 0x88);
    if (!((temp_f2 * temp_f2) > ((temp_f4_2 * temp_f4_2) + ((temp_f3 * temp_f3) + (temp_f4 * temp_f4))))) {
        goto block_14;
    }
    arg_sp28 = 0;
    arg_sp2C = -1;
    var_r28 = self;
    temp_f31 = lbl_12_rodata_880;
    var_r27 = 0;
loop_9:
    temp_r11 = M2C_FIELD(var_r28, void **, 0x154);
    M2C_FIELD(temp_r11, f32 *, 0xE0) = (f32) (temp_f31 * M2C_FIELD(temp_r11, f32 *, 0xE0));
    M2C_FIELD(temp_r11, f32 *, 0xE4) = (f32) (temp_f31 * M2C_FIELD(temp_r11, f32 *, 0xE4));
    M2C_FIELD(temp_r11, f32 *, 0xE8) = (f32) (temp_f31 * M2C_FIELD(temp_r11, f32 *, 0xE8));
    M2C_FIELD(temp_r11, s8 *, 0xF9) = 1;
    temp_f2_2 = -M2C_FIELD(&lbl_80223CE8, f32 *, 0x11B8);
    temp_f4_3 = M2C_FIELD(temp_r11, f32 *, 0xE0) * temp_f2_2;
    arg_sp38 = temp_f4_3;
    temp_f3_2 = M2C_FIELD(temp_r11, f32 *, 0xE4) * temp_f2_2;
    arg_sp3C = temp_f3_2;
    temp_f2_3 = M2C_FIELD(temp_r11, f32 *, 0xE8) * temp_f2_2;
    arg_sp40 = temp_f2_3;
    arg_sp38 = temp_f4_3 + M2C_FIELD(temp_r11, f32 *, 0x80);
    arg_sp3C = temp_f3_2 + M2C_FIELD(temp_r11, f32 *, 0x84);
    arg_sp40 = temp_f2_3 + M2C_FIELD(temp_r11, f32 *, 0x88);
    arg_sp30 = (s16) M2C_FIELD(temp_r11, s32 *, 0x90);
    arg_sp30 = (s16) M2C_FIELD(temp_r11, s32 *, 0x94);
    arg_sp34 = (s16) M2C_FIELD(temp_r11, s32 *, 0x98);
    fn_800D335C((u32) &arg_sp20, (u32) &arg_sp28, (u32) self, 0x13FU, (u32) &arg_sp38, (u32) &arg_sp30, 4U, 1U, lbl_12_rodata_86C);
    arg_sp18 = arg_sp28;
    arg_sp1C = arg_sp2C;
    fn_800D1780((u32) &arg_sp18, 0U, 0U, 0U, 0U, 1U);
    var_r27 += 1;
    var_r28 += 4;
    if (var_r27 < 2) {
        goto loop_9;
    }
    fn_800D335C((u32) &arg_sp10, (u32) &arg_sp28, (u32) self, 0x71U, (u32) &arg_sp38, (u32) &arg_sp30, 0U, 1U, lbl_12_rodata_8A0);
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_12_rodata_870;
    goto block_14;
block_11:
    if (temp_r3 != 2) {
        goto block_14;
    }
    M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x11C) != lbl_12_rodata_870) {
        goto block_14;
    }
    M2C_FIELD(M2C_FIELD(self, void **, 0x154), s8 *, 0xF9) = 0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x158), s8 *, 0xF9) = 0;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
block_14:
    fn_80106FBC(&arg_sp50);
    if ((s32) (arg_spBC - M2C_FIELD(self, s16 *, 0x150)) <= 4) {
        goto block_16;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_16:
    return;
}

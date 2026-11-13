#include "types.h"

extern u8 *lbl_80386360;
extern const f32 lbl_80389F70;

u32 fn_8010712C(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    u32 var_r3;
    u8 *temp_r30;
    u8 *temp_r3;

    *((s32 *) &var_r3) = arg0;
    if ((void *) lbl_80386360 == NULL) {
        goto block_8;
    }
    if ((s32) var_r3 < 0) {
        goto block_8;
    }
    temp_r3 = M2C_FIELD(lbl_80386360, void **, 0xE0);
    if ((s32) var_r3 < (s32) M2C_FIELD(temp_r3, s32 *, 4)) {
        goto block_4;
    }
    return (u32) temp_r3;
block_4:
    M2C_FIELD(lbl_80386360, u32 *, 0x1C0) = var_r3;
    M2C_FIELD(lbl_80386360, f32 *, 0x1CC) = (f32) lbl_80389F70;
    M2C_FIELD(lbl_80386360, f32 *, 0x1D0) = (f32) lbl_80389F70;
    fn_80106A28((s32) lbl_80386360);
    temp_r30 = (unsigned char *) (M2C_FIELD(lbl_80386360, s32 *, 0xE4) + (M2C_FIELD(lbl_80386360, u32 *, 0x1C0) * 0x6C));
    fn_800FA944(&arg_sp20, temp_r30, temp_r30 + 0xC, temp_r30 + 0x18, temp_r30 + 0x24, ((s32)0));
    M2C_FIELD(lbl_80386360, f32 *, 0x80) = arg_sp20;
    M2C_FIELD(lbl_80386360, f32 *, 0x84) = arg_sp24;
    M2C_FIELD(lbl_80386360, f32 *, 0x88) = arg_sp28;
    fn_800FA944(&arg_sp10, temp_r30, temp_r30 + 0xC, temp_r30 + 0x18, temp_r30 + 0x24, (s32) lbl_80386360);
    fn_8015E8A8(&arg_sp30, &arg_sp10, &arg_sp20);
    fn_800F98F0(&arg_sp30, lbl_80386360 + 0x90);
    M2C_FIELD(lbl_80386360, s32 *, 0x240) = (s32) M2C_FIELD(lbl_80386360, s32 *, 0x90);
    M2C_FIELD(lbl_80386360, s32 *, 0x244) = (s32) M2C_FIELD(lbl_80386360, s32 *, 0x94);
    M2C_FIELD(lbl_80386360, s32 *, 0x248) = (s32) M2C_FIELD(lbl_80386360, s32 *, 0x98);
    M2C_FIELD(lbl_80386360, u8 **, 0xE8) = (unsigned char *) (fn_801072C4(0));
    M2C_FIELD(lbl_80386360, u8 *, 0x22D) = fn_8010740C();
    if ((s8) M2C_FIELD(lbl_80386360, u8 *, 0x22D) == 0) {
        goto block_6;
    }
    M2C_FIELD(lbl_80386360, s8 *, 0x22C) = 1;
    goto block_7;
block_6:
    M2C_FIELD(lbl_80386360, s8 *, 0x22C) = 0;
block_7:
    M2C_FIELD(lbl_80386360, s8 *, 0x22E) = fn_801073A0((s32) var_r3);
    var_r3 = (u32) lbl_80386360;
    M2C_FIELD(var_r3, s32 *, 0x230) = 0;
block_8:
    return var_r3;
}

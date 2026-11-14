#include "types.h"

extern void fn_13_887C();
extern void fn_13_88E8();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern M2C_UNK lbl_13_data_148;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_554;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_56C;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_578;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6C0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6C8;
__declspec(section ".data") extern const f32 lbl_13_rodata_6D0;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;

void fn_13_5400(u8 *arg0) {
    u8 sp_frame[84] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(u32* *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(u32* *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(u16 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))

    M2C_UNK *var_r31;
    s32 var_r29;
    u32 *temp_r3;
    u32 *var_r4;
    u32 temp_r30;
    u32 temp_r3_2;
    u32 temp_ret;
    u8 var_r4_2;
    u8 *var_r30;

    var_r4 = M2C_FIELD(arg0, u32 **, 0xC0);
    if (var_r4 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0xC4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r4 = NULL;
block_4:
    if (var_r4 == NULL) {
        goto block_6;
    }
    if ((s8) M2C_FIELD(var_r4, u8 *, 0x222) == 0) {
        goto block_7;
    }
block_6:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_7:
    var_r30 = arg0;
    var_r31 = &lbl_13_rodata_554;
    var_r29 = 0;
loop_8:
    temp_r3 = M2C_FIELD(var_r30, u32 **, 0xD0);
    var_r4_2 = 0;
    if (temp_r3 == NULL) {
        goto block_11;
    }
    if ((u32) *temp_r3 != (u32) M2C_FIELD(var_r30, u32 *, 0xD4)) {
        goto block_11;
    }
    var_r4_2 = 1;
block_11:
    if (var_r4_2 != 0) {
        goto block_14;
    }
    M2C_FIELD(var_r30, f32 *, 0xD8) = (f32) (M2C_FIELD(var_r30, f32 *, 0xD8) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(var_r30, f32 *, 0xD8) != lbl_13_rodata_6A0) {
        goto block_14;
    }
    fn_800D335C((u32) &arg_sp30, (u32) (var_r30 + 0xD0), (u32) var_r4, 0x261U, (u32) var_r31, 0U, 0U, 1U, lbl_13_rodata_6C0);
    arg_sp28 = M2C_FIELD(var_r30, u32 **, 0xD0);
    arg_sp2C = M2C_FIELD(var_r30, u32 *, 0xD4);
    fn_800D2EF8(&arg_sp28, (s32) (var_r4 + 0x40));
  arg_sp24 = M2C_FIELD(var_r30, u32 *, 0xD4);
     arg_sp20 = M2C_FIELD(var_r30, u32 **, 0xD0);
    fn_800D23DC(&arg_sp20);
block_14:
    var_r29 += 1;
    var_r31 += 0xC;
    var_r30 += 0xC;
    if (var_r29 < 2) {
        goto loop_8;
    }
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xCC) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0xCC) != lbl_13_rodata_6A0) {
        goto block_25;
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EAE8(&arg_sp70, &lbl_80223480);
    fn_8015EA1C(&arg_sp60, (u8 *)&lbl_13_rodata_554 + (M2C_FIELD(arg0, s16 *, 0xC8) * 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r30 = M2C_FIELD(arg0, u32 *, 0x10);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x190), -1, 0x400);
    temp_r3_2 = temp_ret;
    if (!temp_r3_2) {
        goto block_18;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    fn_8001F4C0((void *) temp_r3_2, (s32) (u16) M2C_FIELD(&lbl_13_data_148, s16 *, 6));
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_13_887C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_13_88E8);
    M2C_FIELD(temp_r3_2, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x1635;
    M2C_FIELD(temp_r3_2, s16 *, 0xF6) = 0x7D;
    M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3_2, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 0);
    M2C_FIELD(temp_r3_2, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 4);
    M2C_FIELD(temp_r3_2, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 8);
    M2C_FIELD(temp_r3_2, f32 *, 0x1A8) = (f32) lbl_13_rodata_6A0;
    fn_80027AD4(temp_r3_2 + 0x120, temp_r30, 5U, (u32) &arg_sp60, (u32) &arg_sp70, (u32) M2C_FIELD(temp_r3_2, s16 *, 0xF6));
    M2C_FIELD(temp_r3_2, f32 *, 0x1A4) = (f32) M2C_FIELD((&lbl_802A3050 + (M2C_FIELD(temp_r3_2, s16 *, 0xF6) * 0x28)), f32 *, 8);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0xC000);
    fn_800D12C0((s32) temp_r3_2, 0x7D, temp_r3_2 + 0x40, 0, 1);
block_18:
    if (temp_r3_2 == 0) {
        goto block_23;
    }
    arg_sp40 = 0;
    arg_sp44 = -1;
  arg_sp4C = M2C_FIELD(&lbl_13_rodata_56C, s32 *, 4);
     arg_sp48 = M2C_FIELD(&lbl_13_rodata_56C, s32 *, 0);
    arg_sp50 = M2C_FIELD(&lbl_13_rodata_56C, s32 *, 8);
    arg_sp38 = M2C_FIELD(&lbl_13_rodata_578, s32 *, 0);
    arg_sp3C = M2C_FIELD(&lbl_13_rodata_578, u16 *, 4);
    fn_800D335C((u32) &arg_sp18, (u32) &arg_sp40, temp_r3_2, 0x262U, (u32) &arg_sp48, (u32) &arg_sp38, 0U, 1U, lbl_13_rodata_6D0);
    arg_sp10 = arg_sp40;
    arg_sp14 = arg_sp44;
    fn_800D2EF8(&arg_sp10, temp_r3_2 + 0x40);
block_23:
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_13_rodata_6C8;
    M2C_FIELD(arg0, s16 *, 0xC8) = (s16) (M2C_FIELD(arg0, s16 *, 0xC8) + 1);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xC8) < 2) {
        goto block_25;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_25:
    return;
}

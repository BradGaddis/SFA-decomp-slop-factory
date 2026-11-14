#include "types.h"

extern void fn_13_88E8();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern M2C_UNK lbl_13_data_148;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_3DC;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern f32 lbl_13_rodata_728;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_85E4(u8 const *arg0) {
    u8 sp_frame[12] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    u32 *var_r5;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r30_2;
    u32 temp_ret;
    u32 temp_ret_2;

    var_r5 = M2C_FIELD(arg0, u32 **, 0xC0);
    arg_sp10 = M2C_FIELD(&lbl_13_rodata_3DC, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_13_rodata_3DC, u16 *, 4);
    if (var_r5 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(arg0, u32 *, 0xC4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r5 = NULL;
block_4:
    if (var_r5 == NULL) {
        goto block_6;
    }
    if ((s8) M2C_FIELD(var_r5, u8 *, 0x222) == 0) {
        goto block_7;
    }
block_6:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_7:
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xCC) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0xCC) != lbl_13_rodata_6A0) {
        goto block_12;
    }
    temp_r30 = (s8) *(&arg_sp10 + M2C_FIELD(arg0, s32 *, 0xC8)) << 0xC;
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret = fn_8015D660(temp_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D2A4(0x3000U, (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp20, &lbl_80223480);
    fn_8015E8DC(&arg_sp30, &arg_sp20, (s32) &lbl_13_rodata_6E4);
    arg_sp30 += M2C_FIELD(arg0, f32 *, 0x70);
    arg_sp34 += M2C_FIELD(arg0, f32 *, 0x74);
    arg_sp38 += M2C_FIELD(arg0, f32 *, 0x78);
    temp_r30_2 = M2C_FIELD(arg0, u32 *, 0x10);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x190), -1, 0x400);
    temp_r3 = temp_ret_2;
    if (temp_r3 == 0) {
        goto block_10;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(&lbl_13_data_148, s16 *, 4));
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_88E8);
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x1635;
    M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7C;
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x1A8) = (f32) lbl_13_rodata_6A0;
    fn_80027AD4(temp_r3 + 0x120, temp_r30_2, 5U, (u32) &arg_sp30, (u32) &arg_sp20, (u32) M2C_FIELD(temp_r3, s16 *, 0xF6));
    M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) M2C_FIELD((&lbl_802A3050 + (M2C_FIELD(temp_r3, s16 *, 0xF6) * 0x28)), f32 *, 8);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
    fn_800D12C0((s32) temp_r3, 0x7C, temp_r3 + 0x40, 0, 1);
block_10:
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_13_rodata_728;
    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xC8) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) < 6) {
        goto block_12;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_12:
    return;
}

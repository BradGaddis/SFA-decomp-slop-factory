#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern f32 lbl_803870E4;

void fn_800267A4(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    u32 *var_r3;
    u32 *var_r4;
    u32 *var_r4_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;

    __typeof__(fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw2;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 2) {
        goto block_8;
    }
    var_r4 = M2C_FIELD(arg0, u32 **, 0x140);
    if (var_r4 == NULL) {
        goto block_4;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x144)) {
        goto block_19;
    }
    goto block_5;
block_4:
    var_r4 = NULL;
block_5:
    if (var_r4 == NULL) {
        goto block_7;
    }
    fn_8003693C((s32) M2C_FIELD(arg0, u16 *, 0x138), (s32) var_r4, ((s32)0));
block_7:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_8:
    var_r4_2 = NULL;
    if (!(M2C_FIELD(arg0, f32 *, 0x148) > lbl_803870B8)) {
        goto block_12;
    }
    var_r3 = M2C_FIELD(arg0, u32 **, 0x140);
    if (var_r3 == NULL) {
        goto block_20;
    }
    if ((u32) *var_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x144)) {
        goto block_12;
    }
    goto block_13;
block_12:
    var_r3 = NULL;
block_13:
    var_r4_2 = var_r3;
    if (var_r3 == NULL) {
        goto block_20;
    }
    temp_r3 = fn_80025BE4((s32) var_r3, (s32) var_r4_2, ((s32)0));
    if (temp_r3 == 0) {
        goto block_4;
    }
    fn_8015E8A8(&arg_sp20, temp_r3 + 0x40, arg0 + 0xC0);
    ((s32)0);
    __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if ((*( f32 *)(void *)&__m2c_bw1) != lbl_803870C8) {
        goto block_19;
    }
    fn_8015E904(&arg_sp20, &arg_sp20);
    fn_8015E8A8(&arg_sp10, &arg_sp20, arg0 + 0xD0);
    __m2c_bw2 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw2) < lbl_803870E4)) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = arg_sp20;
    M2C_FIELD(arg0, f32 *, 0xD4) = arg_sp24;
    M2C_FIELD(arg0, f32 *, 0xD8) = arg_sp28;
    goto block_19;
block_18:
    fn_8015E8DC(&arg_sp10, &arg_sp10, ((s32)0));
    temp_r3_2 = (unsigned char *) (arg0 + 0xD0);
    fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp10);
    temp_r3_3 = (unsigned char *) (arg0 + 0xD0);
    fn_8015E904(temp_r3_3, temp_r3_3);
block_19:
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) - lbl_80385B08);
    goto block_24;
block_20:
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_803870B8;
    if (var_r4_2 == NULL) {
        goto block_22;
    }
    fn_8003693C((s32) M2C_FIELD(arg0, u16 *, 0x138), (s32) var_r4_2, ((s32)0));
block_22:
    M2C_FIELD(arg0, u32 **, 0x140) = NULL;
block_24:
    temp_ret = fn_8002731C(arg0 + 0xC0, 0U);
    M2C_FIELD(arg0, u32 *, 0x154) = temp_ret;
    if ((s32) M2C_FIELD(arg0, u32 *, 0x154) <= 0) {
        goto block_26;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
block_26:
    fn_800319F0(arg0 + 0x90, arg0 + 0x94, arg0 + 0xD0, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D1C4();
    fn_80020318(arg0 + 0xC0);
    temp_ret_2 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    /* add `extern f32 fn_8015D2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D8DC(temp_ret_3, (s32) (u32) (u64) temp_ret_3, ((s32)0));
    fn_8015D25C(arg0 + 0x40);
    return;
}

#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

void *fn_12_EC9C(void *, s8, s8);                   /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_6E8;
__declspec(section ".data") extern const f32 lbl_12_rodata_6EC;
__declspec(section ".data") extern f32 lbl_12_rodata_6F0;
__declspec(section ".data") extern const f32 lbl_12_rodata_6F4;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

void fn_12_E8CC(u8 *arg0) {
    u8 sp_frame[316] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s16 *)(sp_frame + 0x8))
#define arg_sp1C (*(u16 *)(sp_frame + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x40))
#define arg_sp54 (*(f32 *)(sp_frame + 0x44))
#define arg_sp58 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(s32 *)(sp_frame + 0x60))
#define arg_sp74 (*(s32 *)(sp_frame + 0x64))
#define arg_sp78 (*(s32 *)(sp_frame + 0x68))
#define arg_spD0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(s32 *)(sp_frame + 0xE0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xE4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xE8))
#define arg_sp13C (*(s32 *)(sp_frame + 0x12C))
#define arg_sp140 (*(f32 *)(sp_frame + 0x130))

    s32 var_r4;
    u8 var_r29;
    u8 temp_r5;
    u8 *temp_r3;

    fn_80106FBC(&arg_spD0);
    arg_spF0 *= -1;
    arg_spF4 += 0x8000;
    arg_spF8 *= -1;
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x10E);
    if ((s8) (((((!temp_r5)))))) {
        goto block_4;
    }
    var_r4 = -1;
    if ((s8) temp_r5 != 1) {
        goto block_3;
    }
    var_r4 = 1;
block_3:
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) ((lbl_12_rodata_6E8 * lbl_80385B08 * (f32) var_r4) + (f32) M2C_FIELD(arg0, s32 *, 0x11C));
    arg_spF8 += M2C_FIELD(arg0, s32 *, 0x11C);
block_4:
    M2C_FIELD(arg0, s32 *, 0x90) = arg_spF0;
    M2C_FIELD(arg0, s32 *, 0x94) = arg_spF4;
    M2C_FIELD(arg0, s32 *, 0x98) = arg_spF8;
    *((s32 *) &arg_sp14) = arg_sp13C;
    arg_sp10 = arg_sp140;
    if (fn_800F9BA4((u32) &arg_sp14, (u32) &arg_sp10, 0U, 1U, lbl_12_rodata_6EC, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)) != 0) {
        goto block_6;
    }
    fn_80106DE0((s32) &arg_spD0, arg_sp14, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(arg0, f32 *, 0x80) = arg_spD0;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_spD4;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_spD8;
    goto block_7;
block_6:
    *((s32 *) &arg_sp28) = lbl_12_rodata_6F4;
    arg_sp20 = lbl_12_rodata_6F0;
    arg_sp24 = lbl_12_rodata_6F0;
    fn_80106FBC(&arg_sp50);
    arg_sp18 = (s16) arg_sp70;
    arg_sp18 = (s16) arg_sp74;
    arg_sp1C = (s16) arg_sp78;
    fn_8001295C((s32) &arg_sp2C, (s32) &arg_sp18, 5);
    fn_800131C4(arg0 + 0x80, &arg_sp20, &arg_sp2C);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (arg_sp50 + M2C_FIELD(arg0, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (arg_sp54 + M2C_FIELD(arg0, f32 *, 0x84));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (arg_sp58 + M2C_FIELD(arg0, f32 *, 0x88));
block_7:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10F) == 0) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x110) != 0) {
        goto block_11;
    }
    fn_8010E1E4((u32) (arg0 + 0x120), 0xAU, 1U);
    M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) = (s32) (M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) + 0xA);
block_11:
    M2C_FIELD(arg0, u8 *, 0x110) = 0U;
    M2C_FIELD(arg0, u8 *, 0x10E) = (u8) (M2C_FIELD(arg0, u8 *, 0x10E) + 1);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10E) < 3) {
        goto block_13;
    }
    M2C_FIELD(arg0, u8 *, 0x10E) = 0U;
block_13:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x113) == 0) {
        goto block_16;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_16;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_16:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x111) == 0) {
        goto block_19;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_19;
    }
    M2C_FIELD(arg0, u8 *, 0x111) = 0U;
block_19:
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) > 0) {
        goto block_21;
    }
    M2C_FIELD(arg0, u8 *, 0x111) = 1U;
    M2C_FIELD(arg0, u8 *, 0x113) = 1U;
block_21:
    fn_80106FBC(&arg_spD0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x112) == 0) {
        goto block_25;
    }
    if (arg_sp13C < (s16) M2C_FIELD(arg0, s16 *, 0x114)) {
        goto block_29;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (arg_sp140 != M2C_FIELD(arg0, f32 *, 0x118)) {
        goto block_29;
    }
    M2C_FIELD(arg0, u8 *, 0x111) = 1U;
    M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    goto block_29;
block_25:
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_27;
    }
    M2C_FIELD(arg0, u8 *, 0x111) = 1U;
    M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    goto block_29;
block_27:
    if ((s32) (arg_sp13C - M2C_FIELD(arg0, s16 *, 0x10C)) <= 4) {
        goto block_29;
    }
    M2C_FIELD(arg0, u8 *, 0x111) = 1U;
    M2C_FIELD(arg0, u8 *, 0x113) = 1U;
block_29:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x111) != 0) {
        goto block_36;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_36;
    }
    var_r29 = 0;
loop_32:
    /* add `extern f32 fn_12_EC9C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_12_EC9C(arg0, var_r29, (s8) M2C_FIELD(arg0, u8 *, 0x10E));
    if (temp_r3 == NULL) {
        goto block_34;
    }
    M2C_FIELD(temp_r3, s8 *, 0xFE) = 1;
block_34:
    var_r29 += 1;
    if (var_r29 < 6) {
        goto loop_32;
    }
    M2C_FIELD(arg0, u8 *, 0x10F) = (u8) (M2C_FIELD(arg0, u8 *, 0x10F) + 1);
block_36:
    return;
}

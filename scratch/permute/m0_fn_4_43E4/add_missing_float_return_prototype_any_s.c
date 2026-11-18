#include "types.h"

extern f32 fn_80047A80();                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_4_data_1A8;
__declspec(section ".data") extern M2C_UNK lbl_4_data_22C;
__declspec(section ".data") extern f32 lbl_4_rodata_174;
__declspec(section ".data") extern f32 lbl_4_rodata_178;
__declspec(section ".data") extern f32 lbl_4_rodata_17C;
__declspec(section ".data") extern f32 lbl_4_rodata_184;
__declspec(section ".data") extern const f32 lbl_4_rodata_188;
extern M2C_UNK lbl_8029A8B0;
extern volatile s32 lbl_80385AFC;

void fn_4_43E4(u8 *arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(M2C_UNK *)(sp_frame + 0x34))

    f32 temp_f1;
    s16 var_r3;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_ret;
    u8 temp_r0;
    u8 *temp_r30;
    u8 *temp_r31_2;
    u8 *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, void **, 0x2F4);
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0) != (u32) M2C_FIELD(arg0, u32 *, 0x2F8)) {
        goto block_25;
    }
    temp_r4_2 = M2C_FIELD(temp_r4, void **, 0xF0);
    var_r3 = 0;
    if (temp_r4_2 == NULL) {
        goto block_8;
    }
    temp_r0 = M2C_FIELD(temp_r4_2, u8 *, 4);
    if ((u32) temp_r0 == 7) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 7) {
        goto block_8;
    }
    if ((s32) temp_r0 >= 6) {
        goto block_6;
    }
    goto block_8;
block_6:
    var_r3 = 1;
    goto block_8;
block_7:
    var_r3 = 2;
block_8:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x316) == var_r3) {
        goto block_22;
    }
    M2C_FIELD(arg0, s16 *, 0x316) = var_r3;
    if (var_r3 >= 3) {
        goto block_11;
    }
    if (1 <= var_r3) {
        goto block_12;
    }
block_11:
    M2C_FIELD(arg0, void **, 0x80) = (void *) M2C_FIELD(arg0, void **, 0x2F4);
    goto block_13;
block_12:
    M2C_FIELD(arg0, void **, 0x80) = temp_r4_2;
block_13:
    M2C_FIELD(arg0, s32 *, 0x8C) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), s32 *, 0);
    M2C_FIELD(arg0, u8 **, 0x84) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x80) + 0x80);
    M2C_FIELD(arg0, u8 **, 0x88) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x80) + 0x90);
    fn_800404F8(arg0, (u8 *)&lbl_4_data_1A8 + (var_r3 * 0x2C));
    if ((u8) M2C_FIELD(arg0, u8 *, 0x318) == 0) {
        goto block_21;
    }
    temp_r30 = (u8 *)&lbl_4_data_22C + (var_r3 << 5);
    fn_80040C8C(arg0 + 0x110, temp_r30, 0, ((s32)0));
    fn_80040BC0(arg0 + 0x110, 1);
    if (var_r3 == 2) {
        goto block_19;
    }
    if (var_r3 >= 2) {
        goto block_17;
    }
    if (var_r3 >= 1) {
        goto block_18;
    }
block_17:
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_4_rodata_174;
    goto block_20;
block_18:
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_4_rodata_178;
    goto block_20;
block_19:
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_4_rodata_17C;
block_20:
    fn_80040C8C(arg0 + 0x110, temp_r30, 1, ((s32)0));
    goto block_22;
block_21:
    temp_r6 = var_r3 << 5;
    temp_r30_2 = M2C_FIELD(arg0, s32 *, 0x11C);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x120);
    fn_80040C8C(arg0 + 0x110, (u8 *)&lbl_4_data_22C + temp_r6, 1, temp_r6);
    M2C_FIELD(arg0, s32 *, 0x13C) = temp_r30_2;
    M2C_FIELD(arg0, s32 *, 0x140) = temp_r31;
block_22:
    if (fn_80040EE0(arg0) == 0U) {
        goto block_25;
    }
    M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), f32 *, 0x88);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x318) == 0) {
        goto block_25;
    }
    M2C_FIELD(arg0, f32 *, 0x308) = (f32) M2C_FIELD(arg0, f32 *, 0x2FC);
    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
    M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(arg0, f32 *, 0x304);
    M2C_FIELD(arg0, s16 *, 0x314) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), s32 *, 0x94);
block_25:
    temp_r31_2 = (unsigned char *) (&lbl_8029A8B0 + (M2C_FIELD(arg0, s32 *, 0x78) * 0x98));
    temp_r0_2 = (s32) (lbl_80385AFC * (M2C_FIELD(temp_r31_2, s16 *, 0x5A) * 0x140)) >> 0x10;
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801F6038((s32) (s16) temp_r0_2, (s32) &lbl_8029A8B0);
    if (temp_ret <= 0x20) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x13C) = (s32) (M2C_FIELD(arg0, s32 *, 0x13C) + (s16) temp_r0_2);
block_27:
    temp_r0_3 = (s32) (lbl_80385AFC * (M2C_FIELD(temp_r31_2, s16 *, 0x5C) * 0x140)) >> 0x10;
    if (fn_801F6038((s32) (s16) temp_r0_3, (s32) (u32) (u64) temp_ret) <= 0x20) {
        goto block_35;
    }
    var_r0 = -0x1000;
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) (M2C_FIELD(arg0, s32 *, 0x140) + (s16) temp_r0_3);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x140);
    if (temp_r3 < -0x1000) {
        goto block_30;
    }
    *((s32 *) &var_r0) = temp_r3;
block_30:
    if (0x2000 >= var_r0) {
        goto block_32;
    }
    var_r0_2 = 0x2000;
    goto block_34;
block_32:
    var_r0_2 = -0x1000;
    if (temp_r3 < -0x1000) {
        goto block_34;
    }
    *((s32 *) &var_r0_2) = temp_r3;
block_34:
    M2C_FIELD(arg0, s32 *, 0x140) = var_r0_2;
block_35:
    M2C_FIELD(arg0, s32 *, 0x2B8) = 0;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x316) != 1) {
        goto block_38;
    }
    if (!(fn_80047A80(M2C_FIELD(arg0, void **, 0x80)) > lbl_4_rodata_184)) {
        goto block_38;
    }
    M2C_FIELD(arg0, s32 *, 0x2B8) = 1;
block_38:
    fn_80040BC0(arg0 + 0x110, 1);
    arg_sp18 = 0;
    arg_sp18 = M2C_FIELD(arg0, s16 *, 0x314);
    arg_sp1C = 0;
    fn_8001295C((s32) &arg_sp54, (s32) &arg_sp18, 4);
    fn_800131C4(&arg_sp48, arg0 + 0x110, &arg_sp54);
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x11C) + arg_sp18;
    arg_sp34 = M2C_FIELD(arg0, s32 *, 0x120);
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_8003C754(&arg_sp3C, &arg_sp30);
    temp_r3_2 = arg0 + 0x308;
    fn_80040898((u32) temp_r3_2, (u32) temp_r3_2, (u32) (arg0 + 0x2FC), (u32) (arg0 + 0x17C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    arg_sp28 = 0;
    arg_sp20 = -arg_sp34;
    arg_sp24 = arg_sp30;
    fn_8003FC40((u32) &arg_sp20, (u32) &arg_sp20, (u32) (arg0 + 0x2B8));
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (arg_sp3C + (M2C_FIELD(arg0, f32 *, 0x308) + arg_sp48));
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (arg_sp40 + (M2C_FIELD(arg0, f32 *, 0x30C) + arg_sp4C));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x310);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (arg_sp44 + (temp_f1 + arg_sp50));
    M2C_FIELD(arg0, s32 *, 0x50) = arg_sp20;
    M2C_FIELD(arg0, s32 *, 0x54) = arg_sp24;
    M2C_FIELD(arg0, s32 *, 0x58) = arg_sp28;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x316) != 0) {
        goto block_40;
    }
    arg_sp10 = 0;
    arg_sp10 = 0;
    arg_sp14 = lbl_4_rodata_188;
    fn_80040028((u32) arg0, (u32) &arg_sp10, temp_f1, arg_sp44, ((s32)0), ((s32)0), ((s32)0));
    goto block_41;
block_40:
    fn_80040028((u32) arg0, 0U, temp_f1, arg_sp44, ((s32)0), ((s32)0), ((s32)0));
block_41:
    M2C_FIELD(arg0, u8 *, 0x318) = 0U;
    return;
}

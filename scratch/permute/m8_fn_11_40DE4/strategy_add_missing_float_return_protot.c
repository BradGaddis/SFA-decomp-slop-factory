#include "types.h"

extern f32 fn_11_35898();             /* extern */
extern M2C_UNK fn_11_35DFC();                    /* extern */
extern f32 fn_11_38D38();                      /* extern */
extern s32 fn_11_3A0F0();                     /* extern */
extern M2C_UNK fn_11_3D478(); /* extern */
extern M2C_UNK fn_11_415E8(); /* extern */
extern s32 fn_11_416B8();                     /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_1658;
extern M2C_UNK lbl_802A2B50;
extern u32 lbl_80385AFC;
extern const f32 lbl_80385B08;
extern f32 lbl_80385D94;

    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
void fn_11_40DE4(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u32 saved_reg_r31;
    u8 sp_frame[100] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r3_2;
    s16 temp_r4;
    s32 var_r31;
    u8 *temp_r31;
    u8 *temp_r3;

    var_r31 = saved_reg_r31;
    M2C_FIELD(arg0, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x94), M2C_FIELD(arg0, s32 *, 0x19C), (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1);
    fn_11_3D478(M2C_FIELD(arg0, s16 *, 0x102), arg0 + 0x170, 0, 0, M2C_FIELD(arg0, f32 *, 0x198));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x1B2) != 1) {
        goto block_2;
    }
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x194) = fn_11_35898(M2C_FIELD(arg0, s16 *, 0x1AC), arg0 + 0x80, M2C_FIELD(arg0, f32 *, 0x194), M2C_FIELD(arg0, f32 *, 0x198));
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f31;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x1B8));
    goto block_5;
block_2:
    var_r31 = 0;
    arg_sp50 = M2C_FIELD(arg0, f32 *, 0x1C0) - M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp54 = M2C_FIELD(arg0, f32 *, 0x1C4) - M2C_FIELD(arg0, f32 *, 0x84);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1C8);
    temp_f1 = temp_f2 - M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp54 = lbl_11_rodata_1658;
    arg_sp58 = temp_f1;
    __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2, ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw1) < (M2C_FIELD(arg0, f32 *, 0x198) * lbl_80385B08))) {
        goto block_4;
    }
    var_r31 = 1;
    goto block_5;
block_4:
    fn_8015E904(&arg_sp50, &arg_sp50);
    fn_8015E8DC(&arg_sp50, &arg_sp50, ((s32)0));
    temp_r3 = arg0 + 0x80;
    fn_8015E874(temp_r3, temp_r3, &arg_sp50);
block_5:
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) -((M2C_FIELD(arg0, f32 *, 0x190) * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x1B8));
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    __m2c_bw2 = (fn_80066520((u32) &arg_sp40, (u32) &arg_sp60, 0U, 0x7FFU, lbl_80385B08));
    if (lbl_80385D94 == (*( f32 *)(void *)&__m2c_bw2)) {
        goto block_7;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = arg_sp74;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_sp78;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_sp7C;
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) lbl_11_rodata_1658;
    arg_sp20 = arg_sp68;
    arg_sp24 = arg_sp6C;
    arg_sp28 = arg_sp70;
    fn_11_415E8(&arg_sp30, arg0 + 0x90, &arg_sp20, arg_sp6C, arg_sp68);
    M2C_FIELD(arg0, s32 *, 0x98) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x98), arg_sp38, (s32) (lbl_80385AFC << 8) / 256);
    M2C_FIELD(arg0, s32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x90), arg_sp30, (s32) (lbl_80385AFC << 8) / 256);
block_7:
    if (var_r31 != 1) {
        goto block_20;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x1B2) == 1) {
        goto block_20;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1C0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1C4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1_2;
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x1AE);
    if (temp_r4 == 0) {
        goto block_17;
    }
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x1B0);
    if (temp_r3_2 == temp_r4) {
        goto block_17;
    }
    M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) (temp_r3_2 + 1);
    temp_r31 = M2C_FIELD(arg0, void **, 0x108);
    fn_11_35DFC(&arg_sp10, M2C_FIELD(arg0, s16 *, 0x1B0));
    M2C_FIELD(arg0, f32 *, 0x1C0) = arg_sp10;
    M2C_FIELD(arg0, f32 *, 0x1C4) = arg_sp14;
    M2C_FIELD(arg0, f32 *, 0x1C8) = arg_sp18;
    M2C_FIELD(arg0, s32 *, 0x19C) = fn_11_3A0F0(&arg_sp10, arg0 + 0x80);
    var_f1 = M2C_FIELD(temp_r31, f32 *, 4);
    if (lbl_11_rodata_1658 != var_f1) {
        goto block_13;
    }
    /* add `extern f32 fn_11_38D38(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x104), 5);
block_13:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x1B2) != 1) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) lbl_11_rodata_1658;
    M2C_FIELD(arg0, f32 *, 0x198) = var_f1;
    goto block_16;
block_15:
    M2C_FIELD(arg0, f32 *, 0x198) = var_f1;
block_16:
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    return;
block_17:
    if (M2C_FIELD(arg0, s16 *, 0x10E) == 0) {
        goto block_19;
    }
    M2C_FIELD(arg0, s16 *, 0x10C) = 0;
    M2C_FIELD(arg0, void **, 0x108) = (void *) (M2C_FIELD(arg0, s32 *, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
    return;
block_19:
    M2C_FIELD(arg0, void **, 0x108) = NULL;
block_20:
    return;
}

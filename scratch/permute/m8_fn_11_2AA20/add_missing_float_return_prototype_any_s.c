#include "types.h"
extern f64 lbl_11_rodata_1288[3];
extern u32 lbl_11_rodata_12A4;
extern u32 lbl_11_rodata_12A8;
extern u32 lbl_11_rodata_12AC;
extern u32 lbl_11_rodata_12B4;
extern u32 lbl_11_rodata_12C0;
extern u32 lbl_11_rodata_12D0;
extern u32 lbl_11_rodata_12E0;
extern u32 lbl_11_rodata_12E4;
extern u32 lbl_11_rodata_12E8;
extern u32 lbl_11_rodata_12EC;
extern u32 lbl_11_rodata_12F0;
extern u32 lbl_11_rodata_12F4;
extern u32 lbl_11_rodata_1300;
extern f64 lbl_11_rodata_1308;
extern f64 lbl_802B2900[16];
extern u32 lbl_80385AFC;
extern u32 lbl_80385B08;
extern u32 lbl_80386170;

extern M2C_UNK fn_11_3607C(); /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern M2C_UNK fn_11_41E04();        /* extern */

void fn_11_2AA20(u8 *arg0) {
    f32 __m2c_bw1;
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(u32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(u32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(M2C_UNK *)(sp_frame + 0x68))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r23;
    s32 var_r24;
    u32 *temp_ret;
    u32 *temp_ret_2;
    u32 *var_r3;
    u32 var_r9;
    u8 var_r4;
    u8 var_r4_2;
    u8 **temp_r23_2;
    u8 *var_r26;
    u8 *var_r27;

    /* add `extern f32 fn_11_3D610(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r23 = fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x128));
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_2;
    }
    fn_800FE83C(0, temp_r23);
block_2:
    if (temp_r23 == 1) {
        goto block_4;
    }
    if (temp_r23 != 3) {
        goto block_5;
    }
block_4:
    fn_11_41E04(&arg_sp50, M2C_FIELD(arg0, s32 *, 0xC0), arg0 + 0x40);
    fn_8010A61C((s32) &arg_sp50, (s32) arg0);
block_5:
    fn_8001FDE0(arg0);
    arg_sp60 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f0 = (*( f32 *)(u8 *)&(lbl_11_rodata_12A8));
    arg_sp64 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp68 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0xD4) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0xD8) = temp_f0;
    fn_80024194((u32) arg0, (u32) &arg_sp40, temp_f1, temp_f2);
    M2C_FIELD(arg0, f32 *, 0x80) = arg_sp60;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_sp64;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_sp68;
    M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C0) + ((s32) (lbl_80385AFC << 8) / 256));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((*( f32 *)(u8 *)&(lbl_80385B08)) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1C0))) + M2C_FIELD(arg0, f32 *, 0x84));
    fn_80067828(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88), (*( f32 *)(u8 *)&(lbl_11_rodata_12E0)));
    temp_f30 = (*( f32 *)(u8 *)&(lbl_11_rodata_12A8));
    var_r27 = arg0;
    temp_f31 = (*( f32 *)(u8 *)&(lbl_11_rodata_12EC));
    var_r26 = arg0;
    var_r24 = 0;
loop_6:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EA1C(&arg_sp60, var_r27 + 0x1D4);
    fn_8015EA1C(&arg_sp30, var_r27 + 0x1E0);
    fn_8015E8A8(&arg_sp30, &arg_sp30, &arg_sp60);
    fn_8015E904(&arg_sp30, &arg_sp30);
    __m2c_bw1 = (fn_80061F84((u32) &arg_sp60, (u32) &arg_sp30, (u32) &arg_sp88, 0U, 0x20U, (*( f32 *)(u8 *)&(lbl_11_rodata_12E4)), (*( f32 *)(u8 *)&(lbl_11_rodata_12E8))));
    var_f1 = (*( f32 *)(u8 *)&__m2c_bw1);
    var_r4 = 1 << var_r24;
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & ~var_r4);
    if (var_f1 < temp_f30) {
        goto block_8;
    }
    var_r3 = &lbl_11_rodata_12E8;
    if (!(var_f1 >= (*( f32 *)(u8 *)&(lbl_11_rodata_12E8)))) {
        goto block_9;
    }
block_8:
    var_r3 = &lbl_11_rodata_12A8;
    var_f1 = (*( f32 *)(u8 *)&(lbl_11_rodata_12A8));
    goto block_10;
block_9:
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | var_r4);
block_10:
    M2C_FIELD(var_r26, f32 *, 0x254) = (f32) (temp_f31 - var_f1);
    M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) - (*( f32 *)(u8 *)&(lbl_80385B08)));
    if (!(M2C_FIELD(var_r26, f32 *, 0x264) < temp_f30)) {
        goto block_24;
    }
    fn_800D335C((u32) &arg_sp20, (u32) &lbl_80386170, (u32) arg0, 0x2A0U, 0U, 0U, 0U, 1U, (*( f32 *)(u8 *)&(lbl_11_rodata_12B4)));
    var_r4 = 0;
    var_r3 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
    if (var_r3 == 0) {
        goto block_14;
    }
    var_r3 = (u32 *) *var_r3;
    if ((u32)(var_r3) != (u32) M2C_FIELD(&lbl_80386170, u32 *, 4)) {
        goto block_14;
    }
    var_r4 = 1;
block_14:
    if (var_r4 == 0) {
        goto block_24;
    }
    arg_sp18 = M2C_FIELD(&lbl_80386170, u32 *, 0);
    arg_sp1C = M2C_FIELD(&lbl_80386170, u32 *, 4);
    fn_800D214C(&arg_sp18, 0);
    arg_sp10 = M2C_FIELD(&lbl_80386170, u32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_80386170, u32 *, 4);
    fn_800D2EF8(&arg_sp10, (s32) (arg0 + 0x40));
    var_r4_2 = 0;
    arg_sp70 = M2C_FIELD(lbl_11_rodata_1288, s32 *, 0);
    var_r9 = M2C_FIELD(&lbl_80386170, u32 *, 0);
    arg_sp74 = M2C_FIELD(lbl_11_rodata_1288, s32 *, 4);
    arg_sp78 = M2C_FIELD(lbl_11_rodata_1288, s32 *, 8);
    arg_sp7C = M2C_FIELD(lbl_11_rodata_1288, s32 *, 0xC);
    arg_sp80 = M2C_FIELD(lbl_11_rodata_1288, s32 *, 0x10);
    arg_sp84 = M2C_FIELD(lbl_11_rodata_1288, s32 *, 0x14);
    arg_sp70 = M2C_FIELD(var_r27, s32 *, 0x1D4);
    arg_sp74 = M2C_FIELD(var_r27, s32 *, 0x1D8);
    arg_sp78 = M2C_FIELD(var_r27, s32 *, 0x1DC);
    arg_sp7C = M2C_FIELD(var_r27, s32 *, 0x1E0);
    arg_sp80 = M2C_FIELD(var_r27, s32 *, 0x1E4);
    arg_sp84 = M2C_FIELD(var_r27, s32 *, 0x1E8);
    if (var_r9 == 0) {
        goto block_18;
    }
    if ((u32) *(u32 *)var_r9 != (u32) M2C_FIELD(&lbl_80386170, u32 *, 4)) {
        goto block_18;
    }
    var_r4_2 = 1;
block_18:
    if (var_r4_2 == 0) {
        goto block_20;
    }
    goto block_21;
block_20:
    var_r9 = 0;
block_21:
    temp_r23_2 = M2C_FIELD(var_r9, u8 ***, 0x1D8);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x274) == 0U) {
        goto block_23;
    }
    M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) + ((*( f32 *)(u8 *)&(lbl_11_rodata_12C0)) + (((*( f32 *)(u8 *)&(lbl_11_rodata_12F0)) * (f32) fn_801F9500()) / (*( f32 *)(u8 *)&(lbl_11_rodata_12F4)))));
    temp_f29 = (*( f32 *)(u8 *)&(lbl_11_rodata_12A8)) + (((*( f32 *)(u8 *)&(lbl_11_rodata_12B4)) * (f32) fn_801F9500()) / (*( f32 *)(u8 *)&(lbl_11_rodata_12F4)));
    fn_800EFBD0(temp_r23_2, 2, (s32) &lbl_11_rodata_12C0, (s32) &lbl_11_rodata_12A8);
    fn_800EF1A0((u32) temp_r23_2, 2U, (u32) &arg_sp70, 4U, 1U, (*( f32 *)(u8 *)&(lbl_11_rodata_12AC)));
    fn_800EF830((u32) temp_r23_2, (*( f32 *)(u8 *)&(lbl_11_rodata_12C0)), (*( f32 *)(u8 *)&(lbl_11_rodata_1300)));
    temp_ret = M2C_FIELD(*temp_r23_2, u32 *(*)(u8 **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r23_2, 0x80, 0xA0, 0xFF, 0xFF);
    var_r3 = temp_ret;
    var_r4 = (u8) (u32) (u64) temp_ret;
    goto block_24;
block_23:
    temp_f3 = (*( f32 *)(u8 *)&(lbl_11_rodata_12C0));
    M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) + (temp_f3 + ((temp_f3 * (f32) fn_801F9500()) / (*( f32 *)(u8 *)&(lbl_11_rodata_12F4)))));
    temp_f29_2 = (*( f32 *)(u8 *)&(lbl_11_rodata_12A8)) + (((*( f32 *)(u8 *)&(lbl_11_rodata_12B4)) * (f32) fn_801F9500()) / (*( f32 *)(u8 *)&(lbl_11_rodata_12F4)));
    fn_800EFBD0(temp_r23_2, 2, (s32) &lbl_11_rodata_12A4, (s32) &lbl_11_rodata_12A8);
    fn_800EF1A0((u32) temp_r23_2, 2U, (u32) &arg_sp70, 4U, 1U, (*( f32 *)(u8 *)&(lbl_11_rodata_12AC)));
    fn_800EF830((u32) temp_r23_2, (*( f32 *)(u8 *)&(lbl_11_rodata_12C0)), (*( f32 *)(u8 *)&(lbl_11_rodata_12D0)));
    temp_ret_2 = M2C_FIELD(*temp_r23_2, u32 *(*)(u8 **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r23_2, 0x80, 0xA0, 0xFF, 0xFF);
    var_r3 = temp_ret_2;
    var_r4 = (u8) (u32) (u64) temp_ret_2;
block_24:
    var_r24 += 1;
    var_r26 += 4;
    var_r27 += 0x18;
    if (var_r24 < 4) {
        goto loop_6;
    }
    fn_80067728((u32) var_r3, (u32) var_r4);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_27;
    }
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    return;
block_27:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x128)) >= 0) {
        goto block_29;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    return;
block_29:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1308)) {
        goto block_31;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
block_31:
    return;
}

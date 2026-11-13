#include "types.h"

extern M2C_UNK fn_11_3607C(); /* extern */
extern M2C_UNK fn_11_38D38();                  /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern f32 fn_11_418AC();          /* extern */
extern u8 fn_11_41D64(); /* extern */
extern M2C_UNK fn_11_41E04();        /* extern */
extern M2C_UNK fn_11_420F8();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1110;
__declspec(section ".data") extern const f32 lbl_11_rodata_112C;
__declspec(section ".data") extern const f32 lbl_11_rodata_1134;
__declspec(section ".data") extern f32 lbl_11_rodata_1138;
__declspec(section ".data") extern const f32 lbl_11_rodata_1140;
__declspec(section ".data") extern const f32 lbl_11_rodata_1178;
__declspec(section ".data") extern f32 lbl_11_rodata_117C;
__declspec(section ".data") extern f32 lbl_11_rodata_1180;
__declspec(section ".data") extern f32 lbl_11_rodata_1184;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_245F0(u8 *arg0) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp88 (*(M2C_UNK *)(sp_frame + 0x68))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x74))
#define arg_spB4 (*(M2C_UNK *)(sp_frame + 0x94))
#define arg_spBC (*(M2C_UNK *)(sp_frame + 0x9C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f5;
    s32 temp_cr0_eq;
    s32 temp_r30;
    u16 temp_r0;
    u16 temp_r3;
    u16 temp_r3_3;
    u32 temp_r3_2;
    u32 temp_r5;
    u32 temp_ret_2;
    u8 temp_ret;

    f32 __m2c_bw1;
    temp_r30 = fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x128));
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_2;
    }
    fn_800FE83C(0, temp_r30, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_2:
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFDFF);
    if (temp_r30 == 1) {
        goto block_4;
    }
    if (temp_r30 != 3) {
        goto block_5;
    }
block_4:
    fn_11_41E04(&arg_sp70, M2C_FIELD(arg0, s32 *, 0xC0), arg0 + 0x40);
    fn_8010A61C((s32) &arg_sp70, (s32) arg0, M2C_ERROR(/* Read from unset register $r5 */));
block_5:
    fn_8001FDE0(arg0);
    temp_r0 = M2C_FIELD(arg0, u16 *, 0x158);
    if (temp_r0 == 0) {
        goto block_12;
    }
    if (temp_r0 != 0x53) {
        goto block_12;
    }
  /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
  arg_sp68 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x94));
     arg_sp60 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x94));
    fn_8015E8DC(&arg_sp60, &arg_sp60, M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp64 = lbl_11_rodata_1138;
    fn_8015E874(arg0 + 0x134, arg0 + 0x80, &arg_sp60);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1DC);
    if (!(temp_f2 > lbl_11_rodata_1134)) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) (temp_f2 - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1DC) < lbl_11_rodata_1134)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_1134;
    goto block_12;
block_10:
    if (fn_80025494((u32) (arg0 + 0x130), lbl_11_rodata_1134) <= 0) {
        goto block_12;
    }
    fn_80026310((u32) arg0, 5U, (u32) (arg0 + 0x80), 0x53U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_1138;
block_12:
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x12E);
    if (!(temp_r3 & 0x40)) {
        goto block_15;
    }
    if (!(temp_r3 & 0x1000)) {
        goto block_15;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x33U, (u32) (arg0 + 0x1CC), 0U, 0U, 1U, lbl_11_rodata_117C);
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFEFFF);
block_15:
    if (M2C_FIELD(arg0, u16 *, 0x12E) & 4) {
        goto block_17;
    }
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A4) - (lbl_11_rodata_1180 * lbl_80385B08 * lbl_80385B08));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x1A4));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x1A0));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x1A8));
block_17:
    fn_11_420F8(arg0 + 0xD0, &lbl_11_rodata_112C, lbl_11_rodata_112C);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2_2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_1134;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_1134;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_1134;
    fn_80024194((u32) arg0, (u32) &arg_sp50, temp_f1, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
    fn_11_420F8(&arg_sp50, &lbl_11_rodata_112C, lbl_11_rodata_112C);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp50);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp58);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp40 = temp_f1_2;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp44 = temp_f5;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp48 = temp_f2_3;
    arg_sp44 = temp_f5 + (lbl_11_rodata_112C + M2C_FIELD(arg0, f32 *, 0x1D8));
    fn_80067828(temp_f1_2, temp_f2_3, lbl_11_rodata_1140);
    __m2c_bw1 = (fn_80065284((u32) &arg_sp40, (u32) &arg_spB4, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x1D8)));
    temp_cr0_eq = (*( f32 *)(void *)&__m2c_bw1) == lbl_11_rodata_1134;
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFF7F);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_cr0_eq == 0) {
        goto block_19;
    }
    fn_8015E8DC(&arg_sp40, &arg_spBC, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x80);
block_19:
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFBFF);
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_1110, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_1110, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_1110, s32 *, 8);
    temp_ret = fn_11_41D64(arg0 + 0x80, &arg_sp20, arg0 + 0x40, M2C_FIELD(&lbl_11_rodata_1110, s32 *, 4), M2C_FIELD(&lbl_11_rodata_1110, s32 *, 0), &lbl_11_rodata_1110);
    temp_f1_3 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret != 0) {
        goto block_21;
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x400);
block_21:
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x1E0);
    if (temp_r5 == 0) {
        goto block_28;
    }
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x20C);
    if (temp_r3_2 == 0U) {
        goto block_24;
    }
    fn_800940CC(temp_r3_2 + 0x38, (u32) (arg0 + 0x1E4), temp_r5, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    goto block_25;
block_24:
    fn_800940CC((u32) (arg0 + 0x214), (u32) (arg0 + 0x1E4), temp_r5, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
block_25:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x104) != 0xDU) {
        goto block_27;
    }
    fn_80094654(lbl_11_rodata_1178, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    goto block_28;
block_27:
    fn_80094654(lbl_11_rodata_1138, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
block_28:
    arg_sp2C = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp30 = temp_f1_4;
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp34 = temp_f1_5;
    arg_sp30 = temp_f1_4 + lbl_11_rodata_1138;
    temp_ret_2 = fn_80066520((u32) &arg_sp2C, (u32) &arg_sp80, 0U, 0x20U, temp_f1_5);
    fn_80067728(temp_ret_2, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8008DFAC((s32) M2C_FIELD(arg0, s16 *, 0x12C), (s32) &arg_sp94, (s32) &arg_sp88, (s32) &arg_sp18, 0);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x84) - (*( f32 *)(void *)&(temp_ret_2));
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFF7FF);
    if (!(temp_f31 < lbl_11_rodata_1134)) {
        goto block_30;
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x800);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - temp_f31);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_11_rodata_1134;
block_30:
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x100) & 7) != (u32) (fn_801272A4() & 7)) {
        goto block_32;
    }
    fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 3);
    M2C_FIELD(arg0, f32 *, 0x1BC) = fn_11_418AC(arg0 + 0x80, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x1C0), M2C_FIELD(arg0, s32 *, 0x1C4));
block_32:
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x1B0));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + M2C_FIELD(arg0, s32 *, 0x1B4));
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + M2C_FIELD(arg0, s32 *, 0x1B8));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f31 == lbl_11_rodata_1134) {
        goto block_35;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 0x80)) {
        goto block_40;
    }
block_35:
    temp_r3_3 = M2C_FIELD(arg0, u16 *, 0x12E);
    if (temp_r3_3 & 4) {
        goto block_40;
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (temp_r3_3 | 4);
    if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 0x40)) {
        goto block_38;
    }
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 1);
    goto block_39;
block_38:
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
block_39:
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
block_40:
    if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 4)) {
        goto block_46;
    }
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_11_rodata_1134;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_11_rodata_1134;
    M2C_FIELD(arg0, s32 *, 0x1B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_42:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x128)) >= 0) {
        goto block_44;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_44:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1184)) {
        goto block_46;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_46:
    return;
}

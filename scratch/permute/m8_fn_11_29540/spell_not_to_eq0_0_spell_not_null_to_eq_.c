#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern f32 fn_11_418AC(); /* extern */
extern M2C_UNK fn_11_420F8();             /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1224;
__declspec(section ".data") extern f32 lbl_11_rodata_1228;
__declspec(section ".data") extern f32 lbl_11_rodata_1230;
__declspec(section ".data") extern f32 lbl_11_rodata_1234;
__declspec(section ".data") extern f32 lbl_11_rodata_1238;
__declspec(section ".data") extern f32 lbl_11_rodata_123C;
__declspec(section ".data") extern f32 lbl_11_rodata_1248;
__declspec(section ".data") extern f32 lbl_11_rodata_124C;
__declspec(section ".data") extern f32 lbl_11_rodata_1268;
__declspec(section ".data") extern f32 lbl_11_rodata_127C;
__declspec(section ".data") extern f32 lbl_11_rodata_1280;
__declspec(section ".data") extern f32 lbl_11_rodata_1284;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_29540(u8 *arg0) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x74))
#define arg_sp9C (*(M2C_UNK *)(sp_frame + 0x7C))
#define arg_spA8 (*(M2C_UNK *)(sp_frame + 0x88))
#define arg_spC8 (*(M2C_UNK *)(sp_frame + 0xA8))
#define arg_spD0 (*(M2C_UNK *)(sp_frame + 0xB0))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_cr0_eq;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u8 var_r0;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    __typeof__(fn_80066520((u32) &arg_sp30, (u32) &arg_sp60, 0U, 0x20U, temp_f1_3)) __m2c_bw3;
    __typeof__(fn_80066520((u32) &arg_sp18, (u32) &arg_sp94, 0U, 0x20U, temp_f1_5)) __m2c_bw4;
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_2;
    }
    fn_800FE83C(0, fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x11C)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_2:
    fn_8001FDE0(arg0);
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x158);
    if ((temp_r5 == 0)) {
        goto block_7;
    }
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x184);
    if (temp_r3 == 0U) {
        goto block_5;
    }
    fn_800940CC(temp_r3 + 0x38, (u32) (arg0 + 0x15C), temp_r5, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    goto block_6;
block_5:
    fn_800940CC((u32) (arg0 + 0x200), (u32) (arg0 + 0x15C), temp_r5, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
block_6:
    fn_80094654(lbl_11_rodata_1228, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
block_7:
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x100) & 7) != (u32) (fn_801272A4() & 7)) {
        goto block_9;
    }
    M2C_FIELD(arg0, f32 *, 0x14C) = fn_11_418AC(arg0 + 0x80, arg0 + 0x90, 0x10000, 0x10000, lbl_11_rodata_1248 + fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x11C), 4));
block_9:
    if ((u16) M2C_FIELD(arg0, u16 *, 0x1B4) == 0) {
        goto block_11;
    }
    M2C_FIELD(arg0, f32 *, 0x190) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) (lbl_11_rodata_127C + M2C_FIELD(arg0, f32 *, 0x84));
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    fn_80025494((u32) (arg0 + 0x18C), lbl_11_rodata_127C);
block_11:
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - (lbl_11_rodata_1280 * lbl_80385B08 * lbl_80385B08));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x144));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x140));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x148));
    __m2c_bw1 = (fn_80067828(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88), lbl_11_rodata_1248));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (M2C_FIELD(arg0, u16 *, 0x122) & 0x400) {
        goto block_13;
    }
    fn_11_420F8(arg0 + 0xD0, &lbl_11_rodata_124C, lbl_11_rodata_124C);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    var_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (var_f1 + M2C_FIELD(arg0, f32 *, 0xD8));
block_13:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_123C;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_123C;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_123C;
    fn_80024194((u32) arg0, (u32) &arg_sp50, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    if (M2C_FIELD(arg0, u16 *, 0x122) & 0x400) {
        goto block_15;
    }
    fn_11_420F8(&arg_sp50, &lbl_11_rodata_124C, lbl_11_rodata_124C);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp50);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp58);
block_15:
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp44 = temp_f1;
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp44 = temp_f1 + lbl_11_rodata_1268;
    __m2c_bw2 = (fn_80065284((u32) &arg_sp40, (u32) &arg_spC8, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x12C)));
    temp_cr0_eq = (*( f32 *)(void *)&__m2c_bw2) == lbl_11_rodata_123C;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFFF7F);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_cr0_eq == NULL) {
        goto block_17;
    }
    fn_8015E8DC(&arg_sp40, &arg_spD0, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x80);
block_17:
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp34 = temp_f1_2;
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp38 = temp_f1_3;
    arg_sp34 = temp_f1_2 + lbl_11_rodata_1268;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFFBFF);
    __m2c_bw3 = (fn_80066520((u32) &arg_sp30, (u32) &arg_sp60, 0U, 0x20U, temp_f1_3));
    if ((arg_sp34 - (*( f32 *)(void *)&__m2c_bw3)) > lbl_11_rodata_1234) {
        goto block_19;
    }
    if (!(arg_sp6C < lbl_11_rodata_124C)) {
        goto block_20;
    }
block_19:
    var_r0 = 0;
    goto block_21;
block_20:
    var_r0 = 1;
block_21:
    if (var_r0) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x140));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x400);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) lbl_11_rodata_123C;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_11_rodata_123C;
block_23:
    arg_sp18 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp1C = temp_f1_4;
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp20 = temp_f1_5;
    arg_sp1C = temp_f1_4 + lbl_11_rodata_1228;
    __m2c_bw4 = (fn_80066520((u32) &arg_sp18, (u32) &arg_sp94, 0U, 0x20U, temp_f1_5));
    temp_f31 = (*( f32 *)(void *)&__m2c_bw4);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    temp_r4 = (u32) (u64) fn_8008DFAC((s32) M2C_FIELD(arg0, s16 *, 0x120), (s32) &arg_spA8, (s32) &arg_sp9C, (s32) &arg_sp10, 0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x84) - temp_f31;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFF7FF);
    if (!(temp_f2 < lbl_11_rodata_123C)) {
        goto block_25;
    }
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x800);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - temp_f2);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_11_rodata_123C;
block_25:
    fn_80067728((u32) &lbl_11_rodata_123C, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFFDFF);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_41;
    }
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_11_rodata_123C;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) lbl_11_rodata_123C;
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x122);
    if (temp_r3_2 & 0x2000) {
        goto block_36;
    }
    if (!(temp_r3_2 & 0x1000)) {
        goto block_30;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x158) == 0) {
        goto block_35;
    }
    fn_80094B80((s32) (arg0 + 0x15C), 7, (s32) &lbl_11_rodata_1224, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    goto block_35;
block_30:
    if (!(((f32) fn_80015AB8(3) / lbl_11_rodata_1238) < lbl_11_rodata_124C)) {
        goto block_33;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x158) == 0) {
        goto block_35;
    }
    fn_80094B80((s32) (arg0 + 0x15C), 6, (s32) &lbl_11_rodata_1224, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    goto block_35;
block_33:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x158) == 0) {
        goto block_35;
    }
    fn_80094B80((s32) (arg0 + 0x15C), 8, (s32) &lbl_11_rodata_1224, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
block_35:
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x2000);
    return;
block_36:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x17C) != 1) {
        goto block_45;
    }
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x128);
    if (!(temp_f2_2 > lbl_11_rodata_123C)) {
        goto block_40;
    }
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) -((lbl_11_rodata_1230 * lbl_80385B08) - temp_f2_2);
    if (!(M2C_FIELD(arg0, f32 *, 0x128) < lbl_11_rodata_123C)) {
        goto block_45;
    }
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_123C;
    return;
block_40:
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_41:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x11C)) >= 0) {
        goto block_43;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_43:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1284)) {
        goto block_45;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_45:
    return;
}

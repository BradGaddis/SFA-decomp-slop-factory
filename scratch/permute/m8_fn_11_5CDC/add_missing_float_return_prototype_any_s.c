#include "types.h"

extern f32 fn_80020650();                       /* extern */
extern M2C_UNK memset();          /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_708;
__declspec(section ".data") extern f32 lbl_11_rodata_70C;
__declspec(section ".data") extern f32 lbl_11_rodata_710;
__declspec(section ".data") extern f32 lbl_11_rodata_714;
__declspec(section ".data") extern f32 lbl_11_rodata_718;
__declspec(section ".data") extern f32 lbl_11_rodata_71C;
__declspec(section ".data") extern f32 lbl_11_rodata_754;
__declspec(section ".data") extern f32 lbl_11_rodata_75C;
__declspec(section ".data") extern f32 lbl_11_rodata_760;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_11_5CDC(u8 *arg0, s32 arg2, s32 arg3) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp18 (*(f32 *)(sp_frame - 0x18))
#define arg_sp1C (*(f32 *)(sp_frame - 0x14))
#define arg_sp20 (*(f32 *)(sp_frame - 0x10))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp40 (*(u32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp4C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp5C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp60 (*(u8 *)(sp_frame + 0x30))
#define arg_sp64 (*(void* *)(sp_frame + 0x34))
#define arg_sp68 (*(f32 *)(sp_frame + 0x38))
#define arg_sp6C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x40))
#define arg_sp74 (*(f32 *)(sp_frame + 0x44))
#define arg_sp84 (*(u8 *)(sp_frame + 0x54))
#define arg_sp88 (*(s32 *)(sp_frame + 0x58))
#define arg_sp8C (*(u16 *)(sp_frame + 0x5C))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x60))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_2;

    f32 __m2c_bw1;
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(arg0, f32 *, 0x10C) - lbl_80385B08);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x110) <= 0) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0x114) = fn_800317AC(0x2F8, (s32) &lbl_11_rodata_754, arg2, arg3);
block_2:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) -((lbl_11_rodata_75C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x104));
    fn_8015E8DC(&arg_sp30, arg0 + 0x100, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp30);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp34);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1 + arg_sp38);
    __m2c_bw1 = (fn_80066520((u32) (arg0 + 0x80), (u32) &arg_sp90, (u32) arg0, 0x20U, temp_f1));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1) + lbl_11_rodata_71C;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_2 != M2C_FIELD(arg0, f32 *, 0x84)) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1_2;
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_11_rodata_714;
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) (M2C_FIELD(arg0, s32 *, 0x110) + 1);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x10C) != lbl_11_rodata_718) {
        goto block_5;
    }
    fn_80027C58(0U, (u32) (arg0 + 0x80), 0x67U, 0U, 5U);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_5:
    if (!(M2C_FIELD(arg0, f32 *, 0x118) > lbl_11_rodata_708)) {
        goto block_7;
    }
    M2C_FIELD(arg0, s16 *, 0x11C) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x11C), lbl_11_rodata_718);
    fn_8009145C(0x2BU, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_71C, lbl_11_rodata_718);
    goto block_9;
block_7:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x11C) >= 0) {
        goto block_9;
    }
    M2C_FIELD(arg0, s16 *, 0x11C) = fn_800911D4(0x2AU, (u32) (arg0 + 0x80), 0U, (u32) arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_71C, lbl_11_rodata_718);
block_9:
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_11_rodata_718;
    goto block_11;
block_10:
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + lbl_80385B00);
block_11:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_13;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_71C);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_13:
    memset(&arg_sp64, 0, 0x2C);
    arg_sp64 = arg0;
    arg_sp88 = 0x10;
    arg_sp84 = 1;
    arg_sp68 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp6C = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp70 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp74 = (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1024) / lbl_11_rodata_760;
    arg_sp8C = 0x67;
    arg_sp8C = 5;
    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        goto block_20;
    }
    temp_ret = fn_80020650(arg0 + 0x80, temp_r3 + 0x80);
    if (temp_ret > lbl_11_rodata_708) {
        goto block_20;
    }
    /* add `extern f32 fn_80025BE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_80025BE4((s32) arg0, (s32) (u32) (*( u64 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $r5 */));
    if (temp_r3_2 == 0) {
        goto block_20;
    }
    fn_8015D214(temp_r3_2 + 0x50);
    fn_8015EA1C(&arg_sp18, temp_r3 + 0x80, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    if (arg_sp18 > lbl_11_rodata_70C) {
        goto block_20;
    }
    if (arg_sp18 < lbl_11_rodata_710) {
        goto block_20;
    }
    if (((arg_sp20 * arg_sp20) + (arg_sp1C * arg_sp1C)) > lbl_11_rodata_714) {
        goto block_20;
    }
    arg_sp40 = temp_r3;
    arg_sp48 = M2C_FIELD(temp_r3_2, f32 *, 0x40);
    arg_sp4C = M2C_FIELD(temp_r3_2, f32 *, 0x44);
    arg_sp50 = M2C_FIELD(temp_r3_2, f32 *, 0x48);
    arg_sp54 = lbl_11_rodata_718;
    arg_sp58 = lbl_11_rodata_71C;
    arg_sp5C = lbl_11_rodata_718;
    arg_sp44 = lbl_11_rodata_71C;
    arg_sp60 = 7;
    fn_80025960((s32) &arg_sp64, (s32) &arg_sp40);
block_20:
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + (0x10000 / (s32) lbl_80385AF4));
    fn_8001FDE0(arg0);
    return;
}
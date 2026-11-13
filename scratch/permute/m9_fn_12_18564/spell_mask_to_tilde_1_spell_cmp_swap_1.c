#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_910;
__declspec(section ".data") extern f32 lbl_12_rodata_A58;
__declspec(section ".data") extern f32 lbl_12_rodata_A60;
__declspec(section ".data") extern f32 lbl_12_rodata_A70;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_802B2900;

void fn_12_18564(u8 *arg0) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))

    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u16 temp_r3_2;
    u32 *temp_r4_2;

    if ((u32) *M2C_FIELD(arg0, u32 **, 0x10) == (u32) M2C_FIELD(arg0, u32 *, 0x160)) {
        goto block_2;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_2:
    fn_801243BC(arg0 + 0x1F8);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015EA1C(&arg_sp40, &lbl_12_data_910, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8001DA20(0U, (u32) &arg_sp50);
    fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F, M2C_ERROR(/* Read from unset register $r6 */));
    fn_8015E8A8(&arg_sp30, &arg_sp50, &arg_sp40);
    fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8015E904(&arg_sp30, &arg_sp30);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015E050(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &arg_sp30);
    fn_80123F20((s32) &arg_sp20, (s32) &arg_sp30);
    arg_sp20 = 0;
    var_r0 = -0x50;
    arg_sp28 = 0;
    temp_r4 = arg_sp24 - M2C_FIELD(arg0, s32 *, 0x1A4);
    if (temp_r4 < -0x50) {
        goto block_4;
    }
    var_r0 = temp_r4;
block_4:
    if (0x50 >= var_r0) {
        goto block_6;
    }
    var_r0_2 = 0x50;
    goto block_8;
block_6:
    var_r0_2 = -0x50;
    if (temp_r4 < -0x50) {
        goto block_8;
    }
    var_r0_2 = temp_r4;
block_8:
    var_r0_3 = -0x7FFF;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + var_r0_2);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x90);
    if (temp_r3 < -0x7FFF) {
        goto block_10;
    }
    var_r0_3 = temp_r3;
block_10:
    if (var_r0_3 <= 0) {
        goto block_12;
    }
    var_r0_4 = 0;
    goto block_14;
block_12:
    var_r0_4 = -0x7FFF;
    if (temp_r3 < -0x7FFF) {
        goto block_14;
    }
    var_r0_4 = temp_r3;
block_14:
    M2C_FIELD(arg0, s32 *, 0x90) = var_r0_4;
    M2C_FIELD(arg0, f32 *, 0x80) = arg_sp40;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_sp44;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_sp48;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1D0), (u32) (arg0 + 0x1E8), (u32) (arg0 + 0x1C0), 0U, 6U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_2 & 0x4000)) {
        goto block_18;
    }
    if (!(temp_r3_2 & ~0xFFFFDFFF)) {
        goto block_17;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x17U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_A70);
    fn_8009145C(0x45U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_A60, lbl_12_rodata_A58);
    fn_80121C0C((u32) (arg0 + 0x70), (u32) &lbl_8021D22C, 0x14U);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x10);
    M2C_FIELD(temp_r4_2, u16 *, 0x100) = (u16) (M2C_FIELD(temp_r4_2, u16 *, 0x100) | 0x4000);
    M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s8 *, 0xFE) = 2;
    goto block_18;
block_17:
    M2C_FIELD(arg0, s32 *, 0x15C) = 1;
block_18:
    fn_8001DA20(0U, (u32) (arg0 + 0x1B0));
    return;
}

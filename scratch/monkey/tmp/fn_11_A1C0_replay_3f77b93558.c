#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3A150();                    /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_8C8;
__declspec(section ".data") extern f32 lbl_11_rodata_8F4;
__declspec(section ".data") extern f32 lbl_11_rodata_904;
__declspec(section ".data") extern f32 lbl_11_rodata_908;
__declspec(section ".data") extern f32 lbl_11_rodata_90C;

void fn_11_A1C0(u8 *arg0) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(u32 *)(sp_frame - 0x4))
#define arg_sp20 (*(u32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))

    f32 temp_f1;
    s32 temp_r29;
    u32 temp_ret;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;

    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    fn_11_3A150(&arg_sp1C, temp_r31 + 0x70);
    temp_r29 = (s32) ((lbl_11_rodata_904 * (lbl_11_rodata_908 * (f32) M2C_FIELD(arg0, s32 *, 0x100))) / lbl_11_rodata_90C);
    arg_sp10 = M2C_FIELD(temp_r31, f32 *, 0xBC) * fn_8015F068(temp_r29);
    temp_f1 = M2C_FIELD(temp_r31, f32 *, 0xBC) * fn_8015EFD0(temp_r29);
    arg_sp18 = lbl_11_rodata_8C8;
    arg_sp14 = temp_f1;
    fn_8015D1C4();
    temp_ret = fn_8015D484(arg_sp20, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4(arg_sp1C, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITS_F32(temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp10, &arg_sp10);
    fn_8015E874(arg0 + 0x80, temp_r31 + 0x60, &arg_sp10);
    if ((arg0 + 0x90) == NULL) {
        goto block_2;
    }
    M2C_FIELD(arg0, u32 *, 0x90) = arg_sp1C;
    M2C_FIELD(arg0, u32 *, 0x94) = arg_sp20;
    M2C_FIELD(arg0, s32 *, 0x98) = arg_sp24;
block_2:
    temp_r3 = arg0 + 0x80;
    fn_8015E874(temp_r3, temp_r3, arg0 + 0x120);
    temp_r3_2 = arg0 + 0x120;
    fn_8015E874(temp_r3_2, temp_r3_2, arg0 + 0x130);
    if ((u16) M2C_FIELD(temp_r31, u16 *, 8) != 4) {
        goto block_7;
    }
    fn_801269FC(NULL, &arg_sp30);
    fn_8015E8A8(&arg_sp40, &arg_sp30, arg0 + 0x80);
    if (!(M2C_BITS_F32(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) < lbl_11_rodata_8F4)) {
        goto block_6;
    }
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0xC4) != 0) {
        goto block_7;
    }
    fn_8001F548((u32) arg0, 0U);
    M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) (M2C_FIELD(temp_r31, s32 *, 0xC4) | (1 << M2C_FIELD(arg0, s32 *, 0x100)));
    return;
block_6:
    M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) (M2C_FIELD(temp_r31, s32 *, 0xC4) & ~(1 << M2C_FIELD(arg0, s32 *, 0x100)));
block_7:
    return;
}

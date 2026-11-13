#include "types.h"



extern "C" M2C_UNK M2C_BITS_F32(f32);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80020510(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8002478C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80061F84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015E8A8(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015E8DC(void *, void *, M2C_UNK);

extern "C" const f32 lbl_80387088;

extern "C" u32 fn_80024560(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp24 (*(s16 *)(sp_frame - 0xC))
#define arg_sp28 (*(f32 *)(sp_frame - 0x8))
#define arg_sp2C (*(f32 *)(sp_frame - 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp3C (*(f32 *)(sp_frame + 0xC))
#define arg_sp4C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp50 (*(void* *)(sp_frame + 0x20))
#define arg_sp54 (*(s32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp5C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x30))
#define arg_sp64 (*(f32 *)(sp_frame + 0x34))
#define arg_sp68 (*(f32 *)(sp_frame + 0x38))
#define arg_sp6C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x40))
#define arg_sp74 (*(s32 *)(sp_frame + 0x44))
#define arg_sp78 (*(s32 *)(sp_frame + 0x48))
#define arg_sp7C (*(u16 *)(sp_frame + 0x4C))

    M2C_UNK (*temp_r12)(u32, u32);
    f32 temp_f1;
    f32 temp_f1_2;
    u16 temp_r5;
    u8 *temp_r3;

    fn_8015E8A8(&arg_sp10, arg0 + 0x10, arg0 + 4);
    temp_f1 = M2C_BITS_F32(fn_80020510(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */)));
    temp_f1_2 = M2C_BITS_F32(fn_80061F84(arg0 + 4, (u32) &arg_sp10, (u32) &arg_sp20, M2C_FIELD(arg0, u32 *, 0), 0x2810U, M2C_FIELD(arg0, f32 *, 0x1C), temp_f1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    keep the source, add -opt nocse so lbl_80387088 is reloaded per chain {
        goto block_2;
    }
    temp_r5 = M2C_FIELD(arg0, u16 *, 0x28);
    arg_sp54 = M2C_FIELD(arg0, u32 *, 0);
    arg_sp58 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp5C = M2C_FIELD(arg0, f32 *, 8);
    arg_sp60 = M2C_FIELD(arg0, f32 *, 0xC);
    arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10);
    arg_sp68 = M2C_FIELD(arg0, f32 *, 0x14);
    arg_sp6C = M2C_FIELD(arg0, f32 *, 0x18);
    arg_sp70 = M2C_FIELD(arg0, f32 *, 0x1C);
    arg_sp74 = M2C_FIELD(arg0, s32 *, 0x20);
    arg_sp78 = M2C_FIELD(arg0, s32 *, 0x24);
    *((s32 *) &arg_sp7C) = temp_r5;
    arg_sp7C = M2C_FIELD(arg0, u8 *, 0x2A);
    fn_8015E8DC(&arg_sp64, &arg_sp10, (s32) temp_r5);
    arg_sp64 += arg_sp58;
    arg_sp68 += arg_sp5C;
    arg_sp6C += arg_sp60;
block_2:
    if (fn_8002478C(arg0, arg1) != 0) {
        goto block_12;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_2 != lbl_80387088) {
        goto block_11;
    }
    M2C_FIELD(arg1, void **, 0) = arg_sp50;
    M2C_FIELD(arg1, f32 *, 8) = arg_sp34;
    M2C_FIELD(arg1, f32 *, 0xC) = arg_sp38;
    M2C_FIELD(arg1, f32 *, 0x10) = arg_sp3C;
    M2C_FIELD(arg1, f32 *, 0x14) = arg_sp28;
    M2C_FIELD(arg1, f32 *, 0x18) = arg_sp2C;
    M2C_FIELD(arg1, f32 *, 0x1C) = arg_sp30;
    M2C_FIELD(arg1, f32 *, 4) = (f32) ((temp_f1 - arg_sp4C) / temp_f1);
    M2C_FIELD(arg1, s8 *, 0x20) = (s8) arg_sp24;
    temp_r3 = (unsigned char *) (M2C_FIELD(arg1, void **, 0));
    if (temp_r3 == NULL) {
        goto block_10;
    }
    if (!(M2C_FIELD(temp_r3, u8 *, 5) & 2)) {
        goto block_10;
    }
    if ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_10;
    }
    temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(u32, u32), 0xC4);
    if (temp_r12 == NULL) {
        goto block_10;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x28) >= 0xA8U) {
        goto block_10;
    }
    temp_r12(arg0, arg1);
block_10:
    return 1U;
block_11:
    return 0U;
block_12:
    return 1U;
}

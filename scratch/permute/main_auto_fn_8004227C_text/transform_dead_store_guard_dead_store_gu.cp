#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800404F8(void *, void *);
extern "C" M2C_UNK fn_800406C8(M2C_UNK, void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040C8C(f32);

__declspec(section ".data") extern M2C_UNK lbl_80226D00;
extern "C" const f32 lbl_80387620;
extern "C" const f32 lbl_80387624;

extern "C" void fn_8004227C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    u16 s0;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    u32 b0;
    void *__restrict temp_r4_3;

    if ((s32) arg1 == 1) {
    goto block_15;
    }
    if ((s32) arg1 >= 1) {
        goto block_17;
    }
    if ((s32) arg1 >= 0) {
        goto block_4;
    }
    return;
block_4:
    if ((s32) arg2 == 2) {
        goto block_13;
    }
    if ((s32) arg2 >= 2) {
        goto block_9;
    }
    if ((s32) arg2 == 0) {
        goto block_11;
    }
    if ((s32) arg2 >= 0) {
        goto block_12;
    }
    goto block_15;
block_9:
    if ((s32) arg2 >= 4) {
        goto block_15;
    }
    goto block_14;
block_11:
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) lbl_80387624;
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80387620;
    if (M2C_FIELD(arg0, f32 *, 0x2DC)) M2C_FIELD(arg0, s16 *, 0x2E0) = 0x500;
    M2C_FIELD(arg0, s16 *, 0x2E2) = -0x300;
    fn_80040C8C(farg0);
    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226D00 + 0x1B4, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800406C8(M2C_FIELD(arg0, s32 *, 0x2E8) + 0x38, (u8 *)&lbl_80226D00 + 0x218, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_15;
block_12:
    temp_r4 = (u8 *)&lbl_80226D00 + 0x154;
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg0, s16 *, 0x2E0) = (s16) M2C_FIELD(temp_r4, s32 *, 0x10);
    M2C_FIELD(arg0, s16 *, 0x2E2) = M2C_FIELD(temp_r4, s32 *, 0x10);
    fn_80040C8C(farg0);
    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226D00 + 0x1B4, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800406C8(M2C_FIELD(arg0, s32 *, 0x2E8) + 0x38, (u8 *)&lbl_80226D00 + 0x27C, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
        goto block_16;
block_13:
    temp_r4_2 = (u8 *)&lbl_80226D00 + 0x174;
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) M2C_FIELD(temp_r4_2, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) M2C_FIELD(temp_r4_2, f32 *, 4);
    M2C_FIELD(arg0, s16 *, 0x2E0) = (s16) M2C_FIELD(temp_r4_2, s32 *, 0x10);
    M2C_FIELD(arg0, s16 *, 0x2E2) = (s16) M2C_FIELD(temp_r4_2, s32 *, 0x10);
    fn_80040C8C(farg0);
    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226D00 + 0x1B4, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800406C8(M2C_FIELD(arg0, s32 *, 0x2E8) + 0x38, (u8 *)&lbl_80226D00 + 0x218, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_15;
block_14:
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) lbl_80387624;
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80387620;
    M2C_FIELD(arg0, s16 *, 0x2E0) = 0x500;
    M2C_FIELD(arg0, s16 *, 0x2E2) = -0x300;
    fn_80040C8C(farg0);
    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226D00 + 0x1B4, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800406C8(M2C_FIELD(arg0, s32 *, 0x2E8) + 0x38, (u8 *)&lbl_80226D00 + 0x218, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
block_15:
    fn_800404F8((void *) arg0, &lbl_80226D00);
    return;
block_16:
    temp_r4_3 = (u8 *)&lbl_80226D00 + 0x2E0;
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) M2C_FIELD(temp_r4_3, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) M2C_FIELD(temp_r4_3, f32 *, 4);
    M2C_FIELD(arg0, s16 *, 0x2E0) = M2C_FIELD(temp_r4_3, s32 *, 0x10);
    M2C_FIELD(arg0, s16 *, 0x2E2) = M2C_FIELD(temp_r4_3, s32 *, 0x10);
    fn_80040C8C(farg0);
    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226D00 + 0x1B4, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800406C8(M2C_FIELD(arg0, s32 *, 0x2E8) + 0x38, (u8 *)&lbl_80226D00 + 0x218, (s32) arg3, M2C_ERROR(/* Read from unset register $r6 */));
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
block_17:
    return;
}

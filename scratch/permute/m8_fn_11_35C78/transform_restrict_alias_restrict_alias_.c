#include "types.h"


s32 fn_11_35C78(void * __restrict arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    void *self = arg0;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    s32 var_r31;

    fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, arg3, arg4);
    if (arg1 == 2) {
        goto block_2;
    }
    arg_sp18 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp1C = M2C_FIELD(self, f32 *, 0x84);
    arg_sp20 = M2C_FIELD(self, f32 *, 0x88);
    goto block_3;
block_2:
    fn_801269FC(NULL, &arg_sp18);
block_3:
    if (arg2 == 3) {
        goto block_10;
    }
    if (arg2 >= 3) {
        goto block_8;
    }
    if (arg2 == 1) {
        goto block_10;
    }
    if (arg2 >= 1) {
        goto block_11;
    }
    goto block_10;
block_8:
    if (arg2 >= 5) {
        goto block_10;
    }
    goto block_12;
block_10:
    arg_sp24 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp28 = M2C_FIELD(self, f32 *, 0x84);
    arg_sp2C = M2C_FIELD(self, f32 *, 0x88);
    goto block_13;
block_11:
    fn_801269FC(NULL, &arg_sp24);
    goto block_13;
block_12:
    arg_sp24 = arg_sp30;
    arg_sp28 = arg_sp34;
    arg_sp2C = arg_sp38;
block_13:
    var_r31 = 0;
    if ((s32) arg4 != 2) {
        goto block_16;
    }
    if (fn_80126A4C(arg_sp14, arg_sp10, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)) <= 0) {
        goto block_18;
    }
    var_r31 = 1;
    goto block_18;
block_16:
    if (fn_80126A4C(arg_sp14, arg_sp10, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)) >= 0) {
        goto block_18;
    }
    var_r31 = 1;
block_18:
    return var_r31;
}

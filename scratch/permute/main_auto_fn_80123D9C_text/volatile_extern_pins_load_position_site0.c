#include "types.h"

extern const f32 lbl_8038A7F4;
extern volatile $f32 $lbl_8038A80C;
extern const f32 lbl_8038A868;

void fn_80123D9C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))

    f32 phi_f1;

    fn_8009145C(arg2, arg0, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A7F4, lbl_8038A80C);
    fn_80160E14(arg1, -1U, (u32) &arg_sp30);
    if (lbl_8038A80C != arg_sp3C) {
        phi_f1 = lbl_8038A868 * arg_sp3C;
    } else {
        phi_f1 = lbl_8038A7F4;
    }
    fn_800D335C((u32) &arg_sp18, 0U, 0U, arg3, arg0, 0U, 0U, 1U, phi_f1);
    arg_sp20 = arg_sp18;
    arg_sp24 = arg_sp1C;
    arg_sp10 = arg_sp18;
    arg_sp14 = arg_sp1C;
    fn_800D2044(&arg_sp10, 1);
}
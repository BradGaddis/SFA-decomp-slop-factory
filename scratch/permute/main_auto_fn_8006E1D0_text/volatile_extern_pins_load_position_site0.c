#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern volatile $f32 $lbl_80385DDC;
extern s16 lbl_80385E68;

void fn_8006E1D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))

    s16 temp_r31;

    fn_800134B4(farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if (M2C_FIELD(arg0, s16 *, 8) & 1) {
        goto block_4;
    }
    if (!(farg0 < lbl_80385DDC)) {
        goto block_4;
    }
    if ((s16) (lbl_80385E68 == 0)) {
        goto block_4;
    }
    temp_r31 = M2C_FIELD(arg0, s16 *, 0);
    fn_80011CCC(&arg_sp10, &arg_sp50);
    fn_8015D214((s32) &arg_sp10);
    fn_800A22B4((u32) temp_r31, farg1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    return;
block_4:
    fn_80016D70((s32) M2C_FIELD(arg0, s16 *, 0), (s32) &arg_sp50, M2C_ERROR(/* Read from unset register $r5 */));
    return;
}

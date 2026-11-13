#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *lbl_803869E0;

void fn_8016F89C(u32 arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_ret;
    u32 temp_r31;
    u32 temp_r30;
    u32 temp_r29;
    u32 phi_r3;

    if (M2C_FIELD(arg0, s32 *, 0x40) & 0x20000) {
        arg_sp10 = fn_8017528C();
        if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
            phi_r3 = fn_80141898() == 0;
        } else {
            phi_r3 = 1U;
        }
        fn_801891D4(phi_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908, M2C_ERROR(/* Read from unset register $f7 */));
        temp_r29 = fn_801EFB1C(lbl_80386910, M2C_ERROR(/* Read from unset register $f2 */));
        temp_r30 = fn_801EFB1C(lbl_80386914, M2C_ERROR(/* Read from unset register $f2 */));
        temp_r31 = fn_801EFB1C(lbl_80386918, M2C_ERROR(/* Read from unset register $f2 */));
        fn_80189314(fn_801EFB1C(lbl_8038691C, M2C_ERROR(/* Read from unset register $f2 */)), (s32) temp_r31, (s32) temp_r30, (s32) temp_r29);
        fn_801818A4();
        arg_sp14 = fn_8017528C() - arg_sp10;
        fn_80176734(&arg_sp10, 1, 1);
    }
    fn_8015D25C(&arg_sp20);
    fn_8015D1C4();
    /* add `extern f32 fn_80175064(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80175064(M2C_ERROR(/* Read from unset register $r3 */));
    fn_8015D840((*( s32 *)(void *)&(temp_ret)), (s32) (u32) (*( u64 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8016F9D4(arg0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_8015D214((s32) &arg_sp20);
}

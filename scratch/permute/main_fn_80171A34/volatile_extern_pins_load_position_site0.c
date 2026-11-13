#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern volatile f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *lbl_803869E0;

void fn_80171A34(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))

    u32 temp_r29;
    u32 temp_r30;
    u32 temp_r31;
    u32 phi_r3;

    if (arg3 & 0x20000) {
        arg_sp10 = fn_8017528C();
        if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
            phi_r3 = fn_80141898() == 0;
        } else {
            phi_r3 = 1U;
        }
        fn_801891D4(phi_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908);
        temp_r29 = fn_801EFB1C(lbl_80386910);
        temp_r30 = fn_801EFB1C(lbl_80386914);
        temp_r31 = fn_801EFB1C(lbl_80386918);
        fn_80189314(fn_801EFB1C(lbl_8038691C), (s32) temp_r31, (s32) temp_r30, (s32) temp_r29);
        fn_801818A4();
        arg_sp14 = fn_8017528C() - arg_sp10;
        fn_80176734(&arg_sp10, 1, 1);
    }
    fn_8015D25C(&arg_sp20);
    fn_8015D1C4();
    fn_80171B50(arg0, arg1, arg2, arg3);
    fn_8015D214((s32) &arg_sp20);
}

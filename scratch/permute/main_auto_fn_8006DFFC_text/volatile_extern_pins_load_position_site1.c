#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern f32 lbl_80385DDC;
extern s16 lbl_80385E68;
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern volatile $f32 $lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern const f32 lbl_80387F54;
extern f32 lbl_80387F58;
extern const f32 lbl_80387F5C;

void fn_8006DFFC(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s16 *)(sp_frame + 0x0))
#define arg_sp14 (*(u16 *)(sp_frame + 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp84 (*(f32 *)(sp_frame + 0x74))
#define arg_sp88 (*(f32 *)(sp_frame + 0x78))
#define arg_sp8C (*(f32 *)(sp_frame + 0x7C))

    f32 temp_f1;
    s16 temp_r31;
    s32 phi_r31;

    if ((s16) lbl_80385E6E != 0) {
        phi_r31 = lbl_80385E6C + (arg1 * lbl_80385E6E);
    } else {
        phi_r31 = (s32) ((f32) lbl_80385E6C + ((lbl_80387F54 * M2C_FIELD(arg2, f32 *, 0x30)) + ((lbl_80387F58 * M2C_FIELD(arg2, f32 *, 0x28)) + (lbl_80387F5C * M2C_FIELD(arg2, f32 *, 0x2C)))));
    }
    temp_f1 = fn_8015F068(phi_r31);
    arg_sp10 = 0;
    arg_sp10 = (s16) (lbl_80385E74 * temp_f1);
    arg_sp14 = (s16) (lbl_80385E78 * fn_8015EFD0(phi_r31));
    fn_800139B8((s32) &arg_sp60, (s32) &arg_sp10, 2, 0);
    fn_80013228(&arg_sp60, (void *) arg2, &arg_sp60);
    arg_sp84 = M2C_FIELD(arg2, f32 *, 0x24);
    arg_sp88 = (lbl_80385E70 * fn_8015F068(phi_r31 - 0x1500)) + M2C_FIELD(arg2, f32 *, 0x28);
    arg_sp8C = M2C_FIELD(arg2, f32 *, 0x2C);
    if (!(M2C_FIELD(arg0, s16 *, 8) & 1) && (farg0 < lbl_80385DDC) && ((s16) lbl_80385E68)) {
        temp_r31 = M2C_FIELD(arg0, s16 *, 0);
        fn_80011CCC(&arg_sp20, &arg_sp60);
        fn_8015D214((s32) &arg_sp20);
        fn_800A22B4((u32) temp_r31, farg1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        return;
    }
    fn_80016D70((s32) M2C_FIELD(arg0, s16 *, 0), (s32) &arg_sp60, M2C_ERROR(/* Read from unset register $r5 */));
}
#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80013228(void *, void *, void *);
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800A22B4(M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

extern "C" M2C_UNK fn_80011CCC(void *, void *);          /* extern */
extern "C" f32 lbl_80385DDC;
extern "C" s16 lbl_80385E68;
extern "C" s16 lbl_80385E6C;
extern "C" s16 lbl_80385E6E;
extern "C" f32 lbl_80385E70;
extern "C" f32 lbl_80385E74;
extern "C" f32 lbl_80385E78;
extern "C" const f32 lbl_80387F54;
extern "C" f32 lbl_80387F58;
extern "C" const f32 lbl_80387F5C;

extern "C" void fn_8006DFFC(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    u8 sp_frame[100] __attribute__((aligned(16)));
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

#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern M2C_UNK fn_8001475C();                /* extern */
extern s32 lbl_80385194;
extern f32 lbl_80385DDC;
extern s16 lbl_80385E68;
extern s16 lbl_80385E6C;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern M2C_UNK lbl_80385E7C;
extern s16 lbl_80385E80;
extern f32 lbl_80385E84;
extern f32 lbl_80385E90;
extern f32 lbl_80385E94;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387DF0;
extern const f32 lbl_80387E08;
extern f32 lbl_80387E10;
extern const f32 lbl_80387F54;
extern f32 lbl_80387F58;
extern const f32 lbl_80387F5C;
extern const f32 lbl_80387F60;
extern const f32 lbl_80387F64;
extern f32 lbl_80387F68;

void fn_8006DD2C(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    u8 sp_frame[172] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s16 *)(sp_frame + 0x0))
#define arg_sp14 (*(u16 *)(sp_frame + 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spC4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spCC (*(f32 *)(sp_frame + 0xBC))

    f32 temp_f30;
    f32 phi_f30;
    s16 temp_r31_2;
    s32 temp_r31;
    f32 temp_f1;

    if ((lbl_80385E74 > lbl_80387DEC) && (lbl_80385E78 > lbl_80387DEC)) {
        temp_r31 = (s32) ((f32) lbl_80385E6C + ((lbl_80387F54 * M2C_FIELD(arg2, f32 *, 0x30)) + ((lbl_80387F58 * M2C_FIELD(arg2, f32 *, 0x28)) + (lbl_80387F5C * M2C_FIELD(arg2, f32 *, 0x2C)))));
        /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_8015F068(temp_r31);
        arg_sp10 = 0;
        arg_sp10 = (s16) (lbl_80385E74 * temp_f1);
        arg_sp14 = (s16) (lbl_80385E78 * fn_8015EFD0(temp_r31));
        fn_800139B8((s32) &arg_spA0, (s32) &arg_sp10, 2, 0);
        fn_80013228(&arg_spA0, (void *) arg2, &arg_spA0);
        arg_spC4 = M2C_FIELD(arg2, f32 *, 0x24);
        arg_spC8 = M2C_FIELD(arg2, f32 *, 0x28);
        arg_spCC = M2C_FIELD(arg2, f32 *, 0x2C);
    } else {
        fn_8001475C(&arg_spA0, arg2);
    }
    temp_r31_2 = lbl_80385E80;
    if (temp_r31_2 != 0) {
        if (!(M2C_FIELD(arg0, s16 *, 8) & 1) && (farg0 < lbl_80385DDC) && ((s16) lbl_80385E68)) {
            fn_80011CCC(&arg_sp20, &arg_spA0);
            fn_8015D214((s32) &arg_sp20);
            fn_800A22B4((u32) temp_r31_2, farg1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        } else {
            fn_80016D70((s32) temp_r31_2, (s32) &arg_spA0, M2C_ERROR(/* Read from unset register $r5 */));
        }
    } else {
        fn_80011CCC(&arg_sp60, &arg_spA0);
        fn_8015D214((s32) &arg_sp60);
    }
    if ((s32) lbl_80385194 >= 3) {
        phi_f30 = lbl_80387DEC;
    } else {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (lbl_80385E90 == lbl_80387DEC) {
            phi_f30 = lbl_80387DF0;
        } else {
            temp_f30 = lbl_80387E08 * (lbl_80385E94 * (lbl_80387DF0 * (lbl_80385E90 - farg0)));
            phi_f30 = temp_f30;
            if (temp_f30 > lbl_80387DF0) {
                phi_f30 = lbl_80387DF0;
            }
        }
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (phi_f30 == lbl_80387DEC) {
        fn_801621B0((s32) M2C_FIELD(&lbl_80385E7C, s16 *, 2), M2C_ERROR(/* Read from unset register $r4 */));
        return;
    }
    fn_8015EFD0((s32) (lbl_80387E10 * (lbl_80385E84 + -((lbl_80387F68 * M2C_FIELD(arg2, f32 *, 0x2C)) - ((lbl_80387F60 * M2C_FIELD(arg2, f32 *, 0x24)) + (lbl_80387F64 * M2C_FIELD(arg2, f32 *, 0x28)))))));
    fn_80162250((void *) M2C_FIELD(&lbl_80385E7C, s16 *, 2), (void *) M2C_FIELD(&lbl_80385E7C, s16 *, 0), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
}

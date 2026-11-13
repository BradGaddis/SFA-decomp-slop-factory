#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_8012610C();
extern u32 fn_80125DB8();
extern u32 fn_801239BC();

M2C_UNK fn_800A2CDC(M2C_UNK);                       /* extern */
f32 fn_800A375C(M2C_UNK *, M2C_UNK *);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B908;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern void *lbl_80386040;
extern const f32 lbl_80388E8C;

void fn_800AAD1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp40;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp48;
    f32 sp44;
    M2C_UNK sp60;
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    s32 sp30;
    f32 sp20;
    M2C_UNK sp10;
    u32 temp_r0;
    u8 temp_r3;

    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 sp24;
    u32 sp28;
    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x10) = (s32) saved_reg_r28;
    sp30 = M2C_FIELD(&lbl_8020B908, s32 *, 0);
    sp34 = M2C_FIELD(&lbl_8020B908, f32 *, 4);
    sp38 = M2C_FIELD(&lbl_8020B908, s32 *, 8);
    sp3C = M2C_FIELD(&lbl_8020B908, s32 *, 0xC);
    temp_r3 = M2C_FIELD(lbl_80386040, u8 *, 0x8B);
    if ((((s32) temp_r3 != 0x13) || ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) != 2U)) && (((s8) temp_r3 != 0x19) || ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) != 9U))) {
        if ((s8) temp_r3 == 8) {
            temp_r0 = M2C_FIELD(lbl_80386040, u32 *, 0x120);
            if (temp_r0 != 4U) {
                if (temp_r0 == 6U) {
                    return;
                }
                goto block_8;
            }
        } else {
block_8:
            sp50 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30);
            sp54 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34);
            sp58 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38);
            fn_8008C92C((u32) &sp50, (u32) &sp60, (u32) &sp20, (u32) &sp10, 0U, 6U, 0U, M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34), M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            sp34 = fn_800A375C(&sp60, &sp10);
            sp40 = sp20;
            *((s32 *) &sp44) = sp24;
            sp48 = sp28;
            fn_800AA8A4(arg0, arg3, 2U, M2C_BITWISE(f32, fn_800A2D3C(0U, 0U, 0U, (u32) &sp50, (u32) &sp40, lbl_80388E8C, sp24, sp20, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */));
            fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(M2C_BITWISE(f32, fn_800AFD24((s32) arg1, (s32) arg2, (s32) arg3)))), M2C_ERROR(/* Read from unset register $f2 */));
            fn_800A2CDC(0x1F65);
            fn_8015CD98();
            fn_800A2C7C((s32) arg0, (s32) arg3);
            fn_800A2C14();
        }
    }
}

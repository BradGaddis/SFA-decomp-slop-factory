#pragma ppc_unroll_factor_limit 1
#include "types.h"

f32 fn_8015D214(M2C_UNK *);                         /* extern */
M2C_UNK fn_8015EAE8(f32 *, void *);                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
__declspec(section ".data") extern M2C_UNK lbl_802FBAE0;
extern const f32 lbl_8038ACA0;
extern const f32 lbl_8038ACA4;
extern const f32 lbl_8038ACA8;
extern f32 lbl_8038ACAC;
extern const f32 lbl_8038ACB0;

u32 fn_801695A4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 s0;
    f32 sp30;
    f32 sp20;
    f32 temp_f1;
    s8 sp1E;
    s8 sp1D;
    s8 sp1C;
    s32 temp_r4;
    s32 sp14;
    s32 sp10;
    s8 sp1F;
    f32 temp_f4;
    s32 temp_r0;
    s32 sp18;
    s8 temp_r5;
    u32 temp_r3;
    u32 sp38;
    u8 *var_r29;
    u32 var_r30;
    u32 var_r28;

    u32 saved_reg_lr;
    u32 sp34;
    u32 sp24;
    s8 temp_r6;
    u32 sp28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    var_r28 = 0;
    if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
        var_r30 = 0;
        var_r29 = (u8 *)&lbl_802FBAE0 + 0x10;
        do {
            if ((u32) M2C_FIELD(var_r29, u32 *, 0xAC) != 0U) {
                temp_r3 = 1 << var_r30;
                sp1F = 0xFF;
                var_r28 |= temp_r3;
                temp_r6 = (s8) (lbl_8038ACA0 * M2C_FIELD(var_r29, f32 *, 0x70));
                temp_r5 = (s8) (lbl_8038ACA0 * M2C_FIELD(var_r29, f32 *, 0x74));
                sp1C = temp_r6;
                sp1D = temp_r5;
                sp1E = (s8) (lbl_8038ACA0 * M2C_FIELD(var_r29, f32 *, 0x78));
                sp18 = (s32) sp1C;
                fn_801839CC(temp_r3, (u32) &sp18, (u32) temp_r5, (u32) temp_r6, M2C_ERROR(/* Read from unset register $r7 */));
                fn_80183654(temp_r3, lbl_8038ACA4, lbl_8038ACA4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                temp_f1 = M2C_BITWISE(f32, fn_80183240(temp_r3, 0U, lbl_8038ACA4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
                if ((u32) ((M2C_FIELD(arg0, s32 *, 0x14) & 0xF000000F) + 0x80000000) == 7U) {
                    fn_8015CD34(temp_f1);
                    fn_8015D214(&lbl_802FA2B0);
                    fn_8015EAE8(&sp30, var_r29 + 0x50);
                    fn_8015CD98();
                    fn_801840E0(temp_r3, sp30, sp34, sp38, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    temp_f4 = (f32) M2C_FIELD(arg0, u32 *, 0x50) * lbl_8038ACA8;
                    fn_80182E08(temp_r3, lbl_8038ACA4, lbl_8038ACA4, lbl_8038ACAC, temp_f4, lbl_8038ACA4, lbl_8038ACAC - temp_f4);
                } else {
                    temp_r0 = M2C_FIELD(var_r29, s32 *, 0x60);
                    switch (temp_r0) {              /* switch 1; irregular */
                    case 1:                         /* switch 1 */
                        fn_8015CD34(temp_f1);
                        fn_8015E7C8(fn_8015D214(&lbl_802FA2B0), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_8015CD98();
                        fn_8015E63C(lbl_8038ACB0, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                        fn_80183B78(temp_r3, -sp20, -sp24, -sp28);
                        break;
                    case 2:                         /* switch 1 */
                        fn_8015CD34(temp_f1);
                        fn_8015E7C8(fn_8015D214(&lbl_802FA2B0), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_8015CD98();
                        fn_80183B78(temp_r3, sp20, sp24, sp28);
                        break;
                    default:                        /* switch 1 */
                        fn_8015CD34(temp_f1);
                        fn_8015D214(&lbl_802FA2B0);
                        fn_8015EAE8(&sp30, var_r29 + 0x50);
                        fn_8015CD98();
                        fn_80183E2C(temp_r3, sp30, sp34, sp38);
                        break;
                    }
                }
            }
            var_r30 += 1;
            var_r29 += 0xC0;
        } while (var_r30 < 8U);
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x14) & 0x8000000F;
    switch (temp_r4) {                              /* switch 2; irregular */
    case 0x0:                                       /* switch 2 */
        fn_801849A4(0U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(1U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(2U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(3U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        break;
    case 0x80000007:                                /* switch 2 */
        fn_801849A4(0U, 1U, 0U, 0U, var_r28, 2U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(1U, 1U, 0U, 0U, var_r28, 0U, 0U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(2U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(3U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        break;
    case 0x80000002:                                /* switch 2 */
        fn_801849A4(0U, 1U, 0U, 0U, var_r28, 2U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(1U, 0U, 0U, 0U, 0U, 0U, 0U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(2U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(3U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        break;
    case 0x80000003:                                /* switch 2 */
        fn_801849A4(0U, 0U, 0U, 1U, 0U, 2U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(1U, 0U, 0U, 0U, 0U, 0U, 0U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(2U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        fn_801849A4(3U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        break;
    }
    sp1F = 0xFF;
    sp1C = (s8) (lbl_8038ACA0 * M2C_FIELD(&lbl_802FBAE0, f32 *, 0));
    sp1D = (s8) (lbl_8038ACA0 * M2C_FIELD(&lbl_802FBAE0, f32 *, 4));
    sp1E = (s8) (lbl_8038ACA0 * M2C_FIELD(&lbl_802FBAE0, f32 *, 8));
    sp14 = (s32) sp1C;
    fn_8018467C(0U);
    sp1F = 0;
    sp1E = 0;
    sp1D = 0;
    sp1C = 0;
    sp10 = (s32) sp1C;
    return fn_8018467C(1U);
}

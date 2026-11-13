#include "types.h"

u32 fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *, f32, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern const s32 lbl_80387118;
extern const f32 lbl_8038711C;
extern const f32 lbl_80387120;
extern f32 lbl_8038712C;
extern const f32 lbl_80387138;
extern const f32 lbl_8038713C;
extern const f32 lbl_80387140;
extern const f32 lbl_80387144;
extern f32 lbl_80387148;
extern f32 lbl_8038714C;
extern f32 lbl_80387150;
extern f32 lbl_80387154;
extern const f32 lbl_80387158;
extern const f32 lbl_80387170;
extern const f32 lbl_80387174;
extern const f32 lbl_80387178;

extern M2C_UNK unksp17;
u32 fn_80029AD0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp68;
    M2C_UNK sp60;
    f32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f2;
    u32 *temp_r3;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u32 *temp_r6;
    u32 temp_r31;
    u32 var_r3;
    u8 var_r4;

    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 sp74;
    u32 sp78;
    u32 sp7C;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 sp54;
    u32 sp58;
    var_r3 = arg0;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x44) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x48) = (s32) saved_reg_r30;
    temp_r31 = var_r3;
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x34) == 1) {
        var_r3 = (u32) M2C_FIELD(temp_r31, s16 *, 0xCE);
        M2C_FIELD(temp_r31, s16 *, 0xCE) = (s16) (var_r3 + 1);
        if ((s16) M2C_FIELD(temp_r31, s16 *, 0xCE) >= 2) {
            var_r3 = M2C_FIELD(temp_r31, u32 *, 0x34);
            M2C_FIELD(temp_r31, u32 *, 0x34) = (u32) (var_r3 + 1);
        }
    }
    if ((s32) M2C_FIELD(temp_r31, u32 *, 0x34) > 1) {
        temp_f31 = M2C_FIELD(temp_r31, f32 *, 0x80);
        temp_f30 = M2C_FIELD(temp_r31, f32 *, 0x84);
        temp_f29 = M2C_FIELD(temp_r31, f32 *, 0x88);
        M2C_FIELD(temp_r31, f32 *, 0xC4) = (f32) (M2C_FIELD(temp_r31, f32 *, 0xC4) - (lbl_80387138 * lbl_80385B08 * lbl_80385B08));
        M2C_FIELD(temp_r31, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x80) + M2C_FIELD(temp_r31, f32 *, 0xC0));
        M2C_FIELD(temp_r31, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x84) + M2C_FIELD(temp_r31, f32 *, 0xC4));
        temp_f1 = M2C_FIELD(temp_r31, f32 *, 0x88);
        M2C_FIELD(temp_r31, f32 *, 0x88) = (f32) (temp_f1 + M2C_FIELD(temp_r31, f32 *, 0xC8));
        temp_f1_2 = M2C_BITWISE(f32, fn_80020510(temp_f1, lbl_80385B08));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1_2 == lbl_8038713C) {
            fn_8015E8DC(lbl_80387140, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            temp_f4 = temp_f31 + sp40;
            temp_f3 = sp44 + temp_f30;
            sp40 = temp_f4;
            sp44 = temp_f3;
            sp48 += temp_f29;
            var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &sp40, (u32) &sp50, (u32) &sp60, 0U, 1U, lbl_80387144, lbl_80387144 + temp_f1_2, temp_f3, temp_f4, M2C_ERROR(/* Read from unset register $f5 */)));
        } else {
            var_f1 = lbl_80387148;
        }
        if (var_f1 > lbl_8038711C) {
            var_f2 = temp_f1_2;
            M2C_FIELD(temp_r31, f32 *, 0x80) = sp74;
            M2C_FIELD(temp_r31, f32 *, 0x84) = sp78;
            M2C_FIELD(temp_r31, f32 *, 0x88) = sp7C;
            if (temp_f1_2 > lbl_80387120) {
                var_f2 = lbl_80387120;
            }
            fn_8015E8DC(-var_f2, var_f2, M2C_ERROR(/* Read from unset register $f3 */));
            M2C_FIELD(temp_r31, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x80) + sp50);
            M2C_FIELD(temp_r31, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x84) + sp54);
            M2C_FIELD(temp_r31, f32 *, 0x88) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x88) + sp58);
            fn_8015E874(M2C_BITWISE(f32, fn_8015E8DC(lbl_8038714C * fn_8015ECBC(&sp68, temp_r31 + 0xC0), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            fn_8015E8DC(lbl_80387150, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        }
        fn_8015D1C4();
        var_r3 = fn_8015D25C(M2C_BITWISE(f32, fn_8015D2A4((u32) (s32) (lbl_80387154 * (temp_f1_2 * lbl_80385B08)), (u32) (u64) fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */)), M2C_ERROR(/* Read from unset register $r5 */), lbl_80387154, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
    }
    if (M2C_FIELD(temp_r31, f32 *, 0xD0) < lbl_80387158) {
        temp_r3 = M2C_FIELD(temp_r31, u32 **, 0x120);
        var_r4 = 0;
        if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(temp_r31, u32 *, 0x124))) {
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            fn_800D335C((u32) &sp38, temp_r31 + 0x120, temp_r31, 0x186U, 0U, 0U, 0U, 1U, lbl_8038712C);
            sp30 = M2C_FIELD(temp_r31, u32 **, 0x120);
            sp34 = M2C_FIELD(temp_r31, u32 *, 0x124);
            fn_800D2EF8(&sp30, temp_r31 + 0x40);
            temp_r5 = M2C_FIELD(temp_r31, u32 **, 0x120);
            sp28 = temp_r5;
            sp2C = M2C_FIELD(temp_r31, u32 *, 0x124);
            fn_800D1680(&sp28, 1, (s32) temp_r5);
            temp_r5_2 = M2C_FIELD(temp_r31, u32 **, 0x120);
            sp20 = temp_r5_2;
            sp24 = M2C_FIELD(temp_r31, u32 *, 0x124);
            fn_800D32DC(&sp20, 1, (s32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
        }
        fn_801FFD40(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */), M2C_ERROR(/* Unable to find stack arg 0xc in block */), M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */));
        fn_801FFD40(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */), M2C_ERROR(/* Unable to find stack arg 0xc in block */), M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */));
        temp_f2 = lbl_8038712C - M2C_BITWISE(f32, fn_8015EFD0((u32) (s32) (lbl_80387170 * ((lbl_80387174 * (f32) M2C_ERROR(/* Read from unset register $f1 */)) / (f32) M2C_ERROR(/* Read from unset register $f1 */))), M2C_ERROR(/* Read from unset register $r4 */), lbl_80387170));
        sp14 = lbl_80387118;
        temp_f1_3 = temp_f2 * lbl_80387150;
        unksp17 = (s8) (lbl_80387178 * temp_f1_3);
        sp10 = lbl_80387118;
        temp_r6 = M2C_FIELD(temp_r31, u32 **, 0x120);
        sp18 = temp_r6;
        sp1C = M2C_FIELD(temp_r31, u32 *, 0x124);
        var_r3 = fn_800D1834(&sp18, &sp10, 1, temp_r6, temp_f1_3, temp_f2);
    }
    M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) (M2C_FIELD(temp_r31, f32 *, 0xD0) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0xD0) == lbl_8038711C) {
        fn_80027C58(0U, temp_r31 + 0x80, 0xCU, 0U, (u32) (u16) M2C_FIELD(temp_r31, s16 *, 0xCC));
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, temp_r31);
    }
    return var_r3;
}

#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern s32 lbl_8038696C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern const f32 lbl_8038AD0C;
extern f32 lbl_8038AD10;

u32 fn_8016DB14(u32 arg0) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f31;
    s32 temp_r4;
    u32 *var_r30;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 var_r0;
    void *temp_r3_2;

    spC = lbl_8038ACC8;
    sp8 = lbl_8038AD0C;
    sp10 = lbl_8038ACC8;
    sp14 = lbl_8038ACC8;
    sp18 = lbl_8038ACC8;
    sp1C = lbl_8038ACC8;
    fn_8016E80C(arg0, 1U, M2C_BITWISE(f32, fn_801828EC(1U, (u32) &sp8, 1U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1E);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 3);
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 0U, 0U, 0U, 0x7DU);
    M2C_FIELD(arg0, u8 **, 0x88) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x88) + 0x20);
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    if (var_r5 == NULL) {
        var_r0 = 0U;
    } else {
        temp_r4 = M2C_FIELD(temp_r3_2, s32 *, 0x10);
        if (!(temp_r4 & 1)) {
            var_r5 = NULL;
        } else {
loop_16:
            temp_r0 = *var_r5;
            if (temp_r0 != 0U) {
                switch ((s32) temp_r0) {            /* switch 1; irregular */
                case 0:                             /* switch 1 */
                    var_r5 += 0x18;
                    break;
                case 1:                             /* switch 1 */
                    var_r5 += 0x18;
                    break;
                case 2:                             /* switch 1 */
                    var_r5 += 8;
                    break;
                case 3:                             /* switch 1 */
                    var_r5 += 8;
                    break;
                }
                goto loop_16;
            }
        }
        if (var_r5 != NULL) {
            M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            fn_8013ADD0(M2C_FIELD(var_r5, f32 *, 0xC), M2C_FIELD(var_r5, f32 *, 0x10), lbl_8038ACC8);
            goto block_43;
        }
        if (!(temp_r4 & 2)) {
            var_r30 = NULL;
        } else {
            var_r30 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
loop_33:
            temp_r0_2 = *var_r30;
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 1:                                 /* switch 2 */
                break;
            case 0:                                 /* switch 2 */
                var_r30 += 0x18;
                goto loop_33;
            default:                                /* switch 2 */
                var_r30 += 0x18;
                goto loop_33;
            case 2:                                 /* switch 2 */
                var_r30 += 8;
                goto loop_33;
            case 3:                                 /* switch 2 */
                var_r30 += 8;
                goto loop_33;
            }
        }
        if (var_r30 != NULL) {
            if (((u32) lbl_8038593C != 0U) && ((u32) M2C_FIELD(var_r30, u32 *, 0x14) != (u32) lbl_80386974)) {
                M2C_FIELD(var_r30, u32 *, 0x14) = (u32) lbl_80386974;
                temp_f31 = M2C_FIELD(var_r30, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f31, M2C_ERROR(/* Read from unset register $f2 */))) / temp_f31);
                if (M2C_FIELD(var_r30, f32 *, 4) < lbl_8038ACC8) {
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0xC));
                }
                M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r30, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r30, f32 *, 8));
                if (M2C_FIELD(var_r30, f32 *, 8) < lbl_8038ACC8) {
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0x10));
                }
            }
            fn_8013ADD0(M2C_FIELD(var_r30, f32 *, 0xC), M2C_FIELD(var_r30, f32 *, 0x10), lbl_8038ACC8);
block_43:
            var_r0 = 1U;
        } else {
            var_r0 = 0U;
        }
    }
    if (var_r0 != 0U) {
        fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, M2C_ERROR(/* Read from unset register $r6 */));
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
        fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
    } else {
        fn_8013ADD0((f32) (lbl_8038696C % 300) / lbl_8038AD10, lbl_8038ACC8, lbl_8038ACC8);
        fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, M2C_ERROR(/* Read from unset register $r6 */));
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
        fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
    }
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    M2C_FIELD(arg0, s32 *, 0x70) = (s32) (M2C_FIELD(arg0, s32 *, 0x70) + 1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x74);
    M2C_FIELD(arg0, u32 *, 0x74) = (u32) (temp_r3 + 1);
    return temp_r3;
}

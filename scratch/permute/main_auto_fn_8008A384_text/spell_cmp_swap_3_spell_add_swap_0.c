#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C9B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802C0328;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_80388478;
extern const f32 lbl_8038847C;
extern const f32 lbl_80388498;
extern const f32 lbl_8038849C;
extern f32 lbl_803884A0;
extern const f32 lbl_803884A4;

u32 fn_8008A384(u32 arg0) {
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    M2C_UNK sp8;
    f32 temp_f1;
    s16 temp_r0;
    s16 temp_r4;
    s16 temp_r6;
    s32 temp_r6_2;
    u32 temp_ret;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    void *temp_r31;

    temp_r31 = (u8 *)&lbl_8022C9B0 + (M2C_FIELD(arg0, s16 *, 0xE0) * 0x10);
    if (M2C_FIELD(temp_r31, s16 *, 6) & 4) {
        sp10 = 0;
        sp12 = 0;
        sp28 = lbl_80388478;
        sp2C = lbl_80388478;
        sp14 = (s16) (lbl_80388498 * (lbl_8038849C * (f32) lbl_80385AFC * lbl_803884A0));
        sp30 = lbl_80388498 * (lbl_80385B00 * -fn_80089F7C());
        fn_800139B8((s32) &sp34, (s32) &sp10, 0, (s32) &sp28);
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        if (M2C_FIELD(arg0, f32 *, 0x124) < -M2C_FIELD(arg0, f32 *, 0x148)) {
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0xEA);
    if ((s8) temp_r3 > 0) {
        M2C_FIELD(arg0, u8 *, 0xEA) = (u8) (temp_r3 - ((s32) lbl_80385AFC >> 8));
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEA) <= 0) {
            M2C_FIELD(arg0, u8 *, 0xEA) = 0U;
        }
    }
    temp_ret = fn_80013454(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    var_r3 = temp_ret;
    if ((s8) M2C_FIELD(arg0, u8 *, 0xEB) > 0) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        if ((s32) M2C_FIELD(arg0, u8 *, 0xEB) == 0x3C) {
            temp_r3_2 = M2C_FIELD(temp_r31, u8 *, 8);
            sp28 = M2C_FIELD(arg0, f32 *, 0x13C);
            sp2C = M2C_FIELD(arg0, f32 *, 0x140);
            sp30 = M2C_FIELD(arg0, f32 *, 0x144);
            if (temp_r3_2 != 0) {
                temp_f1 = M2C_BITWISE(f32, fn_800969D0((u32) temp_r3_2, (u32) &sp28, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                temp_r3_3 = M2C_FIELD(temp_r31, u8 *, 9);
                if (temp_r3_3 != 0) {
                    fn_800969D0((u32) temp_r3_3, (u32) &sp28, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                M2C_FIELD(arg0, u8 *, 0xEB) = 0U;
            }
            temp_r6 = M2C_FIELD(temp_r31, s16 *, 0xA);
            if (temp_r6 >= 0) {
                fn_800D335C((u32) &sp8, 0U, 0U, (u32) temp_r6, (u32) &sp28, 0U, 0U, 1U, M2C_FIELD(temp_r31, f32 *, 0xC));
            }
            var_r4 = (u32) (u64) fn_8009145C(0x82U, (u32) &sp28, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038847C, lbl_80388478);
            temp_r0 = M2C_FIELD(arg0, s16 *, 0xE0);
            if (temp_r0 != 0x17) {
                if (temp_r0 < 0x17) {
                    if (temp_r0 < 0x15) {
                        goto block_22;
                    }
                    goto block_21;
                }
                if (0x19 > temp_r0) {
                    goto block_21;
                }
block_22:
                M2C_FIELD(arg0, u8 *, 0xEC) = 1U;
            } else {
                sp2C -= lbl_803884A4;
                fn_80022CFC((s32) &sp28, 0x18);
block_21:
                M2C_FIELD(arg0, s16 *, 0xEE) = 0x1477;
                sp18 = lbl_80388478;
                sp1C = lbl_80388478;
                sp20 = lbl_80388478;
                sp24 = lbl_8038847C;
                var_r4 = (u32) (u64) fn_80160E14(0x1477U, -1U, (u32) &sp18);
                M2C_FIELD(arg0, f32 *, 0x130) = sp18;
                M2C_FIELD(arg0, f32 *, 0x134) = sp1C;
                M2C_FIELD(arg0, f32 *, 0x138) = sp20;
                M2C_FIELD(arg0, f32 *, 0x148) = sp24;
                M2C_FIELD(arg0, s16 *, 0xF6) = (s16) (M2C_FIELD(arg0, s16 *, 0xF6) | 2);
                M2C_FIELD(arg0, u8 *, 0xEC) = 0U;
            }
            var_r3 = fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0xF4), (u32) (u64) fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0xF2), var_r4, M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEC) != 0) {
            var_r3 = (u32) ((s32) lbl_80385AFC >> 8);
            M2C_FIELD(arg0, u8 *, 0xEB) = (u8) (M2C_FIELD(arg0, u8 *, 0xEB) - var_r3);
            if ((s8) M2C_FIELD(arg0, u8 *, 0xEB) <= 0) {
                temp_r4 = M2C_FIELD(arg0, s16 *, 0xE4);
                if (temp_r4 >= 0) {
                    temp_r6_2 = temp_r4 >> 3;
                    *((u8 *)&temp_r6_2 + lbl_802C0328) = *((u8 *)&lbl_802C0328 + temp_r6_2) | (1 << (temp_r4 & 7));
                }
                var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
        }
    }
    return var_r3;
}

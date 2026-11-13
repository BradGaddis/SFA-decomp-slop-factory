#include "types.h"
extern u32 sp3C;
extern u32 sp34;

extern s32 (*lbl_8037EED0)(s32, u32 *);

u32 fn_801CF6F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 sp30;
    u32 sp2C;
    s32 sp28;
    u32 sp24;
    u32 sp20;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    M2C_UNK sp8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;

    temp_r3_3 = fn_801CD17C(arg0, arg1, (u32) &sp30);
    if (temp_r3_3 != 0) {
        return (u32) temp_r3_3;
    }
    if ((s32) arg3 > (s32) (sp3C + sp34)) {
        return 0U;
    }
    if ((s32) arg1 == 1) {
        temp_r4 = arg4 ^ 0x80000000;
        if (-((temp_r4 - temp_r4) - (M2C_CARRY == 0)) == 0) {
            if (fn_801D881C((s32) arg0, (s32) arg1) != 0) {
                return 0U;
            }
            *((s32 *) &sp24) = arg5;
            sp20 = arg4;
            sp28 = sp30;
            sp2C = arg3;
            temp_r3_2 = fn_801D89A0(arg0, arg1, (u32) &sp20, (u32) &sp8, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
            if (temp_r3_2 != 0) {
                return (u32) temp_r3_2;
            }
            goto block_14;
        }
        goto block_14;
    }
    if (((s32) arg1 == 2) && (((s32 (*)(s32, u32 *)) lbl_8037EED0) != NULL)) {
        sp14 = arg5;
        sp10 = arg4;
        sp18 = arg3;
        if (lbl_8037EED0(arg0 + 0x12D8, &sp10) == -1) {
            return 0U;
        }
    }
block_14:
    if ((s32) arg3 <= sp34) {
        fn_801B0C68();
    } else {
        fn_801B0C68();
        fn_801B0C68();
    }
    temp_r3 = fn_801CCEF8(arg0, arg1, arg3);
    if (temp_r3 != 0) {
        return (u32) temp_r3;
    }
    return 1U;
}

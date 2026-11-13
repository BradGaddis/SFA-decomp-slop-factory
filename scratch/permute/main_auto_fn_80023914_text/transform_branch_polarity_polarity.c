#include "types.h"

extern const f32 lbl_80387058;
extern f32 lbl_8038705C;
extern const f32 lbl_80387060;
extern f32 lbl_80387064;

u32 fn_80023914(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f0;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 var_f28;
    f64 temp_f0_2;
    u32 var_r31;

    var_r31 = arg7;
    if (!(var_r31 != 0)) {
        return 0U;
    }
        goto block_2;
        }
        var_r31 = arg6;
        block_2:
        temp_f3 = M2C_FIELD(arg3, f32 *, 0x18);
        temp_f31 = M2C_FIELD(arg5, f32 *, 0xC) + temp_f3;
        temp_f30 = M2C_FIELD(arg5, f32 *, 0x10) + temp_f3;
        temp_f29 = M2C_FIELD(arg5, f32 *, 0x14) + temp_f3;
        fn_8015D214((s32) arg6);
        fn_8015EA1C(&arg_sp40, (void *) arg3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (var_r31 == 0) {
        goto block_4;
        }
        fn_8015D214((s32) var_r31);
        block_4:
        fn_8015EA1C(&arg_sp30, arg3 + 0xC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f7 = arg_sp40 / temp_f31;
        temp_f6 = arg_sp30 - arg_sp40;
        temp_f3_2 = arg_sp34 - arg_sp44;
        arg_sp40 = temp_f7;
        temp_f0 = arg_sp38 - arg_sp48;
        temp_f4 = temp_f6 / temp_f31;
        arg_sp30 = temp_f6;
        arg_sp34 = temp_f3_2;
        arg_sp38 = temp_f0;
        temp_f6_2 = arg_sp44 / temp_f30;
        arg_sp30 = temp_f4;
        temp_f5 = arg_sp48 / temp_f29;
        arg_sp44 = temp_f6_2;
        temp_f3_3 = temp_f3_2 / temp_f30;
        arg_sp48 = temp_f5;
        temp_f2 = temp_f0 / temp_f29;
        arg_sp34 = temp_f3_3;
        temp_f0_2 = fabs(temp_f4);
        arg_sp38 = temp_f2;
        var_f28 = M2C_FIELD(arg0, M2C_UNK *, 0);
        if (!(lbl_8038705C < (f32) temp_f0_2)) {
        goto block_15;
        }
        temp_f4_2 = (lbl_80387060 - temp_f7) / temp_f4;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f4_2 * temp_f3_3) + temp_f6_2)) {
        goto block_10;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f4_2 * temp_f2) + temp_f5)) {
        goto block_10;
        }
        if (var_f28 > lbl_80387064) {
        goto block_9;
        }
        if (!(var_f28 > temp_f4_2)) {
        goto block_10;
        }
        block_9:
        var_f28 = temp_f4_2;
        arg_sp14 = lbl_80387058;
        arg_sp10 = lbl_80387060;
        arg_sp18 = lbl_80387058;
        block_10:
        temp_f2_2 = (lbl_80387064 - arg_sp40) / arg_sp30;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_2 * arg_sp34) + arg_sp44)) {
        goto block_15;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_2 * arg_sp38) + arg_sp48)) {
        goto block_15;
        }
        if (var_f28 > lbl_80387064) {
        goto block_14;
        }
        if (!(var_f28 > temp_f2_2)) {
        goto block_15;
        }
        block_14:
        var_f28 = temp_f2_2;
        arg_sp14 = lbl_80387058;
        arg_sp10 = lbl_80387064;
        arg_sp18 = lbl_80387058;
        block_15:
        if (!(lbl_8038705C < (f32) fabs(arg_sp34))) {
        goto block_26;
        }
        temp_f3_4 = (lbl_80387060 - arg_sp44) / arg_sp34;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f3_4 * arg_sp30) + arg_sp40)) {
        goto block_21;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f3_4 * arg_sp38) + arg_sp48)) {
        goto block_21;
        }
        if (lbl_80387064 < var_f28) {
        goto block_20;
        }
        if (!(var_f28 > temp_f3_4)) {
        goto block_21;
        }
        block_20:
        var_f28 = temp_f3_4;
        arg_sp10 = lbl_80387058;
        arg_sp14 = lbl_80387060;
        arg_sp18 = lbl_80387058;
        block_21:
        temp_f2_3 = (lbl_80387064 - arg_sp44) / arg_sp34;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_3 * arg_sp30) + arg_sp40)) {
        goto block_26;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_3 * arg_sp38) + arg_sp48)) {
        goto block_26;
        }
        if (lbl_80387064 < var_f28) {
        goto block_25;
        }
        if (!(var_f28 > temp_f2_3)) {
        goto block_26;
        }
        block_25:
        var_f28 = temp_f2_3;
        arg_sp10 = lbl_80387058;
        arg_sp14 = lbl_80387064;
        arg_sp18 = lbl_80387058;
        block_26:
        if (!(lbl_8038705C < (f32) fabs(arg_sp38))) {
        goto block_37;
        }
        temp_f3_5 = (lbl_80387060 - arg_sp48) / arg_sp38;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f3_5 * arg_sp30) + arg_sp40)) {
        goto block_32;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f3_5 * arg_sp34) + arg_sp44)) {
        goto block_32;
        }
        if (lbl_80387064 < var_f28) {
        goto block_31;
        }
        if (!(var_f28 > temp_f3_5)) {
        goto block_32;
        }
        block_31:
        var_f28 = temp_f3_5;
        arg_sp10 = lbl_80387058;
        arg_sp14 = lbl_80387058;
        arg_sp18 = lbl_80387060;
        block_32:
        temp_f2_4 = (lbl_80387064 - arg_sp48) / arg_sp38;
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_4 * arg_sp30) + arg_sp40)) {
        goto block_37;
        }
        ((s32)0);
        if (lbl_80387064 != (f32) fabs((temp_f2_4 * arg_sp34) + arg_sp44)) {
        goto block_37;
        }
        if (lbl_80387064 < var_f28) {
        goto block_36;
        }
        if (!(var_f28 > temp_f2_4)) {
        goto block_37;
        }
        block_36:
        var_f28 = temp_f2_4;
        arg_sp10 = lbl_80387058;
        arg_sp14 = lbl_80387058;
        arg_sp18 = lbl_80387064;
        block_37:
        ((s32)0);
        if (var_f28 != M2C_FIELD(arg0, M2C_UNK *, 0)) {
        goto block_39;
block_39:
    if (!(lbl_80387058 > var_f28)) {
        goto block_44;
    }
    if (lbl_80387064 < (f32) fabs(arg_sp40)) {
        goto block_43;
    }
    if (lbl_80387064 < (f32) fabs(arg_sp44)) {
        goto block_43;
    }
    if (!(lbl_80387064 < (f32) fabs(arg_sp48))) {
        goto block_44;
    }
block_43:
    return 0U;
block_44:
    temp_f5_2 = (var_f28 * arg_sp30) + arg_sp40;
    temp_f4_3 = (var_f28 * arg_sp34) + arg_sp44;
    temp_f3_6 = (var_f28 * arg_sp38) + arg_sp48;
    arg_sp20 = temp_f5_2;
    arg_sp24 = temp_f4_3;
    arg_sp28 = temp_f3_6;
    arg_sp20 = temp_f5_2 * temp_f31;
    arg_sp24 = temp_f4_3 * temp_f30;
    arg_sp28 = temp_f3_6 * temp_f29;
    fn_8015D214((s32) arg4);
    fn_8015EA1C((void *) arg1, &arg_sp20, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8((void *) arg2, &arg_sp10);
    M2C_FIELD(arg0, M2C_UNK *, 0) = var_f28;
    if (!(lbl_80387058 > var_f28)) {
        goto block_46;
    }
    return -1U;
block_46:
    return 1U;
}

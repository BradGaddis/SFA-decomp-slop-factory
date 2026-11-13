#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern f32 fn_8001475C();   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_8022BE10;
__declspec(section ".data") extern M2C_UNK lbl_8022BE28;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D1610;
extern s32 lbl_80386000;
extern s32 lbl_80386004;
extern u8 *lbl_80386018;
extern const f32 lbl_80388BC0;
extern const f32 lbl_80388BC8;
extern const f32 lbl_80388BD0;
extern const f32 lbl_80388BE0;
extern const f32 lbl_80388BE4;
extern const f32 lbl_80388BF0;
extern const f32 lbl_80388BF4;
extern const f32 lbl_80388BF8;
extern f32 lbl_80388BFC;
extern f32 lbl_80388C10;
extern f32 lbl_80388C14;
extern const f32 lbl_80388C18;

u32 fn_800A33BC(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_sp98 (*(M2C_UNK *)(sp_frame + 0x78))

    M2C_UNK *var_r6;
    f32 temp_f1;
    f32 var_f1;
    s16 temp_r29_2;
    s32 temp_r29;
    u8 *temp_r5;

    __typeof__(fn_80092E60((u32) M2C_FIELD((var_r6 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), (u32) (s8) M2C_FIELD(arg0, u8 *, 0x365), (u32) &arg_sp98, (u32) (lbl_80386018 + 0x50))) __m2c_bw1;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) != 0) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x100) == 0U) {
            temp_r5 = lbl_80386018 + (arg1 * 4);
            M2C_FIELD(temp_r5, s32 *, 0xC0) = 1;
            fn_8008C92C(arg0 + 0x13C, (u32) &arg_sp50, (u32) &arg_sp30, (u32) &arg_sp20, arg0, 0x40U, 0U, fn_8001475C(&arg_sp98, arg0 + 0x2A4, temp_r5, 1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            var_f1 = -(((arg_sp28 + (arg_sp20 + arg_sp24)) * lbl_80388BD0) - (arg_sp58 + (arg_sp50 + arg_sp54))) / lbl_80388BE0;
            if (var_f1 < lbl_80388BC0) {
                var_f1 = lbl_80388BC0;
            }
            M2C_FIELD(lbl_80386018, f32 *, 0x54) = var_f1;
            fn_8015D1C4();
            fn_8017703C(lbl_80388BC8, lbl_80388BC8, (f32) lbl_80386000 - lbl_80388BE4, (f32) lbl_80386004 - lbl_80388BE4, lbl_80388BC0, lbl_80388BC8);
            fn_8018079C(lbl_80388C10, lbl_80388BF4, lbl_80388C14, lbl_80388C18, lbl_80388BC8, lbl_80388BF0);
            temp_r29 = arg1 * 0xC;
            M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x90) = (f32) M2C_FIELD(arg0, f32 *, 0x13C);
            M2C_FIELD((temp_r29 + lbl_80386018), f32 *, 0x94) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
            M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x98) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
            arg_sp40 = -((lbl_80388BF8 * arg_sp30) - M2C_FIELD(arg0, f32 *, 0x13C));
            arg_sp44 = -((lbl_80388BF8 * arg_sp34) - M2C_FIELD(arg0, f32 *, 0x140));
            arg_sp48 = -((lbl_80388BF8 * arg_sp38) - M2C_FIELD(arg0, f32 *, 0x144));
            fn_801969D8((s32) arg1);
            fn_80196A5C((s32) arg1, (s32) (u32) (u64) fn_80196B20((s32) arg1, arg1 + 0x10100010), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */));
            if ((f32) fabs(arg_sp30) < lbl_80388BFC) {
                if ((f32) fabs(arg_sp38) < lbl_80388BFC) {
                    fn_801800C4((u32) &arg_sp40, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x80));
                    fn_80196A1C((s32) arg1, (s32) &arg_sp40, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x80));
                } else {
                    goto block_7;
                }
            } else {
block_7:
                fn_801800C4((u32) &arg_sp40, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x70));
                fn_80196A1C((s32) arg1, (s32) &arg_sp40, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x70));
            }
            var_r6 = &lbl_8022BE28;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
                var_r6 = &lbl_8022BE10;
            }
            __m2c_bw1 = (fn_80092E60((u32) M2C_FIELD((var_r6 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), (u32) (s8) M2C_FIELD(arg0, u8 *, 0x365), (u32) &arg_sp98, (u32) (lbl_80386018 + 0x50)));
            temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x215) == 0) {
                fn_800134B4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                temp_r29_2 = M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)), s16 *, 2);
                if (temp_r29_2 != 0) {
                    if (fn_80169320((s32) temp_r29_2) != 0) {
                        fn_80011CCC(&lbl_802D1610, &arg_sp68);
                        fn_8015D214((s32) &lbl_802D1610);
                        arg_sp10 = M2C_FIELD(lbl_80386018, s32 *, 0x50);
                        arg_sp14 = M2C_FIELD(lbl_80386018, f32 *, 0x54);
                        arg_sp18 = M2C_FIELD(lbl_80386018, s32 *, 0x58);
                        arg_sp1C = M2C_FIELD(lbl_80386018, s32 *, 0x5C);
                        fn_80162378((void *) temp_r29_2, &arg_sp10);
                    }
                }
            }
            return 1U;
        }
        goto block_15;
    }
block_15:
    return 0U;
}

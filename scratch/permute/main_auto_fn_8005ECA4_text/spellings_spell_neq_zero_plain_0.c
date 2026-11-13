#include "types.h"
extern u32 jumptable_80229190;

f32 fn_80114CD8();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A5B8;
__declspec(section ".data") extern M2C_UNK lbl_80229748;

u32 fn_8005ECA4(u32 arg0) {
    M2C_UNK *var_r4;
    u8 temp_r3;
    u8 *var_r30;

    var_r4 = &lbl_8020A5B8;
    var_r30 = (unsigned char *)(*((u8 *)&lbl_80229748 + (arg0 * 0xC)));
loop_27:
    temp_r3 = M2C_FIELD(var_r30, u8 *, 0);
    if ((s8) temp_r3) {
        if ((u32) (s8) temp_r3 <= 0x18U) {
            switch ((s8) temp_r3) {
            case 1:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_80017958((s32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 2:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_80068420((u32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 3:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_800954EC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1), (u32) (s8) M2C_FIELD(var_r30, u8 *, 2))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 5:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_80019344((u32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 4:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_800715CC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 6:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_800A94D4((s32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 7:
                fn_8005753C((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 8:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_8005EA20((u32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 9:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_800B15AC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 10:
                fn_80107498((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 11:
                fn_80108E94((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 12:
                fn_8010E6B8((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 13:
                fn_80104F84((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 14:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_80114490((u32) M2C_FIELD(var_r30, u8 *, 1))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 15:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_8001F1BC((u32) M2C_FIELD(var_r30, u8 *, 1), (u32) M2C_FIELD(var_r30, u8 *, 2))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 16:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_80020C78((u32) (s8) M2C_FIELD(var_r30, u8 *, 2));
                break;
            case 17:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_801274EC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                break;
            case 18:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_80017064((s32) &jumptable_80229190, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 19:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_BITWISE(f32, fn_8006801C((u32) &jumptable_80229190, (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 21:
                fn_800A94D0();
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 22:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001747C(fn_80114CD8(), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                break;
            case 23:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_80126E4C((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                break;
            case 24:
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8012706C((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
                break;
            }
        }
        var_r30 += 3;
        goto loop_27;
    }
    return (u32) temp_r3;
}

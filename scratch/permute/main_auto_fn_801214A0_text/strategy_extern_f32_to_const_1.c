#include "types.h"

u64 fn_8015D214(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385DCC;
extern const f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern const f32 lbl_8038A7D4;

u32 fn_801214A0(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK *var_r3;
    f32 temp_f31;
    s32 temp_r31;
    s32 var_r29;
    s32 var_r31;
    s32 var_r31_2;
    u32 temp_ret;
    u8 *var_r30;

    temp_r31 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), s32 *, 0xC0);
    fn_8007017C(lbl_80385DCC, 0xCU, temp_r31 + 0x40, lbl_8038A6DC);
    var_r29 = 1;
    var_r30 = (unsigned char *)(temp_r31 + 0xC0);
    do {
        fn_8007017C(lbl_80385DCC, 0xDU, var_r30 + 0x40, lbl_8038A6DC);
        fn_8007017C(lbl_80385DCC, 0xEU, var_r30 + 0x40, lbl_8038A6DC);
        var_r29 += 1;
        var_r30 += 0xC0;
    } while (var_r29 <= 2);
    var_r31 = 3;
    do {
        fn_8007017C(lbl_80385DCC, 0xFU, var_r30 + 0x40, lbl_8038A6DC);
        var_r31 += 1;
        var_r30 += 0xC0;
    } while (var_r31 <= 5);
    var_r31_2 = 0;
    temp_f31 = lbl_8038A6D8;
    do {
        if (M2C_BITWISE(f32, fn_80070990(M2C_FIELD(var_r30, u32 *, 0xA8), (u32) (var_r30 + 0x40), lbl_8038A6DC, M2C_ERROR(/* Read from unset register $f2 */))) > temp_f31) {
            fn_801621B0(0x1F59, (s32) (u32) (u64) fn_801621B0((s32) M2C_FIELD(var_r30, u32 *, 0xA8), (s32) (u32) fn_8015D214(var_r30 + 0x40)));
        }
        var_r31_2 += 1;
        var_r30 += 0xC0;
    } while (var_r31_2 <= 3);
    var_r3 = &lbl_802A2B60;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        temp_ret = fn_80070990(M2C_FIELD(var_r30, u32 *, 0xA8), (u32) (var_r30 + 0x40), lbl_8038A6DC, M2C_ERROR(/* Read from unset register $f2 */));
        var_r3 = (int *)(temp_ret);
        if (M2C_BITWISE(f32, temp_ret) > lbl_8038A6D8) {
            var_r3 = (int *)(fn_801621B0((s32) M2C_FIELD(var_r30, u32 *, 0xA8), (s32) (u32) fn_8015D214(var_r30 + 0x40)));
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_8007017C(lbl_80385DCC, 0x1EU, (u32) (var_r30 + 0x100), lbl_8038A6DC);
        fn_8015D214(var_r30 + 0x100);
        fn_8015D25C(M2C_BITWISE(f32, fn_8015D840(lbl_8038A7D4, lbl_8038A6D8, lbl_8038A6D8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
        var_r3 = (int *)(fn_8006F3A0((s32) lbl_80385DCC, 4, (s32) (var_r30 + 0x1C0), M2C_ERROR(/* Read from unset register $r6 */)));
    }
    return (u32) var_r3;
}

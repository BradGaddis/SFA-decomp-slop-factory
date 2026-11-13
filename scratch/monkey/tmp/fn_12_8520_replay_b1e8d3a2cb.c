#include "types.h"

M2C_UNK fn_8015D214(void *);                        /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_39C;
__declspec(section ".data") extern f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3D8;
__declspec(section ".data") extern f32 lbl_12_rodata_3F0;
__declspec(section ".data") extern f32 lbl_12_rodata_408;
__declspec(section ".data") extern f32 lbl_12_rodata_418;
__declspec(section ".data") extern f32 lbl_12_rodata_41C;
__declspec(section ".data") extern f32 lbl_12_rodata_438;
__declspec(section ".data") extern f32 lbl_12_rodata_43C;
__declspec(section ".data") extern f32 lbl_12_rodata_440;
__declspec(section ".data") extern f32 lbl_12_rodata_444;
__declspec(section ".data") extern f32 lbl_12_rodata_458;

void fn_12_8520(u8 *arg0, s32 arg2) {
    u16 s0;
    f32 *var_r3;
    f32 *var_r3_2;
    f32 temp_f0;
    f32 var_f31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r25;
    s32 var_r25_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r0;
    u8 *temp_r26;
    u8 *var_r26;
    u8 *var_r29;

    temp_r26 = M2C_FIELD(arg0, void **, 0x150);
    var_f31 = fn_80070990(M2C_FIELD(arg0, void **, 0xA8), (s32) (arg0 + 0x40), arg2);
    temp_f0 = M2C_FIELD(temp_r26, f32 *, 0x184);
    if (temp_f0 < var_f31) {
        var_f31 = temp_f0;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((var_f31 != lbl_12_rodata_3B8) && (M2C_FIELD(arg0, u16 *, 0x100) & 0x1000)) {
        fn_8015D214(arg0 + 0x40);
        fn_80019BE0();
        fn_80019A1C(1U, (u32) (u64) fn_80019A1C(0U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        if (lbl_12_rodata_3B8 == M2C_FIELD(arg0, f32 *, 0xE8)) {
            if (lbl_12_rodata_3B8 == M2C_FIELD(temp_r26, f32 *, 0xE8)) {
                fn_80019C50(temp_r26 + 0x190);
                fn_80019808(NULL, temp_r26 + 0x1B8, temp_r26 + 0x1A0);
                fn_80019898();
            } else {
                fn_8012427C((u32) (temp_r26 + 0xE8), (u32) (arg0 + 0x70), lbl_12_rodata_3B8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            }
        } else {
            fn_8012427C((u32) (arg0 + 0xE8), (u32) (arg0 + 0x70), lbl_12_rodata_3B8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        }
        fn_801621B0((s32) M2C_FIELD(arg0, void **, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x161);
        switch ((s8) temp_r0) {                     /* irregular */
        default:
        case 0:
            var_r29 = arg0;
            var_r25 = 0;
            do {
                fn_8015CD34();
                if (var_r25 & 1) {
                    var_r3 = &lbl_12_rodata_3F0;
                } else {
                    var_r3 = &lbl_12_rodata_3D8;
                }
                fn_8015D840((s32) var_r3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                temp_r3 = M2C_FIELD(var_r29, s32 *, 0x158);
                if (temp_r3 != 0) {
                    fn_8015D660((u32) temp_r3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                fn_801621B0(0x16C0, M2C_ERROR(/* Read from unset register $r4 */));
                fn_8015CD98();
                var_r25 += 1;
                var_r29 += 4;
            } while (var_r25 < 2);
            break;
        case 1:
            fn_8015CD34();
            fn_8015D840((s32) &lbl_12_rodata_444, (s32) &lbl_12_rodata_440, (s32) &lbl_12_rodata_408);
            fn_801621B0(0x586, M2C_ERROR(/* Read from unset register $r4 */));
            fn_8015CD98();
            break;
        case 2:
            var_r26 = arg0;
            var_r25_2 = 0;
            do {
                fn_8015CD34();
                if (var_r25_2 & 1) {
                    var_r3_2 = &lbl_12_rodata_418;
                } else {
                    var_r3_2 = &lbl_12_rodata_41C;
                }
                fn_8015D840((s32) var_r3_2, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                temp_ret = fn_801621B0(0x58B, M2C_ERROR(/* Read from unset register $r4 */));
                fn_8015D840(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
                temp_r3_2 = M2C_FIELD(var_r26, s32 *, 0x158);
                if (temp_r3_2 != 0) {
                    fn_8015D660((u32) temp_r3_2, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                fn_801621B0(0x589, M2C_ERROR(/* Read from unset register $r4 */));
                fn_8015CD98();
                var_r25_2 += 1;
                var_r26 += 4;
            } while (var_r25_2 < 2);
            break;
        case 3:
            fn_8015CD34();
            fn_8015D840((s32) &lbl_12_rodata_444, (s32) &lbl_12_rodata_440, (s32) &lbl_12_rodata_408);
            fn_801621B0(0x586, M2C_ERROR(/* Read from unset register $r4 */));
            fn_8015CD98();
            fn_8015CD34();
            fn_8015D840((s32) &lbl_12_rodata_43C, (s32) &lbl_12_rodata_438, (s32) &lbl_12_rodata_3D8);
            temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x158);
            if (temp_r3_3 != 0) {
                fn_8015D660((u32) temp_r3_3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            fn_801621B0(0x16C0, M2C_ERROR(/* Read from unset register $r4 */));
            fn_8015CD98();
            fn_8015CD34();
            fn_8015D840((s32) &lbl_12_rodata_458, (s32) &lbl_12_rodata_39C, (s32) &lbl_12_rodata_3B8);
            fn_801621B0(0x579, M2C_ERROR(/* Read from unset register $r4 */));
            fn_8015CD98();
            break;
        }
        fn_80124254();
        temp_ret_2 = fn_800198B8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        fn_800198B8(temp_ret_2, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
}

#include "types.h"

s32 fn_8006F160(s32, M2C_UNK *);                    /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025F760;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A738;

u32 fn_8011E66C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp8;
    f32 temp_f31;
    s32 temp_r26;
    s32 temp_r27;
    s32 var_r25;
    s32 var_r30;
    s32 var_r3;
    u32 temp_r3;
    u32 temp_r4;
    u32 var_r29;
    u32 var_r31;
    u8 temp_r0;
    u8 temp_r5;
    u8 *var_r27;
    u8 *var_r29_2;

    temp_r27 = M2C_FIELD(arg0, s32 *, 0xC0);
    temp_r26 = fn_8006F160(M2C_FIELD(((u8 *)&lbl_8025F760 + 0x2FC), s32 *, 0x14), &lbl_8025F760) + 1;
    temp_f31 = lbl_8038A6D8;
    var_r29 = arg0;
    var_r25 = 0;
    var_r27 = (unsigned char *)(temp_r27 + (((s8) M2C_FIELD(arg0, u8 *, 0xC4) - temp_r26) * 0xC0));
loop_4:
    if ((var_r25 < temp_r26) != 0) {
        temp_r5 = M2C_FIELD(var_r27, u8 *, 0xB1);
        temp_r0 = ((temp_r5 >> 4U) & 1 & ~2) | ((temp_r5 >> 4U) & 2);
        sp8 = temp_r0;
        if (M2C_BITWISE(f32, fn_80070990(M2C_FIELD(var_r27, u32 *, 0xA8), (u32) (var_r27 + 0x40), *((u8 *)&lbl_8025F760 + ((s8) temp_r0 * 4)), M2C_ERROR(/* Read from unset register $f2 */))) > temp_f31) {
            fn_8015D214(var_r27 + 0x40);
            fn_801621B0(0x128B, (s32) (u32) (u64) fn_8015D840(lbl_8038A738 * M2C_FIELD(var_r29, f32 *, 0xF8), lbl_8038A6D8, lbl_8038A6D8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        }
        var_r29 += 4;
        var_r25 += 1;
        var_r27 += 0xC0;
        goto loop_4;
    }
    var_r31 = arg0;
    var_r29_2 = (u8 *)&lbl_8025F760 + 0x344;
    var_r30 = 0;
    do {
        fn_8015D1C4();
        temp_r4 = (u32) (u64) fn_8015D840(M2C_FIELD(var_r29_2, f32 *, 0), M2C_FIELD(var_r29_2, f32 *, 4), M2C_FIELD(var_r29_2, f32 *, 8), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        var_r3 = 0x11B0;
        if ((s32) M2C_FIELD(var_r31, u8 *, 0xE0) == 5) {
            var_r3 = 0x11B1;
        }
        temp_r3 = fn_801621B0(var_r3, (s32) temp_r4);
        var_r30 += 1;
        var_r31 += 0x14;
        var_r29_2 += 0xC;
    } while (var_r30 < 2);
    return temp_r3;
}

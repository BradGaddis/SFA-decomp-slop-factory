#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8011FBC8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8025F7E4;
extern "C" const f32 lbl_8038A6E0;

extern "C" void fn_8011FA4C(u32 arg0, u32 arg1) {
    f32 temp_f0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r27;
    s32 var_r30;
    u32 var_r29;
    void *temp_r25;
    void *temp_r4;
    u8 *var_r31;

    var_r30 = 0;
    var_r29 = 0;
    var_r27 = 0;
    var_r31 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
loop_12:
    if (var_r30 < 0x14) {
        temp_r3 = M2C_FIELD(var_r31, s32 *, 0xA8);
        temp_r25 = (u8 *)&lbl_8025F7E4 + (var_r30 * 0x14);
        switch (temp_r3) {                          /* switch 1 */
        case 0x1A11:                                /* switch 1 */
            fn_8011FBC8(arg0, (u32) var_r31, var_r29, 1U);
            temp_f0 = M2C_FIELD(arg0 + (var_r27 + 0xD8), M2C_UNK *, 0);
            var_r29 += 1;
            var_r27 += 0x14;
            M2C_FIELD(var_r31, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r25, f32 *, 0xC) - temp_f0);
            break;
        case 0x1A12:                                /* switch 1 */
        case 0x1A15:                                /* switch 1 */
        case 0x1A18:                                /* switch 1 */
        case 0x1A1B:                                /* switch 1 */
            fn_8011FBC8(arg0, (u32) var_r31, var_r29, 0U);
            temp_r4 = (void *) (arg0 + var_r27);
            M2C_FIELD(var_r31, f32 *, 0x84) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0xC)) - M2C_FIELD(temp_r4, f32 *, 0xD8));
            temp_r3_2 = M2C_FIELD(var_r31, s32 *, 0x168);
            switch (temp_r3_2) {                    /* switch 2 */
            case 0x1A14:                            /* switch 2 */
            case 0x1A15:                            /* switch 2 */
            case 0x1A17:                            /* switch 2 */
            case 0x1A18:                            /* switch 2 */
            case 0x1A1A:                            /* switch 2 */
            case 0x1A1B:                            /* switch 2 */
                break;
            case 0x1A1C:                            /* switch 2 */
                M2C_FIELD(var_r31, f32 *, 0x148) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0x24)) + M2C_FIELD(temp_r4, f32 *, 0xD4));
                break;
            case 0x1A13:                            /* switch 2 */
                M2C_FIELD(var_r31, f32 *, 0x148) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0x24)) - M2C_FIELD(temp_r4, f32 *, 0xD4));
                break;
            case 0x1A16:                            /* switch 2 */
                M2C_FIELD(var_r31, f32 *, 0x140) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0x1C)) - M2C_FIELD(temp_r4, f32 *, 0xD4));
                break;
            case 0x1A19:                            /* switch 2 */
                M2C_FIELD(var_r31, f32 *, 0x140) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0x1C)) + M2C_FIELD(temp_r4, f32 *, 0xD4));
                break;
            }
            var_r30 += 2;
            var_r29 += 1;
            var_r27 += 0x14;
            M2C_FIELD(var_r31, f32 *, 0x204) = (f32) ((lbl_8038A6E0 * M2C_FIELD(temp_r25, f32 *, 0x34)) + M2C_FIELD(temp_r4, f32 *, 0xD0));
            var_r31 += 0x180;
            break;
        }
        var_r30 += 1;
        var_r31 += 0xC0;
        goto loop_12;
    }
}

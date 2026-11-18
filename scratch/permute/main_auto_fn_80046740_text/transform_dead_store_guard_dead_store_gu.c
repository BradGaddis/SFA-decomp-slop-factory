#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227410;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern volatile f32 lbl_803876AC;

u32 fn_80046740(u32 arg0) {
    u16 s0;
    M2C_UNK sp28;
    f32 sp20;
    u32 b0;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r3;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 var_r7;
    M2C_UNK sp1C;

    var_r3 = &lbl_80227410;
    if (((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) && ((u8) M2C_FIELD(arg0, u8 *, 0x157) != 0)) {
        sp8 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
        spA = (s16) M2C_FIELD(arg0, s32 *, 0x94);
        spC = (s16) M2C_FIELD(arg0, s32 *, 0x98);
        fn_8001295C((s32) &sp28, (s32) &sp8, (s32) *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC)));
        fn_800131C4(&sp1C, (u8 *)&lbl_80227410 + 0x8C, &sp28);
        fn_8015E874(&sp1C, arg0 + 0x80, &sp1C);
        sp10 = lbl_803876A8;
        *((s32 *) &sp14) = lbl_803876A8;
        sp18 = lbl_803876AC;
        fn_800131C4(&sp10, &sp10, &sp28);
        if (M2C_FIELD(arg0, u16 *, 0x132) & 4) {
            if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                var_r7 = 0x1E;
                if ((s32) M2C_FIELD(arg0, s32 *, 0x208) == 0) {
                    var_f1 = sp20;
                    sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x8C), f32 *, 4);
                } else {
                    var_f1 = sp20;
                    sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0xB0), f32 *, 4);
                }
            } else {
                var_r7 = 0x15;
                if ((s32) M2C_FIELD(arg0, s32 *, 0x208) == 0) {
                    var_f1 = sp20;
                    sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x8C), f32 *, 4);
                } else {
                    var_f1 = sp20;
                    sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x98), f32 *, 4);
                }
            }
        } else if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x208);
            switch (temp_r0) {                      /* switch 1; irregular */
            default:                                /* switch 1 */
                var_f1 = sp20;
                var_r7 = 0x19;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x8C), f32 *, 4);
                break;
            case 1:                                 /* switch 1 */
                var_f1 = sp20;
                var_r7 = 0x1A;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0xB0), f32 *, 4);
                break;
            case 2:                                 /* switch 1 */
                var_f1 = sp20;
                var_r7 = 0x1C;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0xB0), f32 *, 4);
                break;
            }
        } else {
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x208);
            switch (temp_r0_2) {                    /* switch 2; irregular */
            default:                                /* switch 2 */
                var_f1 = sp20;
                var_r7 = 0x10;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x8C), f32 *, 4);
                break;
            case 1:                                 /* switch 2 */
                var_f1 = sp20;
                var_r7 = 0x11;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x98), f32 *, 4);
                break;
            case 2:                                 /* switch 2 */
                var_f1 = sp20;
                var_r7 = 0x13;
                sp20 = var_f1 + M2C_FIELD(((u8 *)&lbl_80227410 + 0x98), f32 *, 4);
                break;
            }
        }
        var_r3 = (int *)(fn_800335CC(arg0, arg0 + 0x20C, (u32) &sp1C, (u32) &sp10, var_r7, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        M2C_FIELD(arg0, f32 *, 0x230) = (f32) M2C_FIELD(arg0, f32 *, 0x210);
        M2C_FIELD(arg0, f32 *, 0x234) = (f32) M2C_FIELD(arg0, f32 *, 0x214);
        if (M2C_FIELD(arg0, f32 *, 0x234)) M2C_FIELD(arg0, f32 *, 0x238) = (f32) M2C_FIELD(arg0, f32 *, 0x218);
    }
    return (u32) var_r3;
}

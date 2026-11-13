#include "types.h"


extern "C" {
extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;
extern void (*lbl_80385E40)(void *, s32, s32, s32, s32);
extern const f32 lbl_80387DE8;

u32 fn_8006BBE4(u32 arg0, u32 arg1, arg_sp0 * void, s16 arg_sp10, M2C_UNK arg_sp20) {
    u32 temp_r0;
    u32 var_r3;

    var_r3 = arg0;
    *(sp + (-0x70 - ((s32) sp & 0xF))) = sp;
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    if ((s32) var_r3 != 2) {
        if ((s32) var_r3 < 2) {
            return var_r3;
        }
        if ((s32) var_r3 < 4) {
            if ((s32) arg1 != 0x4C) {
                return var_r3;
            }
            lbl_80385E40 = fn_8006DA6C;
            var_r3 = fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            /* Duplicate return node #13. Try simplifying control flow for better match */
            return var_r3;
        }
        /* Duplicate return node #13. Try simplifying control flow for better match */
        return var_r3;
    }
    temp_r0 = arg1 - 0x26;
    if (temp_r0 <= 0x15U) {
        var_r3 = (u32) &jumptable_8022A708;
        switch (*((u32) (u8 *)&jumptable_8022A708 + (4 * temp_r0))) { /* unable to parse jump table */
        case 7:
        case 9:
        case 10:
        case 11:
        case 19:
        case 20:
        case 21:
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            arg_sp10 = 0;
            arg_sp10 = -0x8000;
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
        case 0:
            arg_sp10 = 0;
            arg_sp10 = (s16) ((s32) lbl_80385DE4 >> 4);
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
        case 1:
            arg_sp10 = 0;
            arg_sp14 = 0;
            arg_sp10 = (s16) ((s32) -lbl_80385DE4 >> 4);
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
        }
    } else {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        return var_r3;
    }
}
}

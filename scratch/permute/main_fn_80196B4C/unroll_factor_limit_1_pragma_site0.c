#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80296F80;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 (*lbl_80386B84)(void *, s32, M2C_UNK *);
extern s32 lbl_80386B88;

u32 fn_80196B4C(u32 arg0, u32 arg1) {
    u32 var_r3;
    void *__restrict temp_r3;
    void *__restrict temp_r4;
    u32 b0;

    var_r3 = arg0;
    switch ((s32) arg1) {                           /* irregular */
    case -6:
    case 0:
        temp_r3 = (u8 *)&lbl_80336E20 + (var_r3 * 0xA040);
        M2C_FIELD(temp_r3, s16 *, 0x30) = 1;
        M2C_FIELD(temp_r3, s8 *, 0xC) = 2;
        return (u32) temp_r3;
    case -13:
        temp_r4 = (u8 *)&lbl_80336E20 + (var_r3 * 0xA040);
        M2C_FIELD(temp_r4, s8 *, 0xA) = 1;
        M2C_FIELD(temp_r4, s16 *, 0x30) = 0;
        if (((u32 (*)(void *, s32, M2C_UNK *)) lbl_80386B84) != NULL) {
            return lbl_80386B84((u8 *)&lbl_80296F80 + (var_r3 * 8), lbl_80386B88, &lbl_80296F80);
        }
        case -2:
        M2C_FIELD(((u8 *)&lbl_80336E20 + (var_r3 * 0xA040)), s8 *, 9) = 1;
        if ((s32) arg1 == -5) {
        case -5:
            M2C_FIELD(((u8 *)&lbl_80336E20 + (var_r3 * 0xA040)), s8 *, 7) = 1;
        }
    default:
        if (((u32 (*)(void *, s32, M2C_UNK *)) lbl_80386B84) != NULL) {
            var_r3 = lbl_80386B84((u8 *)&lbl_80296F80 + (var_r3 * 8), lbl_80386B88, &lbl_80296F80);
        }
        /* Duplicate return node #15. Try simplifying control flow for better match */
        }
}

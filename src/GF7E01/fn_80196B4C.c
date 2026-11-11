#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80296F80;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 (*lbl_80386B84)(void *, s32, M2C_UNK *);
extern s32 lbl_80386B88;

u32 fn_80196B4C(u32 arg0, u32 arg1) {
    u8 *p;
    u32 (*fn)(void *, s32, M2C_UNK *);

    switch ((s32) arg1) {
    case -6:
    case 0:
        p = (u8 *) &lbl_80336E20 + (arg0 * 0xA040);
        *(s16 *) (p + 0x30) = 1;
        *(s8 *) (p + 0xC) = 2;
        return (u32) p;
    case -13:
        p = (u8 *) &lbl_80336E20 + (arg0 * 0xA040);
        *(s8 *) (p + 0xA) = 1;
        *(s16 *) (p + 0x30) = 0;
        fn = lbl_80386B84;
        if (fn != NULL) {
            return fn((u8 *) &lbl_80296F80 + (arg0 * 8), lbl_80386B88, &lbl_80296F80);
        }
        break;
    default:
        if ((s32) arg1 == -2) {
            *((u8 *) &lbl_80336E20 + (arg0 * 0xA040) + 9) = 1;
        }
        if ((s32) arg1 == -5) {
            *((u8 *) &lbl_80336E20 + (arg0 * 0xA040) + 7) = 1;
        }
        fn = lbl_80386B84;
        if (fn != NULL) {
            return fn((u8 *) &lbl_80296F80 + (arg0 * 8), lbl_80386B88, &lbl_80296F80);
        }
        break;
    }
}

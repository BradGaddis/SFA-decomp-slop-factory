#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80296F80;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 (*lbl_80386B84)(void *, s32, s32);
extern volatile s32 lbl_80386B88;

u32 fn_80196C84(u32 arg0, s32 arg1) {
    s32 ofs;
    u8 *base;
    u32 ret;

    ofs = arg0 * 0xA040;
    base = (u8 *)&lbl_80336E20 + ofs;
    base[0xC] = 0;

    if (arg1 == 0) {
        base[0xA] = 1;
        base[8] = 0;
        base[9] = 0;
        base[7] = 0;
        fn_8014FAAC(arg0, (u32)(base + 0x28), (u32)(base + 0x2C));
        ret = fn_801551DC(arg0, (u32)(base + 0x18));
        if (lbl_80386B84 == NULL) {
            return ret;
        }
        return lbl_80386B84((u8 *)&lbl_80296F80 + arg0 * 8, lbl_80386B88, arg0 * 8);
    }

    if (arg1 == -6) {
        base[8] = 1;
    }
    if (arg1 == -5) {
        *((u8 *)&lbl_80336E20 + ofs + 7) = 1;
    }
    if (lbl_80386B84 == NULL) {
        return arg0;
    }
    return lbl_80386B84((u8 *)&lbl_80296F80 + arg0 * 8, lbl_80386B88, arg0 * 8);
}

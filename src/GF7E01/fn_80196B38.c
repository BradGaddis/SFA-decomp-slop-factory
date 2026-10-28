#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_80336728;
u32 fn_80196B38(u32 arg0, u32 arg1) {
    *(u32 *) ((u8 *) &lbl_80336728 + (arg0 * 0x120)) = arg1;
    return (u32) &lbl_80336728;
}

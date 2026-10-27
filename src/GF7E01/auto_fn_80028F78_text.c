#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
u32 fn_8003CE84(u32, u32);


u32 fn_80028F78(u32 arg0) {
    u32 v = arg0;
    u8 t;

    if (*(u16 *)((u8 *)v + 8) != 0) {
        t = *(u8 *)((u8 *)&lbl_802A2B60 + 0x142);
        if (t == 2 || t == 8) {
            v = fn_8003CE84((u32)&lbl_802B2900, v);
        }
    }
    return v;
}

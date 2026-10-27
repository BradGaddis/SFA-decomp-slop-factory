#include "types.h"

typedef struct {
    u8 pad[0x2A];
    s16 f2A;
    u8 pad2[0x38 - 0x2C];
} S;

extern S lbl_802D94D0[];

u32 fn_800FE768(u32 arg0, u32 arg1) {
    if ((s32) arg0 < 0 || (s32) arg0 >= 4) {
        return arg0;
    }
    *(s16 *) ((u8 *) &lbl_802D94D0[arg0] + 0x2A) = 1;
    return (u32) &lbl_802D94D0[arg0];
}

#include "types.h"

extern s16 lbl_80385D80;
__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern s16 lbl_802B8270[];

void fn_80067728(void) {
    s32 n = lbl_80385D80;
    s16 *t = lbl_802B8270;
    while (n-- > 0) {
        u8 *p = (u8 *) &lbl_802B3A70 + *t++ * 0x24;
        *(s16 *) (p + 0x1A) = *(s16 *) (p + 0x1E);
    }
}

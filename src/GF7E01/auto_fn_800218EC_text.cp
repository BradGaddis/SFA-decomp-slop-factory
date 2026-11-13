#include "types.h"

extern "C" M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
extern u8 lbl_80223B40[];
extern u8 lbl_802A6580[];
typedef struct { u8 b0; u8 b1; } S85C90;
extern S85C90 lbl_80385C90;

extern "C" void fn_800218EC(void) {
    s32 i;

    memset(lbl_802A6580, 0, 0x1e);
    for (i = 0; i < 0x1e; i++) {
        if (lbl_80223B40[i * 0xe + 2] & 4) {
            lbl_802A6580[i] = 1;
        }
    }
    if (lbl_80385C90.b1 == 2) {
        lbl_802A6580[0x19] = 0;
        lbl_802A6580[0x1a] = 0;
    }
}

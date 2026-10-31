#include "types.h"

extern "C" {

extern u32 lbl_802D2878[];
extern void fn_801818A4(void);
extern u32 fn_8017528C(void);

void fn_800D6C24(void) {
    fn_801818A4();
    u32 off = lbl_802D2878[1] * 8;
    u32 t = fn_8017528C();
    u32* p = (u32*)((u8*)lbl_802D2878 + off);
    p[3] = t - p[2];
    lbl_802D2878[0] |= 1u << lbl_802D2878[1];
    lbl_802D2878[1]++;
}

}

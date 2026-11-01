#include "types.h"
extern u8 *lbl_80386340;
extern void fn_801048E8(s32, u8);
extern void fn_800FCD20(s32, u8);
extern void fn_80101CE0(s32, u8);
void fn_80101F78(s32 idx, u8 val) {
    if (lbl_80386340 == 0 || idx < 0 || idx >= 4) return;
    lbl_80386340[idx + 0x90] = val;
    fn_801048E8(idx, val);
    fn_800FCD20(idx, val);
    fn_80101CE0(idx, val);
}

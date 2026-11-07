#include "types.h"

void fn_800D5908(u32, u32 *, s32);
void fn_800D4BA4(u32);
extern const f32 lbl_80389718;
extern const f32 lbl_80385DF4;
extern const u32 lbl_80389700;

void fn_800E8FBC(u32 self) {
    u8 buf[8];

    *(u32 *) (buf + 0) = lbl_80389700;
    *(u8 *) (buf + 3) = (u8) (s32) (lbl_80389718 * lbl_80385DF4);
    *(u32 *) (buf + 4) = *(u32 *) (buf + 0);
    fn_800D5908(self, (u32 *) (buf + 4), -1);
    fn_800D4BA4(self);
}

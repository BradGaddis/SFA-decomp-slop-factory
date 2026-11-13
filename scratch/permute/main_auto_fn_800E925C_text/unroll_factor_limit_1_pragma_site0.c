#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_803855A8;
extern const f32 lbl_80389728;
extern f32 lbl_8038972C;
extern const f32 lbl_80389730;

void fn_800E925C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
extern void fn_800E9368(void);
    M2C_FIELD(arg0, void (**)(), 0x20) = fn_800E9368;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (lbl_803855A8 * (lbl_80389730 + ((lbl_8038972C * (f32) fn_801F9500()) / lbl_80389728)));
    fn_801F9500();
    fn_800D59A0((void *) arg0, 0, 0, 0);
    fn_800D5B80((void *) arg0, (s32) (u32) (u64) fn_801F9500());
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFEFF);
}

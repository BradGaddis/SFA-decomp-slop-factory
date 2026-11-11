#include "types.h"

s32 fn_801F9500(void);
void fn_800E9368(void);
void fn_800D59A0(void *, s32, f32, f32);
void fn_800D5B80(void *, f32);

extern f32 lbl_803855A8;
extern f32 lbl_80389728;
extern f32 lbl_8038972C;
extern f32 lbl_80389730;
extern f32 lbl_80389734;
extern f32 lbl_80389748;
extern f32 lbl_80389708;

void fn_800E925C(u32 arg0) {
    f32 t;

    M2C_FIELD(arg0, void **, 0x20) = (void *) fn_800E9368;
    M2C_FIELD(arg0, f32 *, 0xE8) = lbl_803855A8 * (lbl_80389730 + ((lbl_8038972C * (f32) fn_801F9500()) / lbl_80389728));
    t = lbl_80389748 + ((lbl_80389734 * (f32) fn_801F9500()) / lbl_80389728);
    fn_800D59A0((void *) arg0, 0, t, lbl_80389734 + t);
    fn_800D5B80((void *) arg0, lbl_80389708 + ((lbl_8038972C * (f32) fn_801F9500()) / lbl_80389728));
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) ((u32) M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFEFFU);
}

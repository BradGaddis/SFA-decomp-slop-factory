#include "types.h"

extern f32 fn_80020650();                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227490;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_803851E8;
extern u8 *lbl_80385B10;
extern f32 lbl_80385B18;
extern const f32 lbl_803876E0;
extern const f32 lbl_803876FC;
extern const f32 lbl_80387700;
extern f32 lbl_80387704;

void fn_80047394(u32 arg0, f32 farg0) {
    M2C_UNK sp34;
    f32 sp28;
    s16 spA;
    f32 sp10;
    s16 spC;
    M2C_UNK sp1C;
    s16 sp8;
    f32 temp_f1;
    u8 *sp2C;
    f32 temp_f1_3;
    f32 temp_f2;

    u8 *sp14;
    f32 temp_f1_2;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        /* add `extern f32 fn_80020650(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_80020650(arg0 + 0x80, lbl_80385B10 + 0x100);
        if (temp_f1 < lbl_803876E0) {
            M2C_FIELD(arg0, s8 *, 0x15B) = 0;
            return;
        }
        if (temp_f1 < lbl_803876FC) {
            M2C_FIELD(arg0, s8 *, 0x15B) = 1;
            return;
        }
        M2C_FIELD(arg0, s8 *, 0x15B) = 2;
        return;
    }
    fn_8015D1C4();
    fn_8015EB54((u32) &sp28, arg0 + 0x80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    sp8 = (s16) M2C_FIELD(lbl_80385B10, s32 *, 0x50);
    spA = (s16) M2C_FIELD(lbl_80385B10, s32 *, 0x54);
    spC = (s16) M2C_FIELD(lbl_80385B10, s32 *, 0x58);
    fn_8001295C((s32) &sp34, (s32) &sp8, (s32) *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC)));
    fn_800131C4(&sp1C, &lbl_80227490, &sp34);
    fn_8015E874(&sp1C, arg0 + 0x80, &sp1C);
    fn_8015EB54((u32) &sp10, (u32) &sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
  temp_f2 = sp10 - sp28;
     temp_f1_2 = lbl_80385B18 * (sp14 - sp2C);
    temp_f1_3 = (temp_f2 * temp_f2) + (temp_f1_2 * temp_f1_2);
    if (temp_f1_3 > lbl_80387700) {
        M2C_FIELD(arg0, s8 *, 0x15B) = 0;
        return;
    }
    if (temp_f1_3 > lbl_80387704) {
        M2C_FIELD(arg0, s8 *, 0x15B) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x15B) = 2;
}

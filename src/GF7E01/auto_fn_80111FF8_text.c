#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A380;
extern const f32 lbl_8038A3B4;
extern f32 lbl_8038A3FC;
void fn_80111FF8(void *__restrict arg0) {
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) M2C_FIELD(&lbl_802A2B60, f32 *, 0x164);
    M2C_FIELD(arg0, u32 *, 0x228) = (u32) ((s32) M2C_FIELD(arg0, f32 *, 0x220) / 60);
    M2C_FIELD(arg0, s32 *, 0x22C) = (s32) ((s32) M2C_FIELD(arg0, f32 *, 0x220) - (M2C_FIELD(arg0, u32 *, 0x228) * 0x3C));
    M2C_FIELD(arg0, s32 *, 0x230) = (s32) (lbl_8038A3B4 * (M2C_FIELD(arg0, f32 *, 0x220) - (f32) (s32) ((s32) M2C_FIELD(arg0, s32 *, 0x22C) + ((s32) M2C_FIELD(arg0, u32 *, 0x228) * 0x3C))));
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10)) {
        if (((s32) M2C_FIELD(arg0, u32 *, 0x228) == 0) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(arg0, f32 *, 0x234) + lbl_80385B08);
            var_f1 = M2C_FIELD(arg0, f32 *, 0x234);
            if (var_f1 > lbl_8038A3FC) { var_f1 = lbl_8038A380; }
            M2C_FIELD(arg0, f32 *, 0x234) = var_f1;
            M2C_FIELD(arg0, f32 *, 0x238) = (f32) (M2C_FIELD(arg0, f32 *, 0x238) + lbl_80385B08);
            var_f1_2 = M2C_FIELD(arg0, f32 *, 0x238);
            if (var_f1_2 > lbl_8038A3FC) { var_f1_2 = lbl_8038A380; }
            M2C_FIELD(arg0, f32 *, 0x238) = var_f1_2;
            M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (M2C_FIELD(arg0, f32 *, 0x23C) + lbl_80385B08);
            var_f1_3 = M2C_FIELD(arg0, f32 *, 0x23C);
            if (var_f1_3 > lbl_8038A3FC) { var_f1_3 = lbl_8038A380; }
            M2C_FIELD(arg0, f32 *, 0x23C) = var_f1_3;
        }
        if (((s32) M2C_FIELD(arg0, u32 *, 0x228) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x22C) < 0xF)) {
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + (lbl_80385AFC * 0xA));
        }
    }
}

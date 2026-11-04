#include "types.h"

s16 fn_80091020(s16, f32);
s16 fn_80091E9C(s32, s32, s32, f32, f32, void *);
f32 fn_80066520(void *, void *, s32, s32);

extern const f32 lbl_80388628;
extern const f32 lbl_8038862C;
extern const f32 lbl_80388630;
extern const f32 lbl_80388634;
extern const f32 lbl_80388638;
extern u8 lbl_8029B2F0[];

void fn_800924A4(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x38) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x38), lbl_80388628);
}

void fn_800924DC(void *arg0) {
    u8 buf[0x40];
    f32 t;

    if (M2C_FIELD(arg0, s16 *, 0x3A) > 0) {
        M2C_FIELD(arg0, s16 *, 0x3A) -= 1;
        return;
    }
    t = fn_80066520(lbl_8029B2F0, buf, 0, 0x200);
    t = M2C_FIELD(lbl_8029B2F0, f32 *, 4) - t;
    if (t < lbl_8038862C && t > lbl_80388630) {
        if (M2C_FIELD(buf, s16 *, 6) == 4) {
            if (M2C_FIELD(arg0, s16 *, 0x38) < 0) {
                M2C_FIELD(arg0, s16 *, 0x38) =
                    fn_80091E9C(0xA9, 0, 0, lbl_80388634, lbl_80388628, arg0);
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x38) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x38), lbl_80388638);
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0x38) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x38), lbl_80388638);
    }
}

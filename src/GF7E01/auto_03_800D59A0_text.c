#include "types.h"

extern f32 lbl_8038946C;
extern const f32 lbl_80389474;

void fn_800D59A0(void *arg0, s32 arg1, f32 farg0, f32 farg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        if (farg0 < lbl_8038946C) {
            M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) & 0xFC);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) | 2);
        M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (farg0 + M2C_FIELD(arg0, f32 *, 0x50));
        if (lbl_80389474 == M2C_FIELD(arg0, f32 *, 0x1B8)) {
            M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) & 0xFFFFFFFB);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) | 4);
        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) (farg1 + M2C_FIELD(arg0, f32 *, 0x50));
        return;
    case 1:
        if (farg0 < lbl_8038946C) {
            M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) & 0xFFFFFFCF);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) | 0x10);
        M2C_FIELD(arg0, u8 *, 0x1AB) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AB) & 0xFFFFFF9F);
        M2C_FIELD(arg0, f32 *, 0x1BC) = farg0;
        M2C_FIELD(arg0, f32 *, 0x1C0) = farg1;
        return;
    }
}

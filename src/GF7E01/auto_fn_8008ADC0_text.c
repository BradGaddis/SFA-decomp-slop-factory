#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802BD060;
__declspec(section ".data") extern M2C_UNK lbl_802BD080;
__declspec(section ".data") extern f32 lbl_802C0358[];
__declspec(section ".data") extern f32 lbl_802C0364[];
extern s32 lbl_80385190;
extern u8 *lbl_80385DD0;
extern M2C_UNK lbl_80385ED0;
extern f32 lbl_80385ED4;
extern f32 lbl_80385ED8;
extern s16 lbl_80385EDC;
extern const f32 lbl_803884C4;

typedef struct {
    u8 pad[0x3C];
    f32 v;
} Sub;

void fn_8008ADC0(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 *var_r4;
    f32 temp_f2;
    f32 var_f3;
    u32 temp_ret;
    u8 *row;

    fn_8008C328(lbl_80385190 + 0x50, lbl_80385190 + 0x44, (u32) &lbl_80385ED4,
                (u32) &lbl_80385ED8, (u32) &lbl_802C0358, 0, (u32) &lbl_80385ED0,
                0x7FFU, farg0, farg1, farg2);
    if (lbl_80385DD0 != NULL && fn_8003FC38() != 0) {
        row = lbl_80385DD0 + fn_8003FC38() * 4;
        var_f3 = lbl_803884C4 / ((Sub *) row)->v;
    } else {
        var_f3 = lbl_803884C4;
    }
    temp_f2 = (var_f3 * ((f32 *) &lbl_802BD060)[arg0]) + ((f32 *) &lbl_802BD080)[arg0];
    lbl_80385ED4 *= temp_f2;
    lbl_80385ED8 *= temp_f2;
    if (lbl_80385DD0 != NULL) {
        var_r4 = (f32 *) M2C_FIELD(lbl_80385DD0, u32 *, 0x1C);
        lbl_802C0364[0] = var_r4[0];
        lbl_802C0364[1] = var_r4[1];
        lbl_802C0364[2] = var_r4[2];
        lbl_80385EDC = M2C_FIELD(var_r4, s16 *, 0x10);
    } else {
        lbl_802C0364[0] = lbl_802C0358[0];
        lbl_802C0364[1] = lbl_802C0358[1];
        lbl_802C0364[2] = lbl_802C0358[2];
        lbl_80385EDC = 0;
    }
    fn_8016255C(lbl_80385EDC, lbl_80385ED4, lbl_80385ED8);
    fn_801625C0((s32) &lbl_802C0358, lbl_802C0358[0], lbl_802C0358[1], lbl_802C0358[2]);
    temp_ret = fn_80176098((s32) &lbl_802C0364, lbl_802C0364[0], lbl_802C0364[1], lbl_802C0364[2], lbl_803884C4);
    fn_801761A8(temp_ret, lbl_803884C4);
    fn_80176218(3);
    fn_80162610(1);
}

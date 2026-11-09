#include "types.h"

extern void fn_8018AA20(void);
extern s32 lbl_80385F2C;
extern u8 lbl_802C07B0[];

void fn_8009040C(void) {
    register s32 var_ctr;
    register u8 *var_r3;

    lbl_80385F2C = 0;
    fn_8018AA20();
    var_r3 = lbl_802C07B0;
    for (var_ctr = 0x10; var_ctr != 0; var_ctr--) {
        M2C_FIELD(var_r3, s16 *, 0x24) = 0;
        M2C_FIELD(var_r3, s16 *, 0x98) = 0;
        M2C_FIELD(var_r3, s16 *, 0x10C) = 0;
        M2C_FIELD(var_r3, s16 *, 0x180) = 0;
        M2C_FIELD(var_r3, s16 *, 0x1F4) = 0;
        M2C_FIELD(var_r3, s16 *, 0x268) = 0;
        M2C_FIELD(var_r3, s16 *, 0x2DC) = 0;
        M2C_FIELD(var_r3, s16 *, 0x350) = 0;
        var_r3 += 0x3A0;
    }
}

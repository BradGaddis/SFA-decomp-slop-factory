#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC9A0;
extern const f32 lbl_8038AEE4;

u32 fn_80181630(u32 arg0, f32 farg0) {
    f32 var_f1;
    void *temp_r3;

    var_f1 = farg0;
    if (var_f1 > lbl_8038AEE4) {
        var_f1 = lbl_8038AEE4;
    }
    temp_r3 = (void *) &lbl_802FC9A0;
    temp_r3 = (void *) ((u8 *) temp_r3 + (arg0 * 0x48));
    M2C_FIELD(temp_r3, f32 *, 0x3C) = var_f1;
    return (u32) temp_r3;
}

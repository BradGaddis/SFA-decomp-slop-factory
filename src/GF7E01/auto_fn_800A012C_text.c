#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802350C0;
extern const f32 lbl_80388AAC;
extern const M2C_UNK lbl_80388AF8;
extern M2C_UNK lbl_80388AFC;
extern M2C_UNK lbl_80388B04;

u32 fn_800A012C(s32 arg0) {
    return fn_800A03A4(&lbl_802350C0, &lbl_80388AF8,
                       (s8) arg0 != 0 ? &lbl_80388AFC : &lbl_80388B04, 0,
                       lbl_80388AAC);
}

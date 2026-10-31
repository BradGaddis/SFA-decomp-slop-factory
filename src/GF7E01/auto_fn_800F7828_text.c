#include "types.h"

u32 fn_80104F68();
u32 fn_80104F50(u32);
void *fn_8003D1D4(void *, u32, u32, u32);
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
void fn_800F842C();
void fn_800F8328();
void fn_800F78DC();
void fn_800F7914(void *);

void fn_800F7828(u32 arg0, u32 arg1) {
    u8 *obj;

    obj = fn_8003D1D4(&lbl_802B2900, arg0, -1U, 0x400U);
    if (obj != NULL) {
        M2C_FIELD(obj, u16 *, 0xE) = 0x2B0;
        M2C_FIELD(obj, u32 *, 0x120) = (u32) ((u8 *) fn_80104F68() + (arg1 << 7));
        M2C_FIELD(obj, u32 *, 0x124) =
            fn_80104F50(M2C_FIELD(M2C_FIELD(obj, u32 *, 0x120), u32 *, 4));
        M2C_FIELD(obj, void **, 0x20) = (void *) fn_800F842C;
        M2C_FIELD(obj, void **, 0x2C) = (void *) fn_800F8328;
        M2C_FIELD(obj, void **, 0x28) = (void *) fn_800F78DC;
        fn_800F7914(obj);
        M2C_FIELD(obj, u16 *, 6) = (u16) (M2C_FIELD(obj, u16 *, 6) | 1);
    }
}

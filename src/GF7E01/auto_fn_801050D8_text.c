#include "types.h"

void fn_8010518C();
void fn_8010555C();
void fn_80105644();
void fn_801051C4(void *);
u32 fn_80104F68();
u32 fn_80104F50(u32);
void *fn_8003D1D4(void *, u32, u32, u32);
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_801050D8(u32 arg0, u32 arg1) {
    u8 *obj;

    obj = fn_8003D1D4(&lbl_802B2900, arg0, -1U, 0x400U);
    if (obj != NULL) {
        M2C_FIELD(obj, u16 *, 0xE) = 0x210;
        M2C_FIELD(obj, u32 *, 0xE0) = (u32) ((u8 *) fn_80104F68() + (arg1 << 7));
        M2C_FIELD(obj, u32 *, 0xE4) =
            fn_80104F50(M2C_FIELD(M2C_FIELD(obj, u32 *, 0xE0), u32 *, 4));
        M2C_FIELD(obj, void **, 0x20) = (void *) fn_80105644;
        M2C_FIELD(obj, void **, 0x2C) = (void *) fn_8010555C;
        M2C_FIELD(obj, void **, 0x28) = (void *) fn_8010518C;
        fn_801051C4(obj);
        M2C_FIELD(obj, u16 *, 6) = (u16) (M2C_FIELD(obj, u16 *, 6) | 1);
    }
}

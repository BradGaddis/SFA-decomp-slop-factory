#include "types.h"

u32 fn_80135E0C();
void fn_80136AD4(u32);
void fn_80136E34(u32, u32);
__declspec(section ".data") extern u8 lbl_80350F48;

void fn_801A5300(void) {
    u8 *base = &lbl_80350F48;
    u32 t;

    M2C_FIELD(base, s32 *, 8) = M2C_FIELD(base, s32 *, 8) - 1;
    if (M2C_FIELD(base, s32 *, 8) == 0) {
        t = fn_80135E0C();
        fn_80136AD4((u32) (base + 0x970));
        fn_80136E34(t, M2C_FIELD(base, u32 *, 0xC88));
    }
}

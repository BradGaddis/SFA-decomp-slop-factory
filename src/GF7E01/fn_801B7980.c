#include "types.h"

extern void fn_801BD05C(void);
extern void fn_801BE2F4(void);
extern u8 lbl_8036AAAC[];

void fn_801B7980(void) {
    register u32 i;
    register u8 *p;

    fn_801BD05C();
    fn_801BE2F4();
    p = M2C_FIELD(lbl_8036AAAC, u8 **, 0x50);
    if (M2C_FIELD(lbl_8036AAAC, s32 *, 0x48) & 0x10000000) {
        for (i = 0; i < 0x1C60; i += 0x20) {
            asm {
                dcbi p, i
            }
        }
    }
}

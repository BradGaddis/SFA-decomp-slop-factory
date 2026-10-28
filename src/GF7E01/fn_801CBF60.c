#include "types.h"

u32 fn_80197CE8();
u32 fn_8019ED5C();
void fn_801DF584(u32, u32, u32);
__declspec(section ".data") extern M2C_UNK lbl_8036C1B0;

s32 fn_801CBF60(void) {
    fn_80197CE8();
    fn_8019ED5C();
    fn_801DF584((u32) &lbl_8036C1B0, 0U, 7U);
    return 0;
}

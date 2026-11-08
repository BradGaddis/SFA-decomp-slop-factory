#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8037EF20;

void fn_801DF898(u32 arg0) {
    u8 *base = (u8 *) &lbl_8037EF20;
    u32 t;

    M2C_FIELD(base, volatile s32 *, 4) = (s32) (M2C_FIELD(base, volatile s32 *, 4) + 1);
    if (((s32) M2C_FIELD(base, volatile s32 *, 4) <= 1) || ((s32) M2C_FIELD(base, volatile s32 *, 0) != (s32) arg0)) {
        M2C_FIELD(base, volatile s32 *, 0) = (s32) arg0;
        if ((s32) arg0 == -1) {
            M2C_FIELD(base, u32 *, 0xC) = 1U;
            M2C_FIELD(base, s32 *, 8) = 0;
            return;
        }
        t = (u32) (*(u32 *) 0x800000F8) >> 2;
        *(u64 *)(base + 8) = t;
    }
}

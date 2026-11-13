#include "types.h"


extern "C" {
extern M2C_UNK fn_80106FBC(void *);
extern M2C_UNK fn_8003CFD0(s32, s32);
M2C_UNK fn_800C25B8(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_801251C4(void * __restrict arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, s32 arg_sp7C) {
    void *self = arg0;
    if ((s32) M2C_FIELD(self, u8 *, 0xFE) == 1) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
            M2C_FIELD(self, u8 *, 0xFE) = 0U;
            return;
        }
        fn_800C25B8(M2C_FIELD(self, s32 *, 0x104));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    fn_80106FBC(&arg_sp10);
    if ((s32) (arg_sp7C - M2C_FIELD(self, s16 *, 0x100)) > 4) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
}

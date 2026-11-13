#include "types.h"

extern M2C_UNK fn_8001DD64();                     /* extern */
extern s8 fn_80114998();                                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_80124D60(u32 arg0) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))

    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        if ((M2C_FIELD & 0xFF)(&lbl_802A2D20, u8 *, 0xAE) == 0) {
            M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE) = (u8) (M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE) + 1);
            M2C_FIELD(&lbl_802A2D20, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s16 *, 0x100);
            M2C_FIELD(&lbl_802A2D20, s8 *, 0xB0) = fn_80114998();
            fn_8001DD64(&lbl_802A2D20);
            fn_80123EA4();
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(&arg_sp10);
    if ((s32) (arg_sp7C - M2C_FIELD(arg0, s16 *, 0x100)) > 4) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
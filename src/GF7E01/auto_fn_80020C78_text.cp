#include "types.h"

extern "C" M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);
__declspec(section ".data") extern M2C_UNK lbl_80223B30;
__declspec(section ".data") extern M2C_UNK lbl_802A50C0;
extern u8 lbl_80386148;

extern "C" s32 fn_80020D14(void);
extern "C" s32 fn_800C53EC(s32, s32);
extern "C" u32 fn_8001A884(s32, s32, s32, s32);
extern "C" u32 fn_80020C78(s32 arg0) {
    if (arg0 < 0 || arg0 >= 3) {
        arg0 = 0;
    }

    memset(&lbl_802A50C0, 0, 0x1400);
    if ((s8) lbl_80386148 != 0) {
        fn_800C53EC((s32) &lbl_802A50C0, (s32) fn_80020D14);
    } else {
        fn_8001A884((s32) &lbl_802A50C0, *((u32 *)&lbl_80223B30 + arg0), 0x1400, (s32) fn_80020D14);
    }
    return 0U;
}

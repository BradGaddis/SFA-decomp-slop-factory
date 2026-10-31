#include "types.h"
extern u32 fn_800C3108();
extern u32 fn_800C2EC8();
extern u32 fn_800C3174();
extern u32 fn_800C3258();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern u32 lbl_80386138;

u32 fn_800C2E18(u32 arg0, u32 arg1) {

    arg0 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0xB4U);
    if (arg0 != 0) {
        M2C_FIELD(arg0, u32 (**)(u32, u32, u32, u32), 0x20) = fn_800C3258;
        M2C_FIELD(arg0, u32 (**)(u32), 0x24) = fn_800C3174;
        M2C_FIELD(arg0, u32 (**)(u32, u32), 0x2C) = fn_800C2EC8;
        M2C_FIELD(arg0, void (**)(void *), 0x28) = (void (*)(void *))(fn_800C3108);
        lbl_80386138 = arg0;
        lbl_80385AF4 = 0x3C;
        M2C_FIELD(arg0, u32 *, 0x58) = arg1;
        M2C_FIELD(lbl_80386138, u32 *, 0xAC) = fn_8015FFD4(0x10000);
        return arg0;
    }
    return 0U;
}

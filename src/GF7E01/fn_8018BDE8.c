#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern u32 lbl_80301848[];

u32 fn_8018BDE8(u32 arg0) {
    s32 temp_r29;
    void *temp_r3;

    temp_r29 = OSDisableInterrupts();
    temp_r3 = (void *)lbl_80301848[arg0];
    if (temp_r3 != NULL) {
        fn_80192BF0(temp_r3, -0x388);
        fn_80192BD4(lbl_80301848[arg0]);
        fn_801461C4(lbl_80301848[arg0]);
        lbl_80301848[arg0] = 0;
        M2C_FIELD(((u8 *)&lbl_802FD048 + (arg0 * 0x48)), s32 *, 0x2C) = 0;
    }
    OSRestoreInterrupts(temp_r29);
    return 0U;
}

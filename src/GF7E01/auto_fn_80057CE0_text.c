#include "types.h"

u32 fn_80057CE0(u32 arg0) {
    u8 __attribute__((aligned(8))) frame[0x48];


    fn_8001A598(arg0, (u32) frame);
    return (u32) ((3 - M2C_FIELD(frame, s16 *, 0x38)) | (M2C_FIELD(frame, s16 *, 0x38) - 3)) >> 0x1FU;
}

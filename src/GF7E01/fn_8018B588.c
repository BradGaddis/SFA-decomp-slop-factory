#include "types.h"

__declspec(section ".data") extern u32 lbl_80305948[][0x100];

extern u32 fn_8018D6BC(s32, s32);
extern u32 fn_8018D5DC(s32);

u32 fn_8018B588(u32 arg0, u32 arg1, u32 arg2)
{
    if ((u32)(fn_8018D6BC((s32)(u16)arg0, (s32)arg1) + 0x80000000) == 0x10U)
        return 0x80000010U;
    if ((u16)fn_8018D5DC((s32)arg0) <= (u16)arg1)
        return 0x80000011U;
    M2C_FIELD(arg2, s32 *, 0x18) =
        (s32) M2C_FIELD(lbl_80305948[(u16)arg0][(u16)arg1], s16 *, 0xA);
    return 0U;
}

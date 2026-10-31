#include "types.h"

extern s32 fn_801EDF88(void *, s32);
extern void MWTRACE(u32, ...);
extern char lbl_8021C058[];

s32 TRKMessageSend(u8 *arg0) {
    s32 v;

    v = fn_801EDF88(arg0 + 0x10, *(s32 *) (arg0 + 8));
    MWTRACE(1, lbl_8021C058, v);
    return 0;
}

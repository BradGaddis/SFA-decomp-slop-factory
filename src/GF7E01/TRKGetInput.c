#include "types.h"

typedef struct {
    u8 pad[8];
    s32 field_8;
} UnkStack;

extern s32 fn_801E9BFC(void);
extern void TRKGetBuffer(s32);
extern void TRKConstructEvent(void *buf, s32 len);
extern s32 fn_801E8E7C(void *buf);
__declspec(section ".data") extern s32 lbl_803839C0;

u32 TRKGetInput(void) {
    UnkStack buf;
    s32 handle = fn_801E9BFC();

    if (handle != -1) {
        TRKGetBuffer(handle);
        TRKConstructEvent(&buf, 2);
        buf.field_8 = handle;
        lbl_803839C0 = -1;
        return (u32) fn_801E8E7C(&buf);
    }
    return (u32) handle;
}

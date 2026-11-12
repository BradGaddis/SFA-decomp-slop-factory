#include "types.h"

extern s32 TRKGetFreeBuffer(u32 *out_idx, void **out_ptr);
extern s32 TRKSetBufferPosition(void *buf, u32 pos);
extern s32 TRKReleaseBuffer(u32 idx);
extern s32 TRKAppendBuffer_ui8(void *buf, u8 *data, s32 count);
extern s32 fn_801EDFC4(void *buf, s32 len);
extern s32 fn_801EE000(void);
extern void MWTRACE(u32, ...);

extern const char lbl_8021C0A0[];

#define LEN (*(u32 *) hdr)
#define REM ((s32) LEN - 0x40)

/* TRKTestForPacket - recovered from the CodeWarrior map */
s32 fn_801E9BFC(void) {
    const char *msg = lbl_8021C0A0;
    u8 hdr[0x40];
    u8 body[0x880];
    u32 idx;
    void *buf;
    s32 result;

    if (fn_801EE000() <= 0) {
        return -1;
    }
    result = TRKGetFreeBuffer(&idx, &buf);
    MWTRACE(4, msg + 0xD0, result);
    TRKSetBufferPosition(buf, 0);
    if (fn_801EDFC4(hdr, 0x40) == 0) {
        TRKAppendBuffer_ui8(buf, hdr, 0x40);
        result = idx;
        if (REM > 0) {
            MWTRACE(1, msg + 0xF4, REM);
            if (fn_801EDFC4(body, REM) == 0) {
                TRKAppendBuffer_ui8(buf, body, LEN);
            } else {
                MWTRACE(8, msg + 0x110);
                TRKReleaseBuffer(result);
                result = -1;
            }
        }
    } else {
        MWTRACE(8, msg + 0x144);
        TRKReleaseBuffer(result);
        result = -1;
    }
    MWTRACE(1, msg + 0x16C, result);
    return result;
}

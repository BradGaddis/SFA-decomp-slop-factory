#include "types.h"

extern s32 TRKSetBufferPosition(void *msg, u32 pos);
extern s32 TRKReadBuffer(void *msg, void *dst, s32 len);
extern s32 TRKTargetAccessARAM(void *dst, u32 addr, void *len, s32 mode);
extern s32 fn_801ECFFC(void *dst, u32 addr, void *len, s32 a, s32 b);
extern s32 TRKResetBuffer(void *msg, s32 mode);
extern s32 TRKAppendBuffer(void *msg, void *src, s32 len);
extern s32 fn_801EDF88(void *msg, s32 len);
extern s32 TRKMessageSend(void *msg);
extern void MWTRACE(u32 level, ...);
extern void *memset(void *dst, s32 c, u32 n);
extern u8 lbl_8021C270[];

s32 fn_801EA8CC(u8 * __restrict msg) {
    u8 *self = msg;
    s32 var;
    u32 len;
    u8 reply3[0x40];
    u8 reply2[0x40];
    u8 reply1[0x40];
    u8 data[0x820] __attribute__((aligned(32)));
    const char *trace = (const char *)lbl_8021C270;
    s32 addr = *(s32 *)(self + 0x20);
    u16 nbyte = *(u16 *)(self + 0x1c);
    u8 flags = *(u8 *)(self + 0x18);
    u8 code;

    MWTRACE(1, trace + 0x180, *(u8 *)(self + 0x14), addr, nbyte, flags);
    if (flags & 2) {
        memset(reply2, 0, 0x40);
        reply2[4] = 0x80;
        *(u32 *)reply2 = 0x40;
        reply2[8] = 0x12;
        fn_801EDF88(reply2, 0x40);
        return 0;
    }
    len = nbyte;
    TRKSetBufferPosition(self, 0x40);
    if (flags & ~0xFFFFFFBF) {
        TRKReadBuffer(self, data + (addr & 0x1F), len);
        var = TRKTargetAccessARAM(data, addr, &len, 0);
    } else {
        TRKReadBuffer(self, data, len);
        var = fn_801ECFFC(data, addr, &len, ((flags >> 3) & 1) ^ 1, 0);
    }
    TRKResetBuffer(self, 0);
    if (var == 0) {
        memset(reply3, 0, 0x40);
        *(u32 *)reply3 = 0x40;
        reply3[4] = 0x80;
        reply3[8] = (u8)var;
        var = TRKAppendBuffer(self, reply3, 0x40);
    }
    if (var != 0) {
        switch (var) {
        case 0x700:
            code = 0x13;
            break;
        case 0x702:
            code = 0x15;
            break;
        case 0x704:
            code = 0x21;
            break;
        case 0x705:
            code = 0x22;
            break;
        case 0x706:
            code = 0x20;
            break;
        default:
            code = 3;
            break;
        }
        memset(reply1, 0, 0x40);
        *(u32 *)reply1 = 0x40;
        reply1[4] = 0x80;
        reply1[8] = code;
        fn_801EDF88(reply1, 0x40);
        return 0;
    }
    MWTRACE(1, trace + 0x60);
    var = TRKMessageSend(self);
    MWTRACE(1, trace + 0x80, var);
    return var;
}

#include "types.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad[3];
    u32 f8;
    u8 rest[0x34];
} Pkt;

extern u32 memset(void *, u32, u32);
extern u32 TRKGetFreeBuffer(u32 *, u32 *);
extern u32 fn_801E95B0(u32, void *, u32);
extern u32 fn_801EB2C0(u32, u32 *, u32, u32, u32);
extern u32 TRKGetBuffer(u32);
extern void TRKReleaseBuffer(u32);

u32 fn_801EB0BC(u32 arg0, u32 *arg1) {
    u32 sp10;
    s32 spC;
    u32 sp8;
    Pkt pkt;
    s32 res;
    u32 buf;

    memset(&pkt, 0, 0x40);
    pkt.f4 = 0xD3;
    pkt.f0 = 0x40;
    pkt.f8 = arg0;
    res = TRKGetFreeBuffer((u32 *) &spC, &sp8);
    if (res == 0) {
        res = fn_801E95B0(sp8, &pkt, 0x40);
    }
    if (res == 0) {
        *arg1 = 0;
        res = fn_801EB2C0(sp8, &sp10, 3U, 3U, 0U);
        if (res == 0) {
            buf = TRKGetBuffer(sp10);
        }
        if (res == 0) {
            *arg1 = M2C_FIELD(buf, u32 *, 0x20);
        }
        TRKReleaseBuffer(sp10);
    }
    TRKReleaseBuffer(spC);
    return res;
}

#include "types.h"

typedef struct {
    u32 f0;
    u8 f4;
    u32 f8;
    u32 fC;
    u8 f10;
    u8 pad[0x2F];
} Msg;

void memset(void *, int, u32);
u32 TRKGetFreeBuffer(u32 *, u32 *);
u32 fn_801E95B0(u32, void *, u32);
u32 fn_801EB2C0(u32, u32 *, u32, u32, u32);
u8 *TRKGetBuffer(u32);
void TRKReleaseBuffer(u32);

u32 fn_801EAFAC(u32 arg0, u32 *arg1, u8 arg2, u32 *arg3)
{
    Msg msg;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 err;
    u8 *buf;

    memset(&msg, 0, 0x40);
    msg.f4 = 0xD4;
    msg.f0 = 0x40;
    msg.f8 = arg0;
    msg.fC = *arg1;
    msg.f10 = arg2;
    if ((err = TRKGetFreeBuffer(&spC, &sp8)) == 0) {
        err = fn_801E95B0(sp8, &msg, 0x40);
    }
    if (err == 0) {
        *arg3 = 0;
        *arg1 = -1;
        if ((err = fn_801EB2C0(sp8, &sp10, 3, 3, 0)) == 0) {
            buf = TRKGetBuffer(sp10);
            if (buf != 0) {
                *arg3 = *(u32 *)(buf + 0x20);
                *arg1 = *(u32 *)(buf + 0x28);
            }
        }
        TRKReleaseBuffer(sp10);
    }
    TRKReleaseBuffer(spC);
    return err;
}

#include "types.h"

void* memset(void* dst, int val, u32 n);
u32 strlen(const char* s);
void TRKGetFreeBuffer(u32* a, u32* b);
s32 fn_801E95B0(u32 buf, void* msg, u32 size);
s32 fn_801EB2C0(u32 buf, u32* out, u32 a, u32 b, u32 c);
void* TRKGetBuffer(u32 id);
void TRKReleaseBuffer(u32 id);

typedef struct {
    u32 len;
    u8 type;
    u8 pad0[3];
    u8 flag;
    u8 pad1[3];
    u16 size;
    u8 pad2[0x30];
} Msg;

u32 fn_801EB1A4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Msg msg;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 ret;
    u8* p;

    memset(&msg, 0, 0x40);
    *(u32*)arg2 = 0;
    msg.type = 0xD2;
    msg.len = strlen((const char*)arg0) + 0x41;
    msg.flag = arg1;
    msg.size = strlen((const char*)arg0) + 1;
    TRKGetFreeBuffer(&spC, &sp8);
    ret = fn_801E95B0(sp8, &msg, 0x40);
    if (ret == 0) {
        ret = fn_801E95B0(sp8, (void*)arg0, strlen((const char*)arg0) + 1);
    }
    if (ret == 0) {
        *(u32*)arg3 = 0;
        if ((ret = fn_801EB2C0(sp8, &sp10, 7, 3, 0)) == 0) {
            p = (u8*)TRKGetBuffer(sp10);
        }
        *(u32*)arg3 = *(u32*)(p + 0x20);
        *(u32*)arg2 = *(u32*)(p + 0x18);
        TRKReleaseBuffer(sp10);
    }
    TRKReleaseBuffer(spC);
    return ret;
}

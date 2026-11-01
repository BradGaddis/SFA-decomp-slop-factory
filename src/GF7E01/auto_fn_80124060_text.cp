#include "types.h"

extern "C" {

u32 fn_80025494(u32);
void *memset(void *, int, u32);
typedef struct {
    u32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[0xC];
    s8 f20;
    u8 pad21[3];
    s32 f24;
    s16 f28;
    s8 f2A;
} S;
__declspec(section ".data") extern S lbl_802DD3C0;
u32 fn_80124060(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    memset(&lbl_802DD3C0, 0, 0x2C);
    lbl_802DD3C0.f0 = arg0;
    lbl_802DD3C0.f24 = 0x2F0;
    lbl_802DD3C0.f20 = 1;
    lbl_802DD3C0.f4 = *(f32 *)(arg1 + 0);
    lbl_802DD3C0.f8 = *(f32 *)(arg1 + 4);
    lbl_802DD3C0.fC = *(f32 *)(arg1 + 8);
    lbl_802DD3C0.f10 = farg0;
    lbl_802DD3C0.f28 = (s16) arg2;
    lbl_802DD3C0.f2A = 5;
    return fn_80025494((u32) &lbl_802DD3C0);
}

}

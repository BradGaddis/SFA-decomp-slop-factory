#include "types.h"

void memset(void *, int, u32);

typedef struct {
    u8 f0, f1, f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
} S;

__declspec(section ".data") extern S lbl_802A2E40;

void fn_8001E3D4(void) {
    memset(&lbl_802A2E40, 0, 0x14);
    lbl_802A2E40.f3 = 0;
    lbl_802A2E40.f4 = 3;
    lbl_802A2E40.f5 = 4;
    lbl_802A2E40.f6 = 0xF;
    lbl_802A2E40.f8 = 1;
    lbl_802A2E40.f9 = 0;
    lbl_802A2E40.fA = 1;
}

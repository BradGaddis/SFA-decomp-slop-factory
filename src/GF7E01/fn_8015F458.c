#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    f32 f8;
    s16 fC;
    s16 fE;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
} S;

__declspec(section ".data") extern S lbl_802FA310;
extern const f32 lbl_8038AC10;

void fn_8015F458(void) {
    lbl_802FA310.f0 = 0;
    lbl_802FA310.f2 = 0;
    lbl_802FA310.f4 = 0;
    lbl_802FA310.f8 = lbl_8038AC10;
    lbl_802FA310.fC = 0x10;
    lbl_802FA310.fE = 0x10;
    lbl_802FA310.f10 = 0xFF;
    lbl_802FA310.f11 = 0xFF;
    lbl_802FA310.f12 = 0xFF;
    lbl_802FA310.f13 = 0xFF;
}

#include "types.h"

typedef struct {
    f64 v[8];
} Blk8;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Blk3;

__declspec(section ".data") extern Blk8 lbl_80212980;
__declspec(section ".data") extern Blk8 lbl_8025ACA0;
__declspec(section ".data") extern Blk3 lbl_802D2700;
__declspec(section ".data") extern Blk3 lbl_802D28C0;

void fn_800D77B4(f32, f32, f32, f32, f32, f32, f32);

__declspec(section ".ctors") static void (*const ctor_800D77B4)(f32, f32, f32, f32, f32, f32, f32) = fn_800D77B4;

void fn_800D77B4(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    lbl_8025ACA0 = lbl_80212980;
    lbl_802D28C0 = lbl_802D2700;
}

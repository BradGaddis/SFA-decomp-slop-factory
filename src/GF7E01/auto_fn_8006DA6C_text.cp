#include "types.h"

extern "C" {

extern u32 lbl_80385DE4;
extern void fn_800139B8(void*, void*, int, int);
extern void fn_800134B4(void*, void*, u32);
extern void fn_80016D70(u32, void*, f32);

void fn_8006DA6C(u8* a, f32 x, u32 b, f32 y, u32 c) {
    s16 v[3];
    u32 w[0xC];
    v[0] = 0;
    v[1] = lbl_80385DE4 << 1;
    v[2] = 0;
    fn_800139B8(w, v, 0, 0);
    fn_800134B4(w, w, c);
    fn_80016D70(*(s16*)a, w, y);
}

}

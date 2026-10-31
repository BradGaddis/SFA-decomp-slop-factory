#include "types.h"

extern "C" {

extern void fn_80011C68(void*, void*);
extern void fn_80013454(void*, void*, void*);

void fn_800F9B10(f32* out, u8* b, void* c, int n) {
    f32 v[3];
    u8 w[0x3C];
    fn_80011C68(w, c);
    u8* q = b + n * 0x30;
    v[0] = *(f32*)(q + 0x72C);
    v[1] = *(f32*)(q + 0x730);
    v[2] = *(f32*)(q + 0x734);
    fn_80013454(v, v, w);
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

}

#include "types.h"

extern "C" {

void fn_80132D18(void*, void*);

typedef struct {
    u8 pad[0x18];
    f32 f18;
} Cfg;

extern Cfg lbl_802D1920;

s32 fn_800A7084(void* a) {
    s32 v;

    fn_80132D18(a, &v);
    return (s32)((f32)v * lbl_802D1920.f18);
}

}

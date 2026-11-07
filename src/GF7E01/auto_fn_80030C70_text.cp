#define fn_80030C70__FPviPsPsPf fn_80030C70
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern "C" {
extern "C" void fn_8015CD34(void *);
extern "C" void fn_8015D214(s32);
extern "C" void fn_8015DE64(void);
extern "C" void fn_8015EA1C(Vec3 *, void *);
extern "C" void fn_8015CD98(void);
extern "C" void fn_80031CC0(s32 *, s32 *, Vec3 *);
extern "C" f32 fn_8015ECE4(Vec3 *);
}

void fn_80030C70(void *a0, s32 a1, s16 *a2, s16 *a3, f32 *a4) {
    s32 v14;
    s32 v10;
    Vec3 v __attribute__((aligned(16)));

    fn_8015CD34(a0);
    fn_8015D214(a1);
    fn_8015DE64();
    fn_8015EA1C(&v, a0);
    fn_8015CD98();
    fn_80031CC0(&v14, &v10, &v);
    *a2 = (s16)(0x8000 - v10);
    *a3 = (s16)v14;
    *a4 = fn_8015ECE4(&v);
}

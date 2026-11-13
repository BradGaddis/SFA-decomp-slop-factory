#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct { f32 x; f32 y; f32 z; } Vec3;

extern "C" Vec3 lbl_802227E0[];

extern "C" __declspec(section ".sdata") u32 lbl_80385C38;
extern "C" __declspec(section ".sdata") u32 lbl_80385C3C;

extern "C" void fn_80177C48(void);
extern "C" u32 fn_80177F38(Vec3 *, f32, f32, f32);
extern "C" u32 fn_80177E2C(u32, u32);
extern "C" u32 fn_80177EC8(u32, Vec3 *, f32, f32, f32);
extern "C" u32 fn_80177EF0(u32, Vec3 *, f32, f32, f32);
extern "C" u32 fn_80177E7C(u32, Vec3 *, f32, f32, f32);
extern "C" u32 fn_80177F18(u32, u32);
extern "C" u32 fn_80177DE8(u32, u32);

extern "C" void fn_80019C7C(void) {
    Vec3 *p;
    p = lbl_802227E0;
    lbl_80385C38 = 0;
    lbl_80385C3C = 0;
    fn_80177C48();
    fn_80177F38((Vec3 *)(p),p[0].x,p[0].y,p[0].z);
    fn_80177E2C(0, 1);
    fn_80177EC8(0, p + 1, p[1].x, p[1].y, p[1].z);
    fn_80177EF0(0, p + 1, p[2].x, p[2].y, p[2].z);
    fn_80177E7C(0, p + 3, p[3].x, p[3].y, p[3].z);
    fn_80177F18(0, 0x80);
    fn_80177DE8(0, 1);
}

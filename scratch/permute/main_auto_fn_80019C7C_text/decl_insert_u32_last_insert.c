#include "types.h"

extern __declspec(section ".sdata") u32 lbl_80385C38;
extern __declspec(section ".sdata") u32 lbl_80385C3C;

extern void fn_80177C48(void);
extern u32 fn_80177F38(u32, f32, f32, f32);
extern u32 fn_80177E2C(u32, u32);
extern u32 fn_80177EC8(u32, u32, f32, f32, f32);
extern u32 fn_80177EF0(u32, u32, f32, f32, f32);
extern u32 fn_80177E7C(u32, u32, f32, f32, f32);
extern u32 fn_80177F18(u32, u32);
extern u32 fn_80177DE8(u32, u32);

typedef struct { f32 x; f32 y; f32 z; } Vec3;
extern Vec3 lbl_802227E0;

void fn_80019C7C(void) {
    u32 p;
    u32 b0;
    p = (u32)&lbl_802227E0;
    lbl_80385C38 = 0;
    lbl_80385C3C = 0;
    fn_80177C48();
    fn_80177F38(p, ((Vec3 *)p)[0].x, ((Vec3 *)p)[0].y, ((Vec3 *)p)[0].z);
    fn_80177E2C(0, 1);
    fn_80177EC8(0, p + 0xC, ((Vec3 *)p)[1].x, ((Vec3 *)p)[1].y, ((Vec3 *)p)[1].z);
    fn_80177EF0(0, p + 0xC, ((Vec3 *)p)[2].x, ((Vec3 *)p)[2].y, ((Vec3 *)p)[2].z);
    fn_80177E7C(0, p + 0x24, ((Vec3 *)p)[3].x, ((Vec3 *)p)[3].y, ((Vec3 *)p)[3].z);
    fn_80177F18(0, 0x80);
    fn_80177DE8(0, 1);
}

#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;

extern Vec3 lbl_802227E0[];

extern __declspec(section ".sdata") u32 lbl_80385C38;
extern __declspec(section ".sdata") u32 lbl_80385C3C;

extern void fn_80177C48(void);
extern u32 fn_80177F38(void *, f32, f32, f32);
extern u32 fn_80177E2C(u32, u32);
extern u32 fn_80177EC8(u32, f32, f32, f32);
extern u32 fn_80177EF0(u32, f32, f32, f32);
extern u32 fn_80177E7C(u32, f32, f32, f32);
extern u32 fn_80177F18(u32, u32);
extern u32 fn_80177DE8(u32, u32);

void fn_80019C7C(void) {
    f32 *f = (f32 *) lbl_802227E0;
    lbl_80385C38 = 0;
    lbl_80385C3C = 0;
    fn_80177C48();
    fn_80177F38(f, f[0], f[1], f[2]);
    fn_80177E2C(0, 1);
    fn_80177EC8(0, f[3], f[4], f[5]);
    fn_80177EF0(0, f[6], f[7], f[8]);
    fn_80177E7C(0, f[9], f[10], f[11]);
    fn_80177F18(0, 0x80);
    fn_80177DE8(0, 1);
}
